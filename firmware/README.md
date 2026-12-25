# RePlug controller firmware: state machine

First version of the logic described in [sequence.md](../docs/pcb/design/sequence.md), in C11 with no hardware access. It has been tested only against a small software model of the board. It has never run on an RP2354A, and there is no Pico SDK project yet.

| File | Contents |
|---|---|
| [include/replug_sm.h](include/replug_sm.h) | Inputs, outputs, commands, faults and settings |
| [src/replug_sm.c](src/replug_sm.c) | The state machine |
| [test/test_replug_sm.c](test/test_replug_sm.c) | Board model and tests |

~~~sh
cmake -S . -B /tmp/replug-build && cmake --build /tmp/replug-build
ctest --test-dir /tmp/replug-build --output-on-failure
~~~

## What the board code must do

Call `rp_step()` about every millisecond with the latest inputs, then apply the outputs. The function never waits for anything.

| Output, true means | Pin |
|---|---|
| `usb_connect` | GP10 USB_OE_N **low** |
| `uart_connect` | GP11 UART_OE_N **low** |
| `run_low` / `boot_low` | GP12 / GP13 high |
| `u15_on` | GP6 PWR_EN high |
| `k2_closed` | GP7 K2_EN high |

| Input | Pin |
|---|---|
| `switch_fault` / `monitor_alert` | GP8 FAULT_N / GP9 ALERT_N low |
| `rail_mv`, `current_ua` | U13 over GP4 / GP5 |
| `j3_mv` | GP26, times 2 for the divider |
| `io_mv` | GP27, times 2 for the divider. Decided on 2026-12-25 (A1). **Rev A's schematic does not have it yet**, and the 100 kΩ / 100 kΩ / 100 nF values are proposed |

## Proof of a power cycle

A broken sense wire reads 0 V, the same as a Pico that is off, so a low reading alone proves nothing. `cycle` becomes `RP_CYCLE_PROVEN` only when 3V3 was live as power was cut, then read low while off, then was live again in the next session. Each cycle needs its own evidence. If something else holds 3V3 up, `cycle` stays at `RP_CYCLE_WAS_ON`, and it goes to `RP_CYCLE_NONE` if the host restarts anyway. The host should wait for `RP_CYCLE_OFF_SEEN` before restarting when it needs the proof.

- Set the output latches to off before setting pin directions. When switching off, write the pins in the order of this table.
- Read U13 in the background with a bounded I²C transaction. Set `monitor_new` only when a read succeeds. If the bus hangs, just stop setting it.
- Latch FAULT_N and ALERT_N in an interrupt so that a pulse between steps is not missed. Configure the U13 alert for a real limit, not for conversion ready.
- Feed the watchdog only after a completed step and pin update. The logic cannot detect its own hang.
- Pass each host command once. The I²C register or UART protocol to the Pi is not designed.

## Guesses

These are choices made where the notes are silent or unclear. Values are in `rp_default_config()` unless stated. The 20 ms contact, 20 ms RUN, 10 ms TP6, 1 s discharge and 0.3 V figures come from the notes, which also ask for them to be verified.

| ID | Unclear in the notes | What the code does |
|---|---|---|
| G1 | How long Ramp may take | Fault after 100 ms without a valid rail |
| G2 | The bound on relay release, and how long the contacts take to open | K2 opens when current has decayed, or at most 50 ms after U15 goes off. Contacts count as open 10 ms later |
| G3 | How often U13 is read and when it counts as lost | Lost after 50 ms without a sample. After each switching event, samples are ignored for 5 ms because they may be older |
| G4 | Lease length, and how it is granted | A start command grants 2 s. The host must renew it. Renewal never restarts an ended session |
| G5 | The UF2 time limit | 60 s from entering UF2. The lease must also be renewed during this time |
| G6 | What 3V3 reading counts as live or off | Live at 3.0 V or more, off below 0.3 V, each held for 20 ms |
| G7 | Valid voltage and current ranges | DUT_5V 4.4 to 5.5 V, current 2 to 350 mA, decayed below 2 mA, J3 present above 4.0 V. The 2 mA floor relies on the 5 mA that R28 draws, and 350 mA sits under the 0.38 A nominal trip of U15. One reading out of range is enough to fault |
| G8 | Whether the "every state" fault rule includes SafeOff | Yes for FAULT_N, ALERT_N and a lost monitor. A missing J3 or a charged rail in SafeOff only refuses the start |
| G9 | How "contacts stable" is known | By time only. Nothing on the board senses the contacts |
| G10 | Off or lease loss during Make, Ramp or Sample, which the diagram omits | Same path as Active: Isolate, then Drain |
| G11 | Where the 20 ms RUN hold belongs | In Sample, counted from a valid rail. USB connects on entering Sample, before RUN is released |
| G12 | What happens if current does not decay in Drain | Treated as a missed deadline: Fault, and K2 opens |
| G13 | When the 1 s discharge deadline starts | When K2 is told to open |
| G14 | Whether a refused start or an early fault reset is remembered | No. The host must send it again |
| G15 | Whether DUT_5V present before U15 is on is an error | Yes, Fault in Make |
| G16 | What to do if 3V3 disappears in Active while DUT_5V is fine | UART disconnects at once and returns when 3V3 does. No fault, because it may only be the wire |
| G17 | Whether SafeOff must wait for 3V3 to be low | No. The notes ask for a separate 3V3 reading after DUT_5V is low, so it affects `cycle` only |

## Gaps to settle

1. **How long Pico 3V3 takes to fall below 0.3 V is unknown.** The Pico draws little once its rail is too low to run, so the last part of the fall may take longer than the 1 s allowed for DUT_5V. Measure it, then set the off threshold and the host's waiting time.
2. **Restart after a watchdog reset.** The diagram starts every boot in SafeOff, so a hang leaves no fault to acknowledge. Decide whether a watchdog reset should start in Fault instead.
3. **USB current budget.** power.md asks for 100 mA before USB configuration and up to 500 mA after it. The controller cannot see USB configuration, so the code applies one limit throughout.
4. **UF2 success is taken on trust.** Only the Pi can check the USB path, the write, the reboot and the enumeration. The controller moves to Active when the host says so.
5. **A welded K2 or a U15 that fails on is hard to see.** With K2 open there is no current to measure, and nothing reads the node between U15 and K2.
6. **Large target capacitance.** With only the 1 kΩ bleed, reaching 0.3 V in 1 s allows about 350 µF. A larger load on J4 or J8 will end in Fault.
7. **Failed BOOTSEL attempts.** The code never retries by itself, but nothing stops the host from repeating a start. Decide whether the controller should count failures.
