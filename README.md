# RePlug

**Remotely recover a microcontroller, then check that it actually restarted from a cold state.** Draft D puts the proposed target SWD probe, UART bridge and power supervision on one RP2354A. The Pi 4B retains an independent recovery path. A detached USB host would use a separate management interface.

[Draft D review](docs/pcb/draft/revD/README.md) · [繁體中文審查與接線](docs/pcb/draft/revD/README.zh-TW.md) · [Schematic](docs/pcb/draft/revD/schematic.pdf) · [PCB](docs/pcb/draft/revD/RePlug.kicad_pcb) · [1:1 fit](docs/pcb/draft/revD/fit-1to1.pdf)

**Placement review only.** The 65 × 55 mm board has ten schematic sheets and 499 unconnected items. No hardware has been built. The control policy runs in a host test. Firmware, browser support, routed USB performance, thermal limits and physical fit remain unverified.

[![RePlug Draft D nominal 3D model](docs/pcb/assembly/revD/kicad-perspective.jpg)](docs/pcb/assembly/revD/kicad-perspective.jpg)

| Review | Start with |
|---|---|
| How do I wire a fitted Pico 2? | [Pico 2 harness](docs/pcb/assembly/revD/wiring-d.svg) · [Contacts](docs/pcb/draft/revD/harness.csv) |
| Which source powers the DUT? | [Source selection, current limits and cold evidence](docs/pcb/draft/revD/engineering.md) |
| What moves to USB? | [CMSIS-DAP, CDC, HID, I²C and C11 grant model](firmware/revD/README.md) |
| What needs a quote or mechanical sample? | [Placement](docs/pcb/assembly/revD/placement.svg) · [Parts](docs/pcb/draft/revD/parts-review.csv) · [Cost basis](docs/pcb/draft/revD/engineering.md#5--cost-for-five-fully-assembled-boards) |

J3 goes to one host. The controller requires either a powered Pi or J14. Use J16 to select the DUT feed with power removed. J13 pin 3 is a voltage sense input only. Keep 3.3 V I/O and one target harness. Never feed power into J4 or J8.

<details>
<summary>Draft C archive · external probe and earlier bench instructions</summary>

The following material documents C. Use the guides above for D.


[Draft C review](docs/pcb/draft/revC/README.md) · [交接前檢查](docs/pcb/design/handoff.zh-TW.md) · [Schematic](docs/pcb/draft/revC/schematic.pdf) · [PCB](docs/pcb/draft/revC/RePlug.kicad_pcb) · [Mechanical fit](docs/pcb/draft/revC/fit-1to1.pdf)

**Draft C is unrouted.** It covers seven sheets, component placement and the 65 × 55 mm outline. No board has been built. The controller logic runs in a host test harness. The diagrams describe the proposed bench.

## B · Draft C direct wiring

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

</details>
