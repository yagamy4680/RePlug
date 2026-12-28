[繁體中文](README.zh-TW.md)

# Draft C · Host-side controller model

Run from the repository root. There is no Pico SDK driver or hardware binary yet.

~~~sh
cmake -S firmware -B /tmp/replug-c
cmake --build /tmp/replug-c
ctest --test-dir /tmp/replug-c --output-on-failure
~~~

[API](include/replug_sm.h) · [C11](src/replug_sm.c) · [Tests](test/test_replug_sm.c)

## Integration contract

| C field | U7 |
|---|---|
| usb_connect / uart_connect | GP10 / GP11 low |
| run_low / boot_low | GP12 / GP13 high |
| u15_on / k2_closed | GP6 / GP7 high |
| switch_fault / monitor_alert | GP8 / GP9 low |
| rail_mv / current_ua | U13 via GP4/5 |
| j3_mv / io_mv | GP26 / GP27 × 2 |
| sense_pullup / probe_mv | GP27 pull-up / raw mV |

- Follow the [sequence and evidence rules](../docs/pcb/design/sequence.md). The direct harness defaults to `boot_wire=false`. Leave GP13 low. The optional fixture branches remain covered by simulation only. U7 GP27 is present on the schematic, via R39/R40 (10 kΩ each) and C27 (100 nF) from J7.3, Pico pin 36.
- Call `rp_init` with an explicit reset cause and a saved record if available. Save `rp_snapshot()` when state, fault or session changes. Reserve four watchdog scratch words compatible with boot ROM and SDK use. Write the seal last. It detects some torn writes only. A power loss can destroy scratch. Never infer a clean boot from a missing record. Require explicit `RP_CMD_RESET_FAULT` after a watchdog, brownout or uncertain restart.
- Drive safe latches before enabling pins. Arm the watchdog before a start, report its real state, and feed only after a completed step and output update. Step every 1 ms. Capture faults in interrupts. Bound U13 transactions and deliver each command once. Deassert GP14 on fault and limit tone length in the driver. Release Pi-facing outputs on lease loss and test backfeed with Pi 3V3 off.
- `probe_min_mv` and `probe_max_mv` default to zero. Calibrate with known connected and open leads. A missing window disables cold-start credit. While biased, return raw GP27 millivolts in `probe_mv`. Disable the pull-up at the end of each pulse, including cancellation and faults. Confirm GP27 pull-up behaviour on actual silicon.
- The Pi adapter must latch hub reset events, clear previous identity results and supply `matched_session` only after checking the current post-start port and identity. Keep sessions unique across host restarts. The state machine cannot observe USB topology by itself. Enforce pre-enumeration current separately and block tests if the adapter is not synchronised. A USB reset event or electrical fault invalidates evidence.
- The host suite uses synthetic timings and voltages. It tests the state transitions and snapshot format. SDK scratch persistence, reset cause capture, GPIO drive and power measurements still require hardware.

[Bench wiring](../docs/assembly/README.md)
