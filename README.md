# RePlug

**RePlug aims to let a developer or coding agent test firmware on a real microcontroller without someone at the bench to reconnect USB, cycle power or hold a boot button.** Plug in the target once. Keep the Raspberry Pi 4B online so it can recover the target even when the new firmware stops responding.

## An ideal run

A developer asks a coding agent to fix a Pico 2 startup failure and prove the fix on hardware. The agent builds the firmware and hands the image and test to the Pi. The Pi asks RePlug to enter BOOTSEL, writes the UF2 image, cold-starts the Pico and checks USB enumeration, UART output and current. If the Pico hangs, the Pi saves the failure trace and uses the independent controller to attempt recovery. The developer gets a result tied to the exact build, including what failed and whether recovery worked.

[Project goal and acceptance example](docs/pcb/design/purpose.md) · [專案目標與理想使用情境](docs/pcb/design/purpose.zh-TW.md)

## Where Rev A stands

**Hardware review only.** Rev A proposes one RP2354A-controlled channel and a Pico 2 fixture. The PCB is unrouted. Four J3 clearance errors, connector proxies and fixture checks block fabrication. No automated run, confirmed cold start or hands-off recovery has been demonstrated. A1–A4 were decided on 25–26 December 2026, but the resulting changes are not in the schematic or PCB yet. See the review notes in [English](docs/review-revA.md) or [繁體中文](docs/review-revA.zh-TW.md).

[Review questions and checks](docs/pcb/draft/revA/README.md) · [Schematic PDF](docs/pcb/draft/revA/schematic.pdf) · [Placement and dimensions](docs/pcb/assembly/placement.svg) · [KiCad project](docs/pcb/draft/revA/RePlug.kicad_pro)

![Pico 2 bench with RePlug J3 connected to the black USB 2.0 pair on the Pi 4B](docs/pcb/assembly/pico2-wiring.jpg)

With the Pi's 40-pin header at the top, the right edge runs from **RJ45** to **blue USB 3.0** to **black USB 2.0**. The cyan cable in this example starts at the black pair and ends at RePlug J3. [See the right-side view](docs/pcb/assembly/README.md#pi-4b-port-order).

## Review path

| Topic | English | 繁體中文 |
|---|---|---|
| Purpose and ideal workflow | [What success looks like](docs/pcb/design/purpose.md) | [最終目的與使用情境](docs/pcb/design/purpose.zh-TW.md) |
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
| [docs/pcb/draft/revA](docs/pcb/draft/revA/) | KiCad 10 sources, project libraries, PDF, reports and review script |
| [docs/pcb/draft/revB](docs/pcb/draft/revB/) | Reserved for a later revision |

## Build assumptions

65 × 55 mm, four layers, 1.6 mm FR-4. JLCPCB must source and assemble every board component, including rear J10 and through-hole connectors. The original NT$9,000 ceiling for five boards was raised on 26 December 2026, with no new figure set. Rev A as drawn was estimated at NT$8,226, or NT$8,784 with factory fixtures. With the [reviewed changes](docs/review-revA.md#cost-and-sourcing) the estimate is about NT$10,600, subject to a complete quotation. The external cables and target contact cradle are outside that estimate. Review the proposed no-solder setup before committing to hardware.
