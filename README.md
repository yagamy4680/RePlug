# RePlug

**Recover a microcontroller on a remote bench even when the firmware under test hangs.** A Raspberry Pi 4B builds or receives an image, flashes the target, controls its power cycle, and collects rail, USB and UART evidence. The RP2354A on RePlug owns the target supply. A separate USB debug probe can rewrite the target when its application stops responding.

[Draft C review](docs/pcb/draft/revC/README.md) · [交接前檢查](docs/pcb/design/handoff.zh-TW.md) · [Schematic](docs/pcb/draft/revC/schematic.pdf) · [PCB](docs/pcb/draft/revC/RePlug.kicad_pcb) · [Mechanical fit](docs/pcb/draft/revC/fit-1to1.pdf)

**Draft C is unrouted.** It covers seven sheets, component placement and the 65 × 55 mm outline. No board has been built. The controller logic runs in a host test harness. The diagrams describe the proposed bench.

## B · Direct wiring for this version

[![Direct harness with Pi, RePlug, debug probe, keyed pins, power and data](docs/pcb/assembly/revC/wiring-b.svg)](docs/pcb/assembly/revC/wiring-b.svg)

Use a Pico 2 with fitted headers and a fitted DEBUG connector. Use two preassembled 4-pin JST SH to female jumper leads. **Insulate J7.4 individually.** It cannot reach underside TP6. A Pico running the Pico Probe CMSIS-DAP firmware on another Pi USB port provides SWD programming and recovery. Reserve ST-LINK-V3 for an STM32 DUT with its own wiring plan.

1. Label both ends by number. A red wire often denotes pin 2. On J6 it carries DUT_RX, on J7 it carries RUN. Only J9.2 supplies sensor power.
2. Connect only SWCLK, GND and SWDIO from the probe. Leave its supply and UART open. J4 is the only DUT power source. J6 already uses GP0 and GP1.
3. A connected probe can feed the target through SWD. Require SENSE below 0.3 V at the rail before restart. Release the lines or unplug the probe if the rail stays up.
4. A loose sense jumper also reads low. Require the calibrated wire checks and the full low interval before counting a cold start.

Forced BOOTSEL is unavailable. For UF2 the running application must enter the bootloader, or a person must hold BOOTSEL while power returns. For automated recovery use SWD.

## A · Future cradle alternative

[![Conceptual socketed Pico 2, pass-through SH leads and underside TP6 spring contact](docs/pcb/assembly/revC/wiring-a.svg)](docs/pcb/assembly/revC/wiring-a.svg)

The proposed cradle would carry each J6 and J7 pin straight through a matching four-pin socket. A spring contact on TP6 would let the retained BOOT sink request BOOTSEL. No cradle was designed, ordered or budgeted for C. Automated BOOTSEL remains unverified.

## Review and build

| Question | Evidence |
|---|---|
| What would a successful unattended run prove? | [Goal](docs/pcb/design/purpose.md) · [設計目標](docs/pcb/design/purpose.zh-TW.md) |
| Where did the review decisions go? | [Decision record](docs/pcb/design/architecture.md) · [審查對照](docs/pcb/design/architecture.zh-TW.md) |
| Which pins are in use? | [Pi 4B](docs/pcb/draft/revC/rpi4-40p-pinout.csv) · [RP2354A](docs/pcb/draft/revC/rp2354a-pinout.csv) · [MCP23008](docs/pcb/draft/revC/mcp23008-pinout.csv) |
| Can I dry-fit the stack? | [Placement and 3D](docs/pcb/assembly/README.md) · [Bench guide](docs/assembly/README.md) · [接線與操作](docs/assembly/README.zh-TW.md) |
| How do I verify the model? | [Firmware](firmware/README.md) · [測試條件](firmware/README.zh-TW.md) |
| What needs a quote? | [Five JLCPCB assemblies](docs/pcb/analysis/cost.md) · [上件與成本](docs/pcb/analysis/cost.zh-TW.md) |
| What comes next? | [Detailed design handoff](docs/pcb/design/handoff.md) · [交接清單](docs/pcb/design/handoff.zh-TW.md) |

This is a dedicated Pi 4B fixture. The shared ID bus and hub power policy preclude HAT and general-purpose USB hub compliance claims. [Draft A](docs/pcb/draft/revA/) and [Draft B](docs/pcb/draft/revB/) remain available for comparison.
