[繁體中文](sequence.zh-TW.md)

# Controller state machine

Proposed firmware contract for one Pico 2. Hardware defaults apply before firmware runs. An explicit host lease authorises each active session. The diagram shows the main transitions. The fault rule below applies in **every** state.

~~~mermaid
stateDiagram-v2
  [*] --> SafeOff
  SafeOff --> Make: host request and preflight OK
  Make --> Ramp: contacts stable
  Ramp --> Active: normal boot and rail valid
  Ramp --> Sample: BOOTSEL and rail valid
  Sample --> UF2: release RUN then TP6
  UF2 --> Active: flash verified and reboot
  Active --> Isolate: off or lease lost
  UF2 --> Isolate: cancel or timeout
  Isolate --> Drain: data open and U15 off
  Drain --> SafeOff: K2 open and rail low
  Ramp --> Fault: supply error
  Active --> Fault: fault or monitor lost
  Drain --> Fault: discharge timeout
  Fault --> SafeOff: cause cleared and explicit reset
~~~

| State | K2 / U15 | USB / UART | RUN / TP6 actions |
|---|---|---|---|
| SafeOff | open / off | isolated / isolated | Release both. Check monitor, J3 presence, low output voltage and fault status. |
| Make | close / off | isolated / isolated | For UF2 only, sink RUN and TP6 before power. Wait through relay bounce. |
| Ramp | closed / on | isolated / isolated | Confirm rising DUT_5V and current in range. Keep both low for UF2. |
| Sample | closed / on | connect / isolate | Release RUN while holding TP6. Release TP6 after sampling. Validate timing on the scope. |
| UF2 | closed / on | connected / isolated | Both released. Match the target USB path, write, check reboot and enumeration. |
| Active | closed / on | connected / on request | Both released. Enable UART only once the target I/O rail is live. |
| Isolate, Drain | closed then open / off | isolated / isolated | Disconnect data, release outputs, disable U15, confirm current decay, then open K2. Check discharge. |
| Fault | request open / off | isolated / isolated | Release both. Keep fault reason and require explicit acknowledgement after clearance. |

U20 and U21 pin 10 high means isolated. GP12 and GP13 high request low on the target through U22 and U23. They share ground. A fault, bad measurement or missed deadline must not wait indefinitely for an I²C transaction. Deassert U15, isolate data and bound the relay release delay even with no monitor. A controller hang requires watchdog recovery. A Pi crash with U7 still running requires a host lease timeout. A watchdog reset can drop the relay before current is measured. Test that path separately.

Suggested first tests use a current-limited bench source, a dummy load and an oscilloscope before the Pico. Start with 20 ms contact settling, 20 ms RUN hold after valid power and 10 ms TP6 hold after RUN release, all subject to verification. Try a 1 s discharge deadline with DUT_5V below 0.3 V, followed by a separately observed Pico 3V3 reading. Do not label a hard power cycle successful from U13 alone. Repeat with J6, a connected debug probe and a stuck-high UART. On BOOTSEL failure, open data and power down. Do not blindly repeat writes.

[Pico 2 data sheet, test points](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf) · [Switch truth table](https://www.onsemi.com/download/data-sheet/pdf/fsusb42-d.pdf)

## Draft B · What counts as a cold start

1. Select the Pico by the path under U24 **port 2** and confirm identity. Port 1 is U7. Never select the first serial node or first mounted UF2 volume. Use J10 for independent control during hub resets.
2. The [C11 model](../../../firmware/README.md) uses scaled GP27 readings, live ≥3.0 V and off <0.30 V, each stable for 20 ms. Capture live when cutting power. Require both U13 discharge and `RP_CYCLE_OFF_SEEN` before restarting a verified test. `RP_SAFE_OFF` alone can occur while Pico 3V3 remains high.
3. After power returns, require `RP_CYCLE_PROVEN` and correct firmware identity. Report missing, stale, inconsistent or interrupted samples as unverified. Capture timestamps and raw measurements. A contact that opens only during the off window could still fake a collapse. Check fixture continuity and scope the rail.
4. Repeat with J6 driving, a probe attached, external backfeed, a missing SENSE wire, a hub reset and a watchdog halt. Preserve fault evidence, deassert control safely and require a new command. UART must follow a fresh live reading.

The 2 s lease, 60 s UF2 deadline, 50 ms monitor timeout and current limits are model settings. The host must renew the lease, monitor enumeration and enforce the permitted current in each phase. The model has no USB stack or board support. An automatic run has not been demonstrated.
