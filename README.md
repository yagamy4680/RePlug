# RePlug

**RePlug aims to let a developer or coding agent test firmware on a real microcontroller without someone at the bench to reconnect USB, cycle power or hold a boot button.** Plug in the target once. Keep the Raspberry Pi 4B online so it can recover the target even when the new firmware stops responding.

## An ideal run

A developer asks a coding agent to fix a Pico 2 startup failure and prove the fix on hardware. The agent builds the firmware and hands the image and test to the Pi. The Pi asks RePlug to enter BOOTSEL, writes the UF2 image, cold-starts the Pico and checks USB enumeration, UART output and current. If the Pico hangs, the Pi saves the failure trace and uses the independent controller to attempt recovery. The developer gets a result tied to the exact build, including what failed and whether recovery worked.

[Project goal and acceptance example](docs/pcb/design/purpose.md) · [專案目標與理想使用情境](docs/pcb/design/purpose.zh-TW.md)

## Draft B · 26 December 2026

**[Start the hardware review](docs/pcb/draft/revB/README.md)** · [架構與逐項對照](docs/pcb/design/architecture.zh-TW.md) · [Six schematic sheets](docs/pcb/draft/revB/schematic.pdf) · [Placement](docs/pcb/assembly/revB/placement.svg) · [A4 fit sheet](docs/pcb/draft/revB/fit-1to1.pdf)

One Pi USB cable now serves the RP2354A and the switched target through U24. The Pi header provides a second control path. J7 reads Pico 3V3 separately from switched VBUS. The board has a camera opening, front-entry connectors, Qwiic, a buzzer and 16 expansion holes.

This is an **unrouted review draft**. The [controller model](firmware/README.md) runs on the host. Physical fit, a complete cold start, recovery and assembly pricing still need verification. The [Rev A review](docs/review-revA.md) ([繁體中文](docs/review-revA.zh-TW.md)) records the decisions behind this draft. **J7 pin 3 has changed from ground to Pico 3V3.** Replace the old harness specification.

![Pico 2 bench with the black USB 2.0 pair on the Pi 4B feeding J3](docs/pcb/assembly/revB/pico2-wiring.jpg)

With the Pi's 40-pin header at the top, the right edge runs from **RJ45** to **blue USB 3.0** to **black USB 2.0**. The cyan cable starts at the black pair and ends at J3. [Inspect the stack and console](docs/pcb/assembly/README.md).

## Review path

| Topic | English | 繁體中文 |
|---|---|---|
| Purpose and ideal workflow | [What success looks like](docs/pcb/design/purpose.md) | [最終目的與使用情境](docs/pcb/design/purpose.zh-TW.md) |
| Draft B changes | [Architecture and decisions](docs/pcb/design/architecture.md) | [架構與待確認項目](docs/pcb/design/architecture.zh-TW.md) |
| Design history | [Iterations](docs/pcb/analysis/iterations.md) | [歷次評估](docs/pcb/analysis/iterations.zh-TW.md) |
| Sourcing | [JLCPCB candidates](docs/pcb/analysis/parts.md) | [候選料號](docs/pcb/analysis/parts.zh-TW.md) |
| Five-unit estimate | [Cost model](docs/pcb/analysis/cost.md) | [成本估算](docs/pcb/analysis/cost.zh-TW.md) |
| Schematic | [Signal and pin map](docs/pcb/design/signals.md) | [訊號與接腳](docs/pcb/design/signals.zh-TW.md) |
| Power | [Domains and protection](docs/pcb/design/power.md) | [供電與保護](docs/pcb/design/power.zh-TW.md) |
| Behaviour | [State machine](docs/pcb/design/sequence.md) | [狀態機](docs/pcb/design/sequence.zh-TW.md) |
| Mechanics | [Outline and clearances](docs/pcb/design/mechanical.md) | [板框與干涉](docs/pcb/design/mechanical.zh-TW.md) |

## Repository map

| Directory | Contents |
|---|---|
| [docs/assembly](docs/assembly/README.md) | Bench setup, cable schedule and acceptance plan |
| [docs/pcb/assembly](docs/pcb/assembly/README.md) | 3D views of the stack and cabling, dimensioned plan |
| [docs/pcb/analysis](docs/pcb/analysis/) | Paired English and Traditional Chinese evaluations |
| [docs/pcb/design](docs/pcb/design/) | Paired English and Traditional Chinese decisions |
| [docs/pcb/draft/revA](docs/pcb/draft/revA/) | First review, preserved for comparison |
| [docs/pcb/draft/revB](docs/pcb/draft/revB/) | Current KiCad 10 project, libraries, drawings, checks and parts list |
| [firmware](firmware/README.md) | Hardware-independent controller state machine and tests |

## Build assumptions

65 × 55 mm, four copper layers, 1.6 mm FR-4. JLCPCB must procure and fit all board parts including J10 on the back. The bench setup uses preassembled cables and one shared Pico 2 cradle. No owner soldering. The owner lifted the NT$9,000 limit on 26 December 2026. Use the [estimate](docs/pcb/analysis/cost.md) for planning only. Confirm a full quote and the cradle design before ordering.
