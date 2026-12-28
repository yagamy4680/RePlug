/*
 * RePlug controller state machine (U7, one Pico 2 channel).
 *
 * Implements docs/pcb/design/sequence.md. No hardware access, no heap, no
 * globals: the caller samples inputs, calls rp_step() and applies the outputs.
 * Anything the design notes do not settle is marked GUESS and explained in
 * README.md under the same number.
 */
#ifndef REPLUG_SM_H
#define REPLUG_SM_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    RP_SAFE_OFF,
    RP_MAKE,
    RP_RAMP,
    RP_SAMPLE,
    RP_UF2,
    RP_ACTIVE,
    RP_ISOLATE,
    RP_DRAIN,
    RP_FAULT,
    RP_STATE_COUNT
} rp_state_t;

/* One command per step. The caller must deliver each host command once. */
typedef enum {
    RP_CMD_NONE,
    RP_CMD_START_NORMAL,  /* grants the lease for a new session */
    RP_CMD_START_BOOTSEL, /* grants the lease for a new session */
    RP_CMD_RENEW_LEASE,
    RP_CMD_OFF,           /* also the UF2 "cancel" */
    RP_CMD_UF2_DONE,      /* host saw a verified flash, reboot, enumeration */
    RP_CMD_UART_ON,
    RP_CMD_UART_OFF,
    RP_CMD_RESET_FAULT
} rp_cmd_t;

typedef enum {
    RP_REPLY_NONE, /* no command in this step */
    RP_REPLY_OK,
    RP_REPLY_WRONG_STATE,
    RP_REPLY_FAULTED,         /* a fault is latched; reset it first */
    RP_REPLY_NO_MEASUREMENT,  /* preflight: monitor has not reported yet */
    RP_REPLY_NO_J3,           /* preflight: no supply on J3 */
    RP_REPLY_RAIL_NOT_LOW,    /* preflight: DUT_5V is not discharged */
    RP_REPLY_NO_BOOT_WIRE,
    RP_REPLY_WATCHDOG_REQUIRED,
    RP_REPLY_OFF_CHECK_PENDING,
    RP_REPLY_CAUSE_PRESENT    /* fault reset refused */
} rp_reply_t;

typedef enum {
    RP_FAULT_NONE,
    RP_FAULT_SWITCH,            /* U15 FAULT_N */
    RP_FAULT_ALERT,             /* U13 ALERT_N */
    RP_FAULT_MONITOR_LOST,      /* no recent U13 sample */
    RP_FAULT_J3_LOST,
    RP_FAULT_RAIL_EARLY,        /* DUT_5V live while U15 is off, in Make */
    RP_FAULT_RAMP_TIMEOUT,
    RP_FAULT_RAIL_HIGH,
    RP_FAULT_RAIL_LOW,
    RP_FAULT_CURRENT,
    RP_FAULT_CURRENT_DECAY,     /* current still flowing with U15 off */
    RP_FAULT_WATCHDOG,
    RP_FAULT_BROWNOUT,
    RP_FAULT_UNCERTAIN_RESET,
    RP_FAULT_WATCHDOG_LOST,
    RP_FAULT_HUB_RESET,
    RP_FAULT_DISCHARGE_TIMEOUT
} rp_fault_t;

/* Evidence for a full power cycle, from the Pico 3V3 sense input (A1). An open
 * sense wire reads as 0 V, so a low reading alone never counts as proof. */
typedef enum {
    RP_CYCLE_NONE,     /* no evidence */
    RP_CYCLE_WAS_ON,   /* 3V3 was live when power was cut; not seen low yet */
    RP_CYCLE_OFF_SEEN, /* both low, dwell and wire checks passed */
    RP_CYCLE_PROVEN    /* live again and host matched this session */
} rp_cycle_t;

/* Why the last session ended. This does not say that Pico 3V3 is off. */
typedef enum {
    RP_END_NONE,
    RP_END_HOST_OFF,
    RP_END_LEASE_LOST,
    RP_END_UF2_TIMEOUT,
    RP_END_FAULT
} rp_end_t;

typedef struct {
    bool boot_wire;          /* false for direct wiring */
    int32_t probe_min_mv;    /* raw GP27 ADC, calibrated per board */
    int32_t probe_max_mv;    /* zero bounds disable cold-start credit */
    /* From sequence.md, "subject to verification". */
    uint32_t make_settle_ms;       /* 20 */
    uint32_t run_hold_ms;          /* 20, after valid power */
    uint32_t boot_hold_ms;         /* 10, after RUN release */
    uint32_t discharge_ms;         /* 1000 */
    int32_t  rail_low_mv;          /* 300 */
    /* GUESS: not in the notes. */
    uint32_t ramp_timeout_ms;      /* G1 */
    uint32_t relay_open_max_ms;    /* G2: U15 off to K2 open, worst case */
    uint32_t relay_release_ms;     /* G2: K2 coil off to contacts open */
    uint32_t monitor_timeout_ms;   /* G3 */
    uint32_t monitor_latency_ms;   /* G3: age of data in a new sample */
    uint32_t lease_ms;             /* G4 */
    uint32_t uf2_timeout_ms;       /* G5 */
    uint32_t io_settle_ms;         /* G6: steady 3V3 reading before use */
    int32_t  io_on_mv;             /* G6: Pico 3V3 counts as live */
    int32_t  io_off_mv;            /* G6: Pico 3V3 counts as off */
    int32_t  rail_min_mv;          /* G7 */
    int32_t  rail_max_mv;          /* G7 */
    int32_t  current_min_ua;       /* G7 */
    int32_t  current_max_ua;       /* G7 */
    int32_t  current_off_ua;       /* G7: counts as decayed */
    int32_t  j3_min_mv;            /* G7 */
} rp_config_t;

typedef struct {
    uint32_t now_ms;        /* free running, may wrap */
    rp_cmd_t cmd;
    bool     watchdog_armed;
    bool     hub_reset;       /* latched event since the previous step */
    uint32_t matched_session; /* host verified expected hub port AND device, 0 = no match */
    int32_t  probe_mv;        /* raw GP27 during pull-up, no divider correction */
    bool     switch_fault;  /* U15 FAULT_N low, or latched low since last step */
    bool     monitor_alert; /* U13 ALERT_N low, or latched low since last step */
    bool     monitor_new;   /* a U13 read completed since the last step */
    int32_t  rail_mv;       /* DUT_5V, used only when monitor_new */
    int32_t  current_ua;    /* RS2, used only when monitor_new */
    int32_t  j3_mv;         /* USB_5V from GP26, divider already undone */
    int32_t  io_mv;         /* Pico 3V3 from GP27, divider already undone */
} rp_inputs_t;

/* Logical levels; true is the active meaning. When turning things off, apply
 * in this order: usb, uart, run/boot, u15, k2. See README.md for the pins. */
typedef struct {
    bool sense_pullup; /* enable only while K2 and U15 are off */
    bool usb_connect;
    bool uart_connect;
    bool run_low;
    bool boot_low;
    bool u15_on;
    bool k2_closed;
} rp_outputs_t;

typedef enum {
    RP_POWER_ON, RP_WATCHDOG_RESET, RP_BROWNOUT_RESET, RP_UNKNOWN_RESET
} rp_reset_t;

/* Four 32-bit watchdog scratch words. The adapter writes the seal last. */
typedef struct {
    uint32_t state, fault, session, seal;
} rp_scratch_t;

typedef enum {
    RP_WAIT_LOW, RP_PULSE, RP_SETTLE, RP_DWELL, RP_RECHECK, RP_RELEASE
} rp_sense_t;

typedef struct {
    rp_config_t  cfg;
    rp_reset_t   reset_reason;
    rp_scratch_t prior;
    bool         prior_valid;
    uint32_t     session;
    uint32_t     low_time_ms;  /* measured uninterrupted interval, before recheck */
    rp_sense_t   sense;
    uint32_t     phase_ms;
    uint32_t     last_step_ms;
    bool         first_low;
    rp_state_t   state;
    rp_outputs_t out;
    rp_reply_t   reply;     /* answer to the command in the last step */
    rp_fault_t   fault;     /* first cause, kept until reset */
    rp_end_t     last_end;
    rp_cycle_t   cycle;
    /* Private. */
    bool     bootsel;
    bool     uart_wanted;
    bool     io_steady;
    int8_t   io_level;      /* 1 on, -1 off, 0 between */
    bool     monitor_ok;
    bool     monitor_seen;
    bool     measured;
    int32_t  rail_mv;
    int32_t  current_ua;
    uint32_t io_since_ms;
    uint32_t entered_ms;
    uint32_t lease_from_ms;
    uint32_t monitor_ms;
    uint32_t rail_valid_ms;
    uint32_t run_release_ms;
    uint32_t u15_off_ms;
    uint32_t k2_open_ms;
    uint32_t switched_ms;
} rp_sm_t;

rp_config_t rp_default_config(void);
/* Specify the hardware cause explicitly. An unknown cause starts latched off. */
void rp_init(rp_sm_t *sm, const rp_config_t *cfg, uint32_t now_ms,
             rp_reset_t reason, const rp_scratch_t *saved);
rp_scratch_t rp_snapshot(const rp_sm_t *sm);
/* Never blocks. Call at least every millisecond or so. */
void rp_step(rp_sm_t *sm, const rp_inputs_t *in);

const char *rp_state_name(rp_state_t state);

#endif
