# RePlug

A Raspberry Pi 4B add-on for cycling power, switching USB and UART, and entering BOOTSEL on a Pico 2 under test. An on-board RP2354A supervises a single channel. The Pi has its own power supply.

**Rev A is awaiting hardware review.** The board is unrouted. Four J3 clearance errors, connector proxies and fixture checks block fabrication. No production package has been released.

[Review questions and checks](docs/pcb/draft/revA/README.md) · [Schematic PDF](docs/pcb/draft/revA/schematic.pdf) · [Placement and dimensions](docs/pcb/assembly/placement.svg) · [KiCad project](docs/pcb/draft/revA/RePlug.kicad_pro)

![RePlug on a Pi 4B with a Pico 2 and example wiring](docs/pcb/assembly/pico2-wiring.jpg)

## Review path

| Topic | English | 繁體中文 |
|---|---|---|
| Design history | [Iterations](docs/pcb/analysis/iterations.md) | [歷次評估](docs/pcb/analysis/iterations.zh-TW.md) |
| Sourcing | [JLCPCB candidates](docs/pcb/analysis/parts.md) | [候選料號](docs/pcb/analysis/parts.zh-TW.md) |
| Five-unit estimate | [Cost model](docs/pcb/analysis/cost.md) | [成本上限](docs/pcb/analysis/cost.zh-TW.md) |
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

65 × 55 mm, four layers, 1.6 mm FR-4. JLCPCB must source and assemble every board component, including rear J10 and through-hole connectors. Five boards have a hard ceiling of NT$9,000. The estimate is NT$8,226 or NT$8,784 with factory fixtures, subject to a complete quotation. The external cables and target contact cradle are outside that estimate. Review the proposed no-solder setup before committing to hardware.
