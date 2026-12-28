#include "replug_sm.h"

#include <stddef.h>

rp_config_t rp_default_config(void)
{
    return (rp_config_t){
        .make_settle_ms = 20,
        .run_hold_ms = 20,
        .boot_hold_ms = 10,
        .discharge_ms = 1000,
        .rail_low_mv = 300,
        .ramp_timeout_ms = 100,
        .relay_open_max_ms = 50,
        .relay_release_ms = 10,
        .monitor_timeout_ms = 50,
        .monitor_latency_ms = 5,
        .lease_ms = 2000,
        .uf2_timeout_ms = 60000,
        .io_settle_ms = 20,
        .io_on_mv = 3000,
        .io_off_mv = 300,
        .rail_min_mv = 4400,
        .rail_max_mv = 5500,
        .current_min_ua = 2000,
        .current_max_ua = 300000,
        .current_off_ua = 2000,
        .j3_min_mv = 4000,
    };
}

/* Unsigned subtraction keeps this right across a timer wrap. */
static bool elapsed(uint32_t now, uint32_t since, uint32_t ms)
{
    return (uint32_t)(now - since) >= ms;
}

static bool powered(rp_state_t s)
{
    return s == RP_RAMP || s == RP_SAMPLE || s == RP_UF2 || s == RP_ACTIVE;
}

static bool in_session(rp_state_t s)
{
    return s == RP_MAKE || powered(s);
}

/* U15 or K2 just changed: older measurements no longer describe the rail. */
static void power_switched(rp_sm_t *sm, uint32_t now)
{
    sm->switched_ms = now;
    sm->measured = false;
}

/* True once a sample was measured, not just read, after the last switching. */
static bool measured(const rp_sm_t *sm)
{
    return sm->monitor_ok && sm->measured;
}

static bool rail_low(const rp_sm_t *sm)
{
    return sm->rail_mv < sm->cfg.rail_low_mv;
}

static bool current_decayed(const rp_sm_t *sm)
{
    return measured(sm) &&
           sm->current_ua < sm->cfg.current_off_ua;
}

static bool rail_in_range(const rp_sm_t *sm)
{
    return sm->rail_mv >= sm->cfg.rail_min_mv &&
           sm->rail_mv <= sm->cfg.rail_max_mv &&
           sm->current_ua >= sm->cfg.current_min_ua &&
           sm->current_ua <= sm->cfg.current_max_ua;
}

static bool io_live(const rp_sm_t *sm)
{
    return powered(sm->state) && sm->io_level > 0 && sm->io_steady;
}

static void open_k2(rp_sm_t *sm, uint32_t now)
{
    if (sm->out.k2_closed) {
        sm->out.k2_closed = false;
        sm->k2_open_ms = now;
        power_switched(sm, now);
    }
}

/* Data open, RUN and TP6 released, U15 off. K2 is left to the caller. */
static void disconnect(rp_sm_t *sm, uint32_t now)
{
    bool k2 = sm->out.k2_closed;
    if (powered(sm->state)) {
        sm->first_low = false;
        sm->sense = RP_WAIT_LOW;
        sm->low_time_ms = 0;
        sm->cycle = io_live(sm) ? RP_CYCLE_WAS_ON : RP_CYCLE_NONE;
    }
    if (sm->out.u15_on) {
        sm->u15_off_ms = now;
        power_switched(sm, now);
    }
    sm->out = (rp_outputs_t){ .k2_closed = k2 };
    sm->uart_wanted = false;
}

static void enter(rp_sm_t *sm, rp_state_t state, uint32_t now)
{
    sm->state = state;
    sm->entered_ms = now;
}

static void enter_fault(rp_sm_t *sm, rp_fault_t cause, uint32_t now)
{
    if (in_session(sm->state)) {
        sm->last_end = RP_END_FAULT;
    }
    disconnect(sm, now);
    sm->cycle = RP_CYCLE_NONE;
    sm->sense = RP_WAIT_LOW;
    sm->fault = cause;
    enter(sm, RP_FAULT, now);
}

static void enter_isolate(rp_sm_t *sm, rp_end_t why, uint32_t now)
{
    sm->last_end = why;
    disconnect(sm, now);
    enter(sm, RP_ISOLATE, now);
}

static void take_measurement(rp_sm_t *sm, const rp_inputs_t *in)
{
    if (in->monitor_new) {
        sm->rail_mv = in->rail_mv;
        sm->current_ua = in->current_ua;
        sm->monitor_ms = in->now_ms;
        sm->monitor_ok = true;
        sm->monitor_seen = true;
        if (elapsed(in->now_ms, sm->switched_ms, sm->cfg.monitor_latency_ms)) {
            sm->measured = true; /* latched, so a timer wrap cannot undo it */
        }
    } else if (elapsed(in->now_ms, sm->monitor_ms, sm->cfg.monitor_timeout_ms)) {
        sm->monitor_ok = false; /* latched, so a timer wrap cannot revive it */
    }
}

/* Never interpret a biased GP27 sample as a rail voltage. Test both ends of
 * the low interval. Missing calibration permits no cold-start claim. */
static void invalidate(rp_sm_t *sm)
{
    sm->cycle = RP_CYCLE_NONE;
    sm->out.sense_pullup = false;
    sm->sense = RP_WAIT_LOW;
}

static void off_evidence(rp_sm_t *sm, const rp_inputs_t *in)
{
    uint32_t now = in->now_ms;
    bool low = in->io_mv >= 0 && in->io_mv < sm->cfg.io_off_mv;
    bool off = measured(sm) && rail_low(sm) && !sm->out.k2_closed;
    if (sm->sense == RP_WAIT_LOW) {
        if (low && !sm->first_low) {
            sm->first_low = true;
            /* A disconnected 10 kOhm / 100 nF input falls in a few ms. */
            if (!elapsed(now, sm->u15_off_ms, 6)) {
                invalidate(sm);
                return;
            }
        }
        if (!off || !low || !sm->io_steady || sm->state != RP_SAFE_OFF) return;
        if (sm->cfg.probe_min_mv <= 0 || sm->cfg.probe_max_mv <= sm->cfg.probe_min_mv ||
            sm->cfg.probe_max_mv >= 3300) {
            invalidate(sm);
            return;
        }
        sm->sense = RP_PULSE;
        sm->phase_ms = now;
        sm->out.sense_pullup = true;
        return;
    }
    if (!off) {
        invalidate(sm);
        return;
    }
    if (sm->sense == RP_PULSE || sm->sense == RP_RECHECK) {
        if (!elapsed(now, sm->phase_ms, 20)) return;
        sm->out.sense_pullup = false;
        if (in->probe_mv < sm->cfg.probe_min_mv || in->probe_mv > sm->cfg.probe_max_mv) {
            invalidate(sm);
            return;
        }
        sm->phase_ms = now;
        sm->sense = sm->sense == RP_PULSE ? RP_SETTLE : RP_RELEASE;
        return;
    }
    if (sm->sense == RP_DWELL) {
        if (!low) {
            invalidate(sm);
            return;
        }
        sm->low_time_ms = now - sm->phase_ms;
        if (sm->low_time_ms >= 500) {
            sm->sense = RP_RECHECK;
            sm->phase_ms = now;
            sm->out.sense_pullup = true;
        }
        return;
    }
    /* More than nine time constants of the nominal unloaded filter. */
    if (!elapsed(now, sm->phase_ms, 10)) return;
    if (!low) {
        invalidate(sm);
    } else if (sm->sense == RP_SETTLE) {
        sm->sense = RP_DWELL;
        sm->phase_ms = now;
    } else {
        sm->sense = RP_WAIT_LOW;
        sm->cycle = RP_CYCLE_OFF_SEEN;
    }
}

static void track_io(rp_sm_t *sm, const rp_inputs_t *in)
{
    bool gap = elapsed(in->now_ms, sm->last_step_ms, 3);
    sm->last_step_ms = in->now_ms;
    if (gap || in->hub_reset) {
        invalidate(sm);
        sm->io_steady = false;
        sm->io_since_ms = in->now_ms;
    }
    if (sm->out.sense_pullup || sm->sense == RP_SETTLE || sm->sense == RP_RELEASE) {
        off_evidence(sm, in);
        return;
    }
    int8_t level = 0;
    if (in->io_mv >= sm->cfg.io_on_mv) level = 1;
    else if (in->io_mv >= 0 && in->io_mv < sm->cfg.io_off_mv) level = -1;
    if (level != sm->io_level) {
        sm->io_level = level;
        sm->io_steady = false;
        sm->io_since_ms = in->now_ms;
    }
    if (elapsed(in->now_ms, sm->io_since_ms, sm->cfg.io_settle_ms)) {
        sm->io_steady = true;
    }
    if (sm->cycle == RP_CYCLE_WAS_ON && !in_session(sm->state)) {
        off_evidence(sm, in);
    } else if (sm->cycle == RP_CYCLE_OFF_SEEN) {
        if (!powered(sm->state) && (level != -1 || !rail_low(sm))) invalidate(sm);
        else if (sm->state == RP_ACTIVE && io_live(sm) && sm->out.usb_connect &&
                 sm->session != 0 && in->matched_session == sm->session)
            sm->cycle = RP_CYCLE_PROVEN;
    } else if (sm->cycle == RP_CYCLE_PROVEN && !io_live(sm)) {
        invalidate(sm);
    }
}

/* The fault rule: causes that apply in every state (G8). */
static rp_fault_t common_fault(const rp_sm_t *sm, const rp_inputs_t *in)
{
    if (in->hub_reset) return RP_FAULT_HUB_RESET;
    if (in_session(sm->state) && !in->watchdog_armed) return RP_FAULT_WATCHDOG_LOST;
    if (in->switch_fault) {
        return RP_FAULT_SWITCH;
    }
    if (in->monitor_alert) {
        return RP_FAULT_ALERT;
    }
    if (!sm->monitor_ok) {
        return RP_FAULT_MONITOR_LOST;
    }
    return RP_FAULT_NONE;
}

static rp_fault_t supply_fault(const rp_sm_t *sm, const rp_inputs_t *in)
{
    if (!in_session(sm->state)) {
        return RP_FAULT_NONE;
    }
    if (in->j3_mv < sm->cfg.j3_min_mv) {
        return RP_FAULT_J3_LOST;
    }
    if (sm->state == RP_MAKE) {
        return rail_low(sm) && sm->io_level < 0 ? RP_FAULT_NONE : RP_FAULT_RAIL_EARLY;
    }
    if (sm->rail_mv > sm->cfg.rail_max_mv) {
        return RP_FAULT_RAIL_HIGH;
    }
    if (sm->current_ua > sm->cfg.current_max_ua) return RP_FAULT_CURRENT;
    if (sm->state == RP_RAMP) {
        return RP_FAULT_NONE; /* low rail and inrush are bounded by the timeout */
    }
    if (sm->rail_mv < sm->cfg.rail_min_mv) {
        return RP_FAULT_RAIL_LOW;
    }
    return rail_in_range(sm) ? RP_FAULT_NONE : RP_FAULT_CURRENT;
}

static rp_reply_t start(rp_sm_t *sm, const rp_inputs_t *in, bool bootsel)
{
    if (sm->state != RP_SAFE_OFF) {
        return RP_REPLY_WRONG_STATE;
    }
    if (bootsel && !sm->cfg.boot_wire) return RP_REPLY_NO_BOOT_WIRE;
    if (sm->out.sense_pullup || sm->sense != RP_WAIT_LOW) return RP_REPLY_OFF_CHECK_PENDING;
    /* FAULT_N, ALERT_N and monitor age were checked by common_fault(). */
    if (!sm->monitor_seen) {
        return RP_REPLY_NO_MEASUREMENT;
    }
    if (in->j3_mv < sm->cfg.j3_min_mv) {
        return RP_REPLY_NO_J3;
    }
    if (!rail_low(sm) || sm->io_level >= 0) {
        return RP_REPLY_RAIL_NOT_LOW;
    }
    if (!in->watchdog_armed) return RP_REPLY_WATCHDOG_REQUIRED;
    if (sm->cycle == RP_CYCLE_WAS_ON) return RP_REPLY_OFF_CHECK_PENDING;
    if (++sm->session == 0) sm->session = 1;
    sm->bootsel = bootsel;
    sm->last_end = RP_END_NONE;
    sm->lease_from_ms = in->now_ms;
    sm->out.run_low = bootsel;
    sm->out.boot_low = bootsel;
    sm->out.k2_closed = true;
    enter(sm, RP_MAKE, in->now_ms);
    return RP_REPLY_OK;
}

static rp_reply_t reset_fault(rp_sm_t *sm, const rp_inputs_t *in)
{
    bool cleared = common_fault(sm, in) == RP_FAULT_NONE &&
                   !(sm->fault == RP_FAULT_J3_LOST &&
                     in->j3_mv < sm->cfg.j3_min_mv) &&
                   !sm->out.k2_closed &&
                   elapsed(in->now_ms, sm->k2_open_ms, sm->cfg.relay_release_ms) &&
                   measured(sm) && rail_low(sm) && sm->io_level < 0;
    if (!cleared) {
        return RP_REPLY_CAUSE_PRESENT;
    }
    sm->fault = RP_FAULT_NONE;
    enter(sm, RP_SAFE_OFF, in->now_ms);
    return RP_REPLY_OK;
}

static rp_reply_t run_command(rp_sm_t *sm, const rp_inputs_t *in)
{
    if (in->cmd == RP_CMD_NONE) {
        return RP_REPLY_NONE;
    }
    if (in->cmd == RP_CMD_OFF) {
        if (in_session(sm->state)) {
            enter_isolate(sm, RP_END_HOST_OFF, in->now_ms);
        }
        return RP_REPLY_OK; /* otherwise already off or on the way */
    }
    if (sm->state == RP_FAULT) {
        return in->cmd == RP_CMD_RESET_FAULT ? reset_fault(sm, in)
                                             : RP_REPLY_FAULTED;
    }
    switch (in->cmd) {
    case RP_CMD_START_NORMAL:
        return start(sm, in, false);
    case RP_CMD_START_BOOTSEL:
        return start(sm, in, true);
    case RP_CMD_RENEW_LEASE:
        if (!in_session(sm->state)) {
            return RP_REPLY_WRONG_STATE;
        }
        sm->lease_from_ms = in->now_ms;
        return RP_REPLY_OK;
    case RP_CMD_UF2_DONE:
        if (sm->state != RP_UF2) {
            return RP_REPLY_WRONG_STATE;
        }
        enter(sm, RP_ACTIVE, in->now_ms);
        return RP_REPLY_OK;
    case RP_CMD_UART_ON:
    case RP_CMD_UART_OFF:
        if (sm->state != RP_ACTIVE) {
            return RP_REPLY_WRONG_STATE;
        }
        sm->uart_wanted = in->cmd == RP_CMD_UART_ON;
        return RP_REPLY_OK;
    default:
        return RP_REPLY_WRONG_STATE;
    }
}

static void run_state(rp_sm_t *sm, uint32_t now)
{
    const rp_config_t *cfg = &sm->cfg;

    switch (sm->state) {
    case RP_MAKE:
        /* G9: time only, nothing on the board senses the contacts. */
        if (elapsed(now, sm->entered_ms, cfg->make_settle_ms)) {
            sm->out.u15_on = true;
            power_switched(sm, now);
            enter(sm, RP_RAMP, now);
        }
        break;

    case RP_RAMP:
        if (measured(sm) && rail_in_range(sm)) {
            sm->rail_valid_ms = now;
            sm->out.usb_connect = true;
            enter(sm, sm->bootsel ? RP_SAMPLE : RP_ACTIVE, now);
        } else if (elapsed(now, sm->entered_ms, cfg->ramp_timeout_ms)) {
            enter_fault(sm, RP_FAULT_RAMP_TIMEOUT, now);
        }
        break;

    case RP_SAMPLE:
        if (sm->out.run_low) {
            if (elapsed(now, sm->rail_valid_ms, cfg->run_hold_ms)) {
                sm->out.run_low = false;
                sm->run_release_ms = now;
            }
        } else if (elapsed(now, sm->run_release_ms, cfg->boot_hold_ms)) {
            sm->out.boot_low = false;
            enter(sm, RP_UF2, now);
        }
        break;

    case RP_UF2:
        if (elapsed(now, sm->entered_ms, cfg->uf2_timeout_ms)) {
            enter_isolate(sm, RP_END_UF2_TIMEOUT, now);
        }
        break;

    case RP_ACTIVE:
        /* Losing 3V3 opens the UART at once but is not a fault (G16). */
        sm->out.uart_connect = sm->uart_wanted && io_live(sm);
        break;

    case RP_ISOLATE:
        /* Data and U15 went off on entry, one full step ago. */
        enter(sm, RP_DRAIN, now);
        break;

    case RP_DRAIN:
        if (sm->out.k2_closed) {
            if (current_decayed(sm)) {
                open_k2(sm, now);
            } else if (elapsed(now, sm->u15_off_ms, cfg->relay_open_max_ms)) {
                enter_fault(sm, RP_FAULT_CURRENT_DECAY, now);
            }
        } else if (elapsed(now, sm->k2_open_ms, cfg->relay_release_ms) &&
                   measured(sm) && rail_low(sm)) {
            enter(sm, RP_SAFE_OFF, now);
        } else if (elapsed(now, sm->k2_open_ms, cfg->discharge_ms)) {
            enter_fault(sm, RP_FAULT_DISCHARGE_TIMEOUT, now);
        }
        break;

    default: /* SafeOff waits for a command; Fault is handled in rp_step(). */
        break;
    }
}

static uint32_t seal(uint32_t state, uint32_t fault, uint32_t session)
{
    return 0x52504331u ^ (state << 8) ^ fault ^ session;
}

rp_scratch_t rp_snapshot(const rp_sm_t *sm)
{
    return (rp_scratch_t){sm->state, sm->fault, sm->session,
                          seal(sm->state, sm->fault, sm->session)};
}

void rp_init(rp_sm_t *sm, const rp_config_t *cfg, uint32_t now_ms,
             rp_reset_t reason, const rp_scratch_t *saved)
{
    rp_scratch_t prior = saved ? *saved : (rp_scratch_t){0};
    bool valid = saved && prior.state < RP_STATE_COUNT &&
        prior.fault <= RP_FAULT_DISCHARGE_TIMEOUT &&
        prior.seal == seal(prior.state, prior.fault, prior.session);
    *sm = (rp_sm_t){
        .reset_reason = reason,
        .prior = prior,
        .prior_valid = valid,
        .session = valid ? prior.session : 0,
        .last_step_ms = now_ms,
        .cfg = cfg != NULL ? *cfg : rp_default_config(),
        .state = RP_SAFE_OFF,
        .monitor_ok = true, /* grace: one monitor timeout for a first sample */
        .entered_ms = now_ms,
        .monitor_ms = now_ms,
        .u15_off_ms = now_ms,
        .k2_open_ms = now_ms,
        .switched_ms = now_ms,
        .io_since_ms = now_ms,
    };
    if (sm->cfg.current_max_ua > 300000) sm->cfg.current_max_ua = 300000;
    if (reason != RP_POWER_ON || (valid && prior.fault != RP_FAULT_NONE)) {
        rp_fault_t cause = reason == RP_WATCHDOG_RESET ? RP_FAULT_WATCHDOG :
                           reason == RP_BROWNOUT_RESET ? RP_FAULT_BROWNOUT :
                           RP_FAULT_UNCERTAIN_RESET;
        enter_fault(sm, cause, now_ms);
        sm->last_end = RP_END_FAULT;
    }
}

void rp_step(rp_sm_t *sm, const rp_inputs_t *in)
{
    uint32_t now = in->now_ms;

    take_measurement(sm, in);
    track_io(sm, in);

    if (sm->state != RP_FAULT) {
        rp_fault_t cause = common_fault(sm, in);
        if (cause == RP_FAULT_NONE) {
            cause = supply_fault(sm, in);
        }
        if (cause != RP_FAULT_NONE) {
            enter_fault(sm, cause, now);
        }
    }

    rp_state_t before = sm->state;
    sm->reply = run_command(sm, in);

    if (sm->state == before && in_session(sm->state) &&
        elapsed(now, sm->lease_from_ms, sm->cfg.lease_ms)) {
        enter_isolate(sm, RP_END_LEASE_LOST, now);
    }
    if (sm->state == before) {
        run_state(sm, now); /* at most one normal transition per step */
    }

    /* K2 opens in Fault as soon as current has decayed, and always by the
     * bound, with or without a working monitor. */
    if (sm->state == RP_FAULT &&
        (current_decayed(sm) ||
         elapsed(now, sm->u15_off_ms, sm->cfg.relay_open_max_ms))) {
        open_k2(sm, now);
    }
}

const char *rp_state_name(rp_state_t state)
{
    static const char *const names[RP_STATE_COUNT] = {
        "SafeOff", "Make", "Ramp", "Sample", "UF2",
        "Active", "Isolate", "Drain", "Fault",
    };
    return (unsigned)state < RP_STATE_COUNT ? names[state] : "?";
}
