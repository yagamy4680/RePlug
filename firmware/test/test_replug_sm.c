/* Runs the state machine against a small model of the board, 1 ms per step.
 * After every step the output rules in sequence.md are checked, and every
 * transition is checked against the allowed list. */
#include "replug_sm.h"

#include <stdio.h>
#include <stdlib.h>

static const char *test_name = "";
static int checks;

#define CHECK(cond)                                                         \
    do {                                                                    \
        checks++;                                                           \
        if (!(cond)) {                                                      \
            printf("FAIL %s: %s:%d: %s\n", test_name, __FILE__, __LINE__,   \
                   #cond);                                                  \
            exit(1);                                                        \
        }                                                                   \
    } while (0)

/* ---- Board model ---- */

typedef struct {
    rp_sm_t  sm;
    uint32_t now;
    /* Board. */
    double   rail_mv;
    double   io_mv;        /* Pico 3V3 */
    int32_t  load_ua;
    int      k2_lag;       /* ms until the contacts follow the coil */
    bool     contacts;
    int32_t  pipe_mv[3], pipe_ua[3]; /* conversion and I2C delay */
    /* Faults to inject. */
    bool     hub_reset, watchdog_off, wrong_identity;
    bool     monitor_dead;
    bool     j3_gone;
    bool     u15_stuck_on;
    bool     u15_dead;
    bool     backfeed;     /* something else holds the rail up */
    bool     sense_open;   /* broken 3V3 sense wire */
    bool     io_backfeed;  /* a probe or UART holds 3V3 up */
    bool     switch_fault;
    bool     alert;
    int32_t  force_mv;     /* 0: none */
    int32_t  force_ua;     /* 0: none */
} board_t;

/* Documented in the diagram, then "any state to Fault", then G10. */
static const char allowed[RP_STATE_COUNT][RP_STATE_COUNT] = {
    [RP_SAFE_OFF] = { [RP_MAKE] = 'd', [RP_FAULT] = 'f' },
    [RP_MAKE]     = { [RP_RAMP] = 'd', [RP_FAULT] = 'f', [RP_ISOLATE] = 'g' },
    [RP_RAMP]     = { [RP_ACTIVE] = 'd', [RP_SAMPLE] = 'd', [RP_FAULT] = 'd',
                      [RP_ISOLATE] = 'g' },
    [RP_SAMPLE]   = { [RP_UF2] = 'd', [RP_FAULT] = 'f', [RP_ISOLATE] = 'g' },
    [RP_UF2]      = { [RP_ACTIVE] = 'd', [RP_ISOLATE] = 'd', [RP_FAULT] = 'f' },
    [RP_ACTIVE]   = { [RP_ISOLATE] = 'd', [RP_FAULT] = 'd' },
    [RP_ISOLATE]  = { [RP_DRAIN] = 'd', [RP_FAULT] = 'f' },
    [RP_DRAIN]    = { [RP_SAFE_OFF] = 'd', [RP_FAULT] = 'd' },
    [RP_FAULT]    = { [RP_SAFE_OFF] = 'd' },
};
static long seen[RP_STATE_COUNT][RP_STATE_COUNT];

static void check_rules(const board_t *b, rp_state_t was, rp_outputs_t old)
{
    rp_state_t s = b->sm.state;
    rp_outputs_t o = b->sm.out;

    if (s != was) {
        if (!allowed[was][s]) {
            printf("FAIL %s: transition %s -> %s\n", test_name,
                   rp_state_name(was), rp_state_name(s));
            exit(1);
        }
        seen[was][s]++;
    }
    bool on = s == RP_RAMP || s == RP_SAMPLE || s == RP_UF2 || s == RP_ACTIVE;
    CHECK(o.u15_on == on);
    CHECK(o.usb_connect == (s == RP_SAMPLE || s == RP_UF2 || s == RP_ACTIVE));
    CHECK(!o.uart_connect || (s == RP_ACTIVE && !b->sense_open && b->io_mv > 2999));
    if (b->sm.cycle == RP_CYCLE_PROVEN) CHECK(on);
    CHECK(!o.u15_on || o.k2_closed);
    if (on || s == RP_MAKE || s == RP_ISOLATE) CHECK(o.k2_closed);
    if (s == RP_SAFE_OFF) CHECK(!o.k2_closed);
    if (o.k2_closed && !old.k2_closed) CHECK(s == RP_MAKE);
    if (!o.k2_closed && old.k2_closed) CHECK(!old.u15_on || s == RP_FAULT);
    if (o.sense_pullup) CHECK(!o.u15_on && !o.k2_closed && s == RP_SAFE_OFF);
    if (!b->sm.cfg.boot_wire) CHECK(!o.boot_low);
    if (o.run_low) CHECK(o.boot_low); /* RUN is always released first */
    if (o.boot_low) CHECK(s == RP_MAKE || s == RP_RAMP || s == RP_SAMPLE);
    CHECK((s == RP_FAULT) == (b->sm.fault != RP_FAULT_NONE));
}

static void board_step(board_t *b, rp_cmd_t cmd)
{
    rp_outputs_t o = b->sm.out;
    b->now++;

    if (o.k2_closed == b->contacts) {
        b->k2_lag = 0;
    } else if (++b->k2_lag >= 5) {
        b->contacts = o.k2_closed;
    }
    bool feed = b->contacts && ((o.u15_on && !b->u15_dead) || b->u15_stuck_on) &&
                !b->j3_gone;
    double target = feed || b->backfeed ? 5000 : 0;
    double tau = target > 0 ? 3 : 50;
    b->rail_mv += (target - b->rail_mv) / tau;
    target = b->rail_mv > 2000 || b->io_backfeed ? 3300 : 0;
    b->io_mv += (target - b->io_mv) / (target > 0 ? 3 : 30);
    int32_t ua = feed ? b->load_ua : 0;

    rp_inputs_t in = {
        .now_ms = b->now,
        .cmd = cmd,
        .switch_fault = b->switch_fault,
        .monitor_alert = b->alert,
        .watchdog_armed = !b->watchdog_off,
        .hub_reset = b->hub_reset,
        .matched_session = b->wrong_identity || !o.usb_connect ? 0 : b->sm.session,
        .probe_mv = o.sense_pullup ? (b->sense_open ? 580 : 310) : 0,
        .monitor_new = !b->monitor_dead && b->now % 2 == 0,
        .rail_mv = b->force_mv ? b->force_mv : b->pipe_mv[2],
        .current_ua = b->force_ua ? b->force_ua : b->pipe_ua[2],
        .j3_mv = b->j3_gone ? 0 : 5000,
        .io_mv = b->sense_open ? 0 : (int32_t)b->io_mv,
    };
    for (int i = 2; i > 0; i--) {
        b->pipe_mv[i] = b->pipe_mv[i - 1];
        b->pipe_ua[i] = b->pipe_ua[i - 1];
    }
    b->pipe_mv[0] = (int32_t)b->rail_mv;
    b->pipe_ua[0] = ua;

    rp_state_t was = b->sm.state;
    rp_step(&b->sm, &in);
    check_rules(b, was, o);
}

static void board_init_at(board_t *b, uint32_t now)
{
    *b = (board_t){ .now = now, .load_ua = 40000 };
    rp_config_t cfg = rp_default_config();
    cfg.boot_wire = true; /* exercise the optional fixture in legacy sequences */
    cfg.probe_min_mv = 270; /* synthetic per-board calibration */
    cfg.probe_max_mv = 350;
    rp_init(&b->sm, &cfg, now, RP_POWER_ON, NULL);
    for (int i = 0; i < 10; i++) board_step(b, RP_CMD_NONE);
    CHECK(b->sm.state == RP_SAFE_OFF);
}

static void board_init(board_t *b) { board_init_at(b, 1000); }

static void run(board_t *b, int ms)
{
    while (ms-- > 0) board_step(b, RP_CMD_NONE);
}

/* Steps until the state is reached, returning the ms taken. */
static int until(board_t *b, rp_state_t s, int limit)
{
    int t = 0;
    while (b->sm.state != s) {
        if (t++ >= limit) {
            printf("FAIL %s: no %s in %d ms, still %s\n", test_name,
                   rp_state_name(s), limit, rp_state_name(b->sm.state));
            exit(1);
        }
        board_step(b, RP_CMD_NONE);
    }
    return t;
}

static rp_reply_t send(board_t *b, rp_cmd_t cmd)
{
    board_step(b, cmd);
    return b->sm.reply;
}

/* Brings a fresh board to the given state by the documented route. */
static void bring_to(board_t *b, rp_state_t s)
{
    board_init(b);
    if (s == RP_SAFE_OFF) return;
    bool boot = s == RP_SAMPLE || s == RP_UF2;
    CHECK(send(b, boot ? RP_CMD_START_BOOTSEL : RP_CMD_START_NORMAL) == RP_REPLY_OK);
    if (s == RP_ISOLATE || s == RP_DRAIN) {
        until(b, RP_ACTIVE, 200);
        CHECK(send(b, RP_CMD_OFF) == RP_REPLY_OK);
    }
    if (s == RP_FAULT) {
        until(b, RP_ACTIVE, 200);
        b->alert = true;
        run(b, 1);
        b->alert = false;
    }
    until(b, s, 300);
}

/* ---- Tests ---- */

static void test_normal_cycle(void)
{
    board_t b;
    board_init(&b);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_MAKE && b.sm.out.k2_closed && !b.sm.out.u15_on);
    CHECK(!b.sm.out.run_low && !b.sm.out.boot_low);
    CHECK(until(&b, RP_RAMP, 50) == 20);
    until(&b, RP_ACTIVE, 100);
    CHECK(b.rail_mv > 4400);
    run(&b, 500);
    CHECK(send(&b, RP_CMD_OFF) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_ISOLATE);
    CHECK(!b.sm.out.usb_connect && !b.sm.out.u15_on && b.sm.out.k2_closed);
    until(&b, RP_DRAIN, 1);
    until(&b, RP_SAFE_OFF, 1000);
    CHECK(b.rail_mv < 300);
    CHECK(b.sm.last_end == RP_END_HOST_OFF);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OFF_CHECK_PENDING);
    run(&b, 650);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OK); /* and again */
}

static void test_bootsel_cycle(void)
{
    board_t b;
    board_init(&b);
    CHECK(send(&b, RP_CMD_START_BOOTSEL) == RP_REPLY_OK);
    CHECK(b.sm.out.run_low && b.sm.out.boot_low && !b.sm.out.u15_on);
    until(&b, RP_RAMP, 50);
    CHECK(b.sm.out.run_low && b.sm.out.boot_low);
    until(&b, RP_SAMPLE, 100);
    CHECK(b.sm.out.usb_connect && !b.sm.out.uart_connect);
    int run_hold = 0, boot_hold = 0;
    while (b.sm.out.run_low) { board_step(&b, RP_CMD_NONE); run_hold++; }
    while (b.sm.out.boot_low) { board_step(&b, RP_CMD_NONE); boot_hold++; }
    CHECK(run_hold == 20 && boot_hold == 10);
    CHECK(b.sm.state == RP_UF2);
    run(&b, 100);
    CHECK(send(&b, RP_CMD_UF2_DONE) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_ACTIVE && b.sm.out.usb_connect);
}

static void test_uf2_cancel_and_timeout(void)
{
    board_t b;
    bring_to(&b, RP_UF2);
    CHECK(send(&b, RP_CMD_OFF) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_ISOLATE);

    bring_to(&b, RP_UF2);
    int t = 0;
    while (b.sm.state == RP_UF2 && t < 70000) {
        board_step(&b, t++ % 500 == 0 ? RP_CMD_RENEW_LEASE : RP_CMD_NONE);
    }
    CHECK(t == 60000);
    CHECK(b.sm.last_end == RP_END_UF2_TIMEOUT);
    until(&b, RP_SAFE_OFF, 1100);
    run(&b, 5000);
    CHECK(b.sm.state == RP_SAFE_OFF); /* no automatic retry */
}

static void test_lease(void)
{
    static const rp_state_t states[] = { RP_ACTIVE, RP_UF2 };
    for (int i = 0; i < 2; i++) {
        board_t b;
        bring_to(&b, states[i]);
        for (int k = 0; k < 10; k++) {
            CHECK(send(&b, RP_CMD_RENEW_LEASE) == RP_REPLY_OK);
            run(&b, 1500);
        }
        CHECK(b.sm.state == states[i]);
        CHECK(until(&b, RP_ISOLATE, 600) == 500);
        CHECK(b.sm.last_end == RP_END_LEASE_LOST);
        CHECK(send(&b, RP_CMD_RENEW_LEASE) == RP_REPLY_WRONG_STATE);
        until(&b, RP_SAFE_OFF, 1100);
    }
}

static void test_lease_lost_while_starting(void)
{
    static const rp_state_t states[] = { RP_MAKE, RP_RAMP, RP_SAMPLE };
    for (int i = 0; i < 3; i++) {
        board_t b;
        bring_to(&b, states[i]);
        b.sm.cfg.lease_ms = 1;
        run(&b, 1);
        CHECK(b.sm.state == RP_ISOLATE && b.sm.last_end == RP_END_LEASE_LOST);
        until(&b, RP_SAFE_OFF, 1100);
        bring_to(&b, states[i]);
        CHECK(send(&b, RP_CMD_OFF) == RP_REPLY_OK && b.sm.state == RP_ISOLATE);
        until(&b, RP_SAFE_OFF, 1100);
    }
}

static void test_preflight(void)
{
    board_t b;
    board_init(&b);
    b.j3_gone = true;
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_NO_J3);
    b.j3_gone = false;
    b.backfeed = true;
    run(&b, 20);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_RAIL_NOT_LOW);
    CHECK(b.sm.state == RP_SAFE_OFF && !b.sm.out.k2_closed);
    run(&b, 100);
    CHECK(b.sm.state == RP_SAFE_OFF); /* a refused request is not kept */

    b = (board_t){ .now = 7, .monitor_dead = true };
    rp_init(&b.sm, NULL, b.now, RP_POWER_ON, NULL);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_NO_MEASUREMENT);
    CHECK(until(&b, RP_FAULT, 60) == 49);
    CHECK(b.sm.fault == RP_FAULT_MONITOR_LOST);
}

static void test_wrong_state_commands(void)
{
    board_t b;
    bring_to(&b, RP_SAFE_OFF);
    CHECK(send(&b, RP_CMD_OFF) == RP_REPLY_OK);
    CHECK(send(&b, RP_CMD_RENEW_LEASE) == RP_REPLY_WRONG_STATE);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_WRONG_STATE);
    CHECK(send(&b, RP_CMD_UART_ON) == RP_REPLY_WRONG_STATE);
    bring_to(&b, RP_ACTIVE);
    CHECK(send(&b, RP_CMD_START_BOOTSEL) == RP_REPLY_WRONG_STATE);
    CHECK(send(&b, RP_CMD_UF2_DONE) == RP_REPLY_WRONG_STATE);
    CHECK(b.sm.state == RP_ACTIVE);
    bring_to(&b, RP_FAULT);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_FAULTED);
    CHECK(send(&b, RP_CMD_OFF) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_FAULT);
    CHECK(send(&b, RP_CMD_NONE) == RP_REPLY_NONE);
}

static void test_uart(void)
{
    board_t b;
    bring_to(&b, RP_ACTIVE);
    run(&b, 100);
    CHECK(!b.sm.out.uart_connect);
    CHECK(send(&b, RP_CMD_UART_ON) == RP_REPLY_OK && b.sm.out.uart_connect);
    CHECK(send(&b, RP_CMD_UART_OFF) == RP_REPLY_OK && !b.sm.out.uart_connect);

    bring_to(&b, RP_ACTIVE); /* asked too early: waits for the I/O rail */
    CHECK(send(&b, RP_CMD_UART_ON) == RP_REPLY_OK && !b.sm.out.uart_connect);
    int t = 1;
    while (!b.sm.out.uart_connect && t < 100) { run(&b, 1); t++; }
    CHECK(t >= 5 && t <= 40);
    b.sense_open = true; /* opens at once, without a fault */
    run(&b, 1);
    CHECK(!b.sm.out.uart_connect && b.sm.state == RP_ACTIVE);
    b.sense_open = false;
    run(&b, 10);
    CHECK(!b.sm.out.uart_connect);
    run(&b, 20);
    CHECK(b.sm.out.uart_connect);

    send(&b, RP_CMD_OFF);
    CHECK(!b.sm.out.uart_connect);
    until(&b, RP_SAFE_OFF, 1100);
    run(&b, 650);
    send(&b, RP_CMD_START_NORMAL);
    until(&b, RP_ACTIVE, 200);
    run(&b, 100);
    CHECK(!b.sm.out.uart_connect); /* the old request is forgotten */

    send(&b, RP_CMD_OFF); /* and so is the old rail check */
    until(&b, RP_SAFE_OFF, 1100);
    run(&b, 650);
    send(&b, RP_CMD_START_NORMAL);
    until(&b, RP_ACTIVE, 200);
    CHECK(send(&b, RP_CMD_UART_ON) == RP_REPLY_OK && !b.sm.out.uart_connect);
}

/* Off, wait, and on again; returns once 3V3 has had time to settle. */
static void cycle(board_t *b, int off_ms)
{
    CHECK(send(b, RP_CMD_OFF) == RP_REPLY_OK);
    until(b, RP_SAFE_OFF, 1100);
    run(b, off_ms);
    CHECK(send(b, RP_CMD_START_NORMAL) == RP_REPLY_OK);
    until(b, RP_ACTIVE, 200);
    run(b, 50);
}

static void begin_off(board_t *b)
{
    bring_to(b, RP_ACTIVE);
    run(b, 50);
    CHECK(b->sm.cycle == RP_CYCLE_NONE);
    CHECK(send(b, RP_CMD_OFF) == RP_REPLY_OK);
    CHECK(b->sm.cycle == RP_CYCLE_WAS_ON);
    until(b, RP_SAFE_OFF, 1100);
}

static void test_cycle_proof(void)
{
    board_t b;
    begin_off(&b);
    run(&b, 250);
    CHECK(b.sm.cycle == RP_CYCLE_WAS_ON);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OFF_CHECK_PENDING);
    run(&b, 400);
    CHECK(b.sm.cycle == RP_CYCLE_OFF_SEEN && b.sm.low_time_ms >= 500);
    send(&b, RP_CMD_START_NORMAL); /* cancel before U15 was enabled */
    send(&b, RP_CMD_OFF);
    until(&b, RP_SAFE_OFF, 1100);
    CHECK(b.sm.cycle == RP_CYCLE_OFF_SEEN);
    b.wrong_identity = true;
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OK);
    until(&b, RP_ACTIVE, 200);
    run(&b, 50);
    CHECK(b.sm.cycle != RP_CYCLE_PROVEN);
    b.wrong_identity = false;
    run(&b, 1);
    CHECK(b.sm.cycle == RP_CYCLE_PROVEN);
    cycle(&b, 650);
    CHECK(b.sm.cycle == RP_CYCLE_PROVEN);
    b.hub_reset = true;
    run(&b, 1);
    CHECK(b.sm.fault == RP_FAULT_HUB_RESET && b.sm.cycle == RP_CYCLE_NONE);

    begin_off(&b);
    run(&b, 650);
    b.io_backfeed = true; /* probe now powers the target */
    run(&b, 50);
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_RAIL_NOT_LOW);
    CHECK(b.sm.state == RP_SAFE_OFF && b.sm.cycle == RP_CYCLE_NONE);

    bring_to(&b, RP_ACTIVE);
    run(&b, 50);
    b.sense_open = true;
    run(&b, 50);
    cycle(&b, 650);
    b.sense_open = false;
    run(&b, 100);
    CHECK(b.sm.cycle == RP_CYCLE_NONE); /* missing initial high */

    bring_to(&b, RP_UF2);
    run(&b, 50);
    b.alert = true;
    run(&b, 1);
    b.alert = false;
    run(&b, 700);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
    CHECK(b.sm.cycle == RP_CYCLE_NONE);
}

static void test_off_window(void)
{
    board_t b;
    for (int second = 0; second < 2; ++second) {
        begin_off(&b);
        for (int t=0; t<800 && b.sm.sense != (second ? RP_RECHECK : RP_PULSE); t++)
            run(&b, 1);
        CHECK(b.sm.out.sense_pullup);
        b.sense_open = true;
        run(&b, 20);
        b.sense_open = false; /* restored before power returns */
        CHECK(!b.sm.out.sense_pullup && b.sm.cycle == RP_CYCLE_NONE);
        run(&b, 600);
        CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_OK);
        until(&b, RP_ACTIVE, 200);
        run(&b, 100);
        CHECK(b.sm.cycle == RP_CYCLE_NONE);
    }
    bring_to(&b, RP_ACTIVE);
    run(&b, 50);
    send(&b, RP_CMD_OFF);
    b.sense_open = true;
    run(&b, 3);
    CHECK(b.sm.cycle == RP_CYCLE_NONE); /* implausibly fast decay */
    begin_off(&b);
    b.sm.cfg.probe_min_mv = 0;
    run(&b, 800);
    CHECK(b.sm.cycle == RP_CYCLE_NONE); /* no calibration */
    begin_off(&b);
    run(&b, 150);
    b.now += 8;
    run(&b, 650);
    CHECK(b.sm.cycle == RP_CYCLE_NONE); /* lost evidence */
    begin_off(&b);
    run(&b, 200);
    b.io_backfeed = true;
    run(&b, 10);
    CHECK(b.sm.cycle == RP_CYCLE_NONE);
    begin_off(&b);
    run(&b, 200);
    b.monitor_dead = true;
    run(&b, 100);
    CHECK(b.sm.fault == RP_FAULT_MONITOR_LOST && b.sm.cycle == RP_CYCLE_NONE);
}

static void test_reset_latch(void)
{
    board_t b;
    const rp_state_t states[] = {RP_MAKE, RP_RAMP, RP_SAMPLE, RP_UF2, RP_ACTIVE};
    for (size_t i=0; i<sizeof states / sizeof states[0]; ++i) {
        bring_to(&b,states[i]);
        rp_scratch_t log=rp_snapshot(&b.sm);
        rp_init(&b.sm,NULL,b.now,RP_WATCHDOG_RESET,&log);
        CHECK(b.sm.prior_valid && b.sm.prior.state == states[i] && b.sm.prior.session == 1);
        CHECK(b.sm.fault == RP_FAULT_WATCHDOG && b.sm.state == RP_FAULT);
        CHECK(!b.sm.out.u15_on && !b.sm.out.k2_closed && !b.sm.out.usb_connect);
        CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_FAULTED);
        run(&b, 900);
        CHECK(b.sm.state == RP_FAULT);
        CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
        CHECK(b.sm.state == RP_SAFE_OFF && !b.sm.out.u15_on);
    }
    rp_scratch_t bad={0};
    rp_init(&b.sm,NULL,b.now,RP_BROWNOUT_RESET,&bad);
    CHECK(!b.sm.prior_valid && b.sm.fault == RP_FAULT_BROWNOUT);
    rp_init(&b.sm,NULL,b.now,RP_UNKNOWN_RESET,NULL);
    CHECK(b.sm.state == RP_FAULT && b.sm.fault == RP_FAULT_UNCERTAIN_RESET);
    rp_scratch_t latched=rp_snapshot(&b.sm);
    rp_init(&b.sm,NULL,b.now,RP_POWER_ON,&latched);
    CHECK(b.sm.state == RP_FAULT && b.sm.prior_valid);
}

static void test_direct(void)
{
    board_t b;
    board_init(&b);
    rp_init(&b.sm,NULL,b.now,RP_POWER_ON,NULL);
    run(&b, 25);
    CHECK(!b.sm.cfg.boot_wire && b.sm.cfg.current_max_ua == 300000);
    CHECK(send(&b,RP_CMD_START_BOOTSEL)==RP_REPLY_NO_BOOT_WIRE);
    CHECK(b.sm.state==RP_SAFE_OFF && !b.sm.out.k2_closed);
    b.watchdog_off=true;
    CHECK(send(&b,RP_CMD_START_NORMAL)==RP_REPLY_WATCHDOG_REQUIRED);
    b.watchdog_off=false;
    CHECK(send(&b,RP_CMD_START_NORMAL)==RP_REPLY_OK);
    until(&b,RP_ACTIVE,200);
    b.watchdog_off=true;
    run(&b,1);
    CHECK(b.sm.fault==RP_FAULT_WATCHDOG_LOST);
    bring_to(&b,RP_RAMP);
    b.force_ua=300001;
    run(&b,2);
    CHECK(b.sm.fault==RP_FAULT_CURRENT);
}

static void test_fault_from_every_state(void)
{
    for (int s = 0; s < RP_FAULT; s++) {
        for (int kind = 0; kind < 3; kind++) {
            board_t b;
            bring_to(&b, (rp_state_t)s);
            bool closed = b.sm.out.k2_closed;
            if (kind == 0) b.switch_fault = true;
            if (kind == 1) b.alert = true;
            if (kind == 2) {
                b.monitor_dead = true;
                b.sm.cfg.monitor_timeout_ms = 0;
            }
            run(&b, 1);
            CHECK(b.sm.state == RP_FAULT);
            CHECK(b.sm.fault == (kind == 0 ? RP_FAULT_SWITCH
                                 : kind == 1 ? RP_FAULT_ALERT
                                             : RP_FAULT_MONITOR_LOST));
            /* Everything but K2 is off in the same step. */
            CHECK(!b.sm.out.u15_on && !b.sm.out.usb_connect &&
                  !b.sm.out.uart_connect && !b.sm.out.run_low &&
                  !b.sm.out.boot_low);
            CHECK(closed || !b.sm.out.k2_closed);
            run(&b, 51);
            CHECK(!b.sm.out.k2_closed);
        }
    }
}

static void test_relay_bound(void)
{
    board_t b;
    bring_to(&b, RP_ACTIVE); /* no monitor: the bound opens K2 */
    b.monitor_dead = true;
    until(&b, RP_FAULT, 60);
    CHECK(b.sm.out.k2_closed);
    run(&b, 49);
    CHECK(b.sm.out.k2_closed);
    run(&b, 1);
    CHECK(!b.sm.out.k2_closed);

    bring_to(&b, RP_ACTIVE); /* working monitor: opens once current is gone */
    b.alert = true;
    until(&b, RP_FAULT, 2);
    int t = 0;
    while (b.sm.out.k2_closed) { run(&b, 1); t++; }
    CHECK(t >= 5 && t <= 10);
}

/* A reading taken before the last switching must not be believed. */
static void test_old_measurements(void)
{
    board_t b;
    bring_to(&b, RP_RAMP);
    b.force_mv = 5000;
    b.force_ua = 40000;
    CHECK(until(&b, RP_ACTIVE, 20) >= 5);

    bring_to(&b, RP_ACTIVE);
    b.force_ua = 1;
    b.sm.current_ua = 1;
    b.sm.cfg.current_min_ua = 0;
    send(&b, RP_CMD_OFF);
    int t = 0;
    while (b.sm.out.k2_closed) { run(&b, 1); t++; }
    CHECK(t >= 5);
    b.force_mv = 1;
    b.sm.cfg.relay_release_ms = 0;
    CHECK(until(&b, RP_SAFE_OFF, 20) >= 5);

    board_init(&b); /* reset waits for a reading after K2 opened */
    send(&b, RP_CMD_START_NORMAL);
    b.sm.cfg.relay_release_ms = 0;
    b.alert = true;
    run(&b, 1);
    b.alert = false;
    CHECK(!b.sm.out.k2_closed);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
}

static void test_reset_waits_for_relay(void)
{
    board_t b;
    board_init(&b);
    send(&b, RP_CMD_START_NORMAL);
    b.alert = true;
    run(&b, 1);
    b.alert = false;
    run(&b, 7);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    run(&b, 2);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);

    /* Shorted output: rail low, current high, K2 still closed. */
    bring_to(&b, RP_ACTIVE);
    b.u15_stuck_on = true;
    b.force_mv = 1;
    run(&b, 20);
    CHECK(b.sm.state == RP_FAULT && b.sm.out.k2_closed);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
}

static void test_supply_faults(void)
{
    board_t b;
    bring_to(&b, RP_RAMP);
    b.u15_dead = true;
    until(&b, RP_FAULT, 110);
    CHECK(b.sm.fault == RP_FAULT_RAMP_TIMEOUT);

    bring_to(&b, RP_RAMP); /* no current at all is out of range */
    b.load_ua = 0;
    until(&b, RP_FAULT, 110);
    CHECK(b.sm.fault == RP_FAULT_RAMP_TIMEOUT);

    bring_to(&b, RP_MAKE);
    b.backfeed = true;
    until(&b, RP_FAULT, 10);
    CHECK(b.sm.fault == RP_FAULT_RAIL_EARLY);

    static const rp_state_t states[] = { RP_SAMPLE, RP_UF2, RP_ACTIVE };
    for (int i = 0; i < 3; i++) {
        bring_to(&b, states[i]);
        b.j3_gone = true;
        run(&b, 1);
        CHECK(b.sm.fault == RP_FAULT_J3_LOST);
        bring_to(&b, states[i]);
        b.force_mv = 4300;
        run(&b, 2);
        CHECK(b.sm.fault == RP_FAULT_RAIL_LOW);
        bring_to(&b, states[i]);
        b.force_mv = 5600;
        run(&b, 2);
        CHECK(b.sm.fault == RP_FAULT_RAIL_HIGH);
        bring_to(&b, states[i]);
        b.load_ua = 360000;
        run(&b, 6);
        CHECK(b.sm.fault == RP_FAULT_CURRENT);
        CHECK(b.sm.last_end == RP_END_FAULT);
    }
}

static void test_drain_faults(void)
{
    board_t b;
    bring_to(&b, RP_ACTIVE);
    b.u15_stuck_on = true;
    send(&b, RP_CMD_OFF);
    CHECK(until(&b, RP_FAULT, 60) == 50);
    CHECK(b.sm.fault == RP_FAULT_CURRENT_DECAY);
    CHECK(!b.sm.out.k2_closed); /* the bound has already passed */

    bring_to(&b, RP_ACTIVE);
    b.backfeed = true;
    send(&b, RP_CMD_OFF);
    while (b.sm.out.k2_closed) run(&b, 1);
    CHECK(until(&b, RP_FAULT, 1100) == 1000);
    CHECK(b.sm.fault == RP_FAULT_DISCHARGE_TIMEOUT);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    b.backfeed = false;
    run(&b, 300);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
}

static void test_fault_reset(void)
{
    board_t b;
    bring_to(&b, RP_ACTIVE);
    b.switch_fault = true;
    run(&b, 500);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    b.switch_fault = false;
    b.alert = true; /* a later cause does not replace the first */
    run(&b, 1);
    CHECK(b.sm.fault == RP_FAULT_SWITCH);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    b.alert = false;
    run(&b, 5000);
    CHECK(b.sm.state == RP_FAULT); /* the early resets were not kept */
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
    CHECK(b.sm.state == RP_SAFE_OFF && b.sm.fault == RP_FAULT_NONE);

    bring_to(&b, RP_ACTIVE); /* rail still up right after the fault */
    b.alert = true;
    run(&b, 1);
    b.alert = false;
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);

    bring_to(&b, RP_ACTIVE); /* J3 must be back */
    b.j3_gone = true;
    run(&b, 500);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    b.j3_gone = false;
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);

    bring_to(&b, RP_ACTIVE); /* the monitor must be back */
    b.monitor_dead = true;
    run(&b, 1000);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_CAUSE_PRESENT);
    b.monitor_dead = false;
    run(&b, 2);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
}

static void test_fault_beats_command(void)
{
    board_t b;
    board_init(&b);
    b.alert = true;
    CHECK(send(&b, RP_CMD_START_NORMAL) == RP_REPLY_FAULTED);
    CHECK(b.sm.state == RP_FAULT && !b.sm.out.k2_closed);
}

static void test_timer_wrap(void)
{
    for (uint32_t back = 1; back < 1500; back += 7) {
        board_t b;
        board_init_at(&b, UINT32_MAX - back);
        send(&b, RP_CMD_START_BOOTSEL);
        until(&b, RP_UF2, 200);
        send(&b, RP_CMD_UF2_DONE);
        run(&b, 100);
        send(&b, RP_CMD_OFF);
        until(&b, RP_SAFE_OFF, 1000);
    }
    /* Long idle, over half the timer range, then a fault and its reset. */
    board_t b;
    board_init(&b);
    b.now += 0x90000000u;
    b.now &= ~1u;
    b.sm.monitor_ms = b.now; /* as if samples had kept arriving */
    b.alert = true;
    run(&b, 1);
    CHECK(b.sm.fault == RP_FAULT_ALERT);
    b.alert = false;
    run(&b, 2);
    CHECK(send(&b, RP_CMD_RESET_FAULT) == RP_REPLY_OK);
}

/* Random commands and board failures; check_rules() is the assertion. */
static void test_random(void)
{
    uint32_t x = 12345;
    board_t b;
    board_init(&b);
    for (long i = 0; i < 3000000; i++) {
        x = x * 1664525u + 1013904223u;
        uint32_t r = x >> 8;
        rp_cmd_t cmd = RP_CMD_NONE;
        if (r % 97 == 0) cmd = (rp_cmd_t)(1 + r / 97 % 8);
        uint32_t k = r % 6007;
        if (k == 1) b.monitor_dead = true;
        if (k == 2) b.j3_gone = true;
        if (k == 3) b.switch_fault = true;
        if (k == 4) b.alert = true;
        if (k == 5) b.backfeed = true;
        if (k == 6) b.u15_stuck_on = true;
        if (k == 7) b.u15_dead = true;
        if (k == 8) b.load_ua = 400000;
        if (k == 9) b.sense_open = true;
        if (k >= 10 && k < 40) {
            b.monitor_dead = b.j3_gone = b.switch_fault = b.alert = false;
            b.backfeed = b.u15_stuck_on = b.u15_dead = false;
            b.sense_open = false;
            b.load_ua = 40000;
        }
        board_step(&b, cmd);
    }
}

static void test_transition_coverage(void)
{
    for (int i = 0; i < RP_STATE_COUNT; i++) {
        for (int j = 0; j < RP_STATE_COUNT; j++) {
            if (allowed[i][j] && !seen[i][j]) {
                printf("FAIL never seen: %s -> %s\n",
                       rp_state_name((rp_state_t)i), rp_state_name((rp_state_t)j));
                exit(1);
            }
        }
    }
}

int main(void)
{
    static const struct { const char *name; void (*fn)(void); } tests[] = {
#define T(f) { #f, f }
        T(test_normal_cycle), T(test_bootsel_cycle),
        T(test_uf2_cancel_and_timeout), T(test_lease),
        T(test_lease_lost_while_starting), T(test_preflight),
        T(test_wrong_state_commands), T(test_uart), T(test_cycle_proof),
        T(test_off_window), T(test_reset_latch), T(test_direct),
        T(test_fault_from_every_state), T(test_relay_bound),
        T(test_old_measurements), T(test_reset_waits_for_relay),
        T(test_supply_faults), T(test_drain_faults), T(test_fault_reset),
        T(test_fault_beats_command), T(test_timer_wrap),
        T(test_transition_coverage), /* directed tests alone reach them all */
        T(test_random),
    };
    int n = (int)(sizeof tests / sizeof tests[0]);
    for (int i = 0; i < n; i++) {
        test_name = tests[i].name;
        tests[i].fn();
        printf("ok   %s\n", test_name);
    }
    printf("%d tests passed, %d checks\n", n, checks);
    return 0;
}
