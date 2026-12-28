[繁體中文](sequence.zh-TW.md)

# Supervision and cold-start evidence

~~~mermaid
stateDiagram-v2
    [*] --> SafeOff : power on
    [*] --> Fault : watchdog or brownout
    SafeOff --> Make : accepted start
    Make --> Ramp : 20 ms
    Ramp --> Active : valid rail
    Ramp --> Sample : fixture only
    Sample --> UF2 : release RUN then TP6
    UF2 --> Active : verified reboot
    Active --> Isolate : stop or lease loss
    Isolate --> Drain : U15 off
    Drain --> SafeOff : K2 open and 5 V low
    Fault --> SafeOff : explicit safe acknowledgement
~~~

From every state, an electrical fault, a stale monitor or a hub reset overrides the normal path. Off and lease loss apply throughout a session. Disconnect USB and UART, release the sinks, disable U15, then release K2 on current decay or by the 50 ms bound. Fault latches until an explicit safe acknowledgement. A fault reset never starts a session. The controller enforces a 300 mA ceiling. The host must enforce the lower USB operating budget.

## Direct sequence

1. At boot classify the reset, restore diagnostics only and keep outputs safe. Watchdog, brownout or unknown cause enters Fault. Clear both expander outputs on Pi startup. Require fresh U13, J3 ≥4 V, both DUT rails below 0.3 V and watchdog armed. Reject forced BOOTSEL with `RP_REPLY_NO_BOOT_WIRE`.
2. Close K2 with U15 off. Check for early voltage. Enable U15 and require a fresh valid reading within 100 ms. Connect USB, then allow UART by request only after stable target 3V3. Renew the two-second lease throughout flashing and debugging.
3. Before disconnect require GP27 ≥3.0 V for 20 ms to begin a candidate cycle. The 5 V discharge deadline is 1 s from relay opening. SafeOff alone says nothing about a successful cold start.
4. Reject a fall to low in under 6 ms as suspicious. Once both rails are low and the relay is open, pulse the GP27 pull-up for 20 ms. Compare the **raw ADC** to this board’s calibrated window. Disable the pull-up and wait 10 ms. Record ≥500 ms with both restored rail values below 300 mV, then repeat the pulse and settling check. Never count biased samples toward dwell.
5. Only credit the next stable high in Active with a fresh session match for the requested identity on hub port 2. Missing calibration, a broken lead, a sample gap of 3 ms or longer, a monitor fault or a hub reset invalidates evidence. Treat an ordinary boot without proof as unverified. Two spot checks cannot exclude a transient interruption between checks or prove loss of RAM contents.

The 6 ms floor, pulse limits, rail thresholds and timing need per-board validation. Characterise the decline from 3.3 V with the 20 kΩ load, probe connected and removed. If it exceeds about 3 s, revisit discharge hardware before freezing the layout. [C11 model](../../../firmware/README.md)
