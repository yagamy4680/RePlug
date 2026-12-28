# RePlug · Draft C review

**KiCad 10.0.8 · RP2354A · 65 × 55 mm · 4 layers · 1.6 mm · unrouted**

Start with the [seven-page schematic](schematic.pdf), [dimensioned placement](../../assembly/revC/placement.svg) and [1:1 A4 fit sheet](fit-1to1.pdf). The [review matrix](../../design/handoff.md) and [審查與交接清單](../../design/handoff.zh-TW.md) map the five PR #2 comments to changes, remaining tests and the next design stage. No manufacturing files or route approval are implied.

| Inspect | Review question |
|---|---|
| [Goal](../../design/purpose.md) · [Decisions](../../design/architecture.md) | Can the Pi regain control when either USB or U7 stops responding? What happens if a J9 sensor holds the ID bus? |
| [Schematic](RePlug.kicad_sch) · [Power](../../design/power.md) | Trace U7 to U15 and K2, then RS2 and J4. Check L1.1 on CORE_1V1, C19 and the two reset sinks. |
| [PCB](RePlug.kicad_pcb) · [Placements](placement-review.csv) | Inspect LX through C6/C7, D2 relative to Y3, R50 clearance, J12 and the five new rail/reset pads. |
| [Stack](../../assembly/README.md) · [Dimensions](../../design/mechanical.md) | Dry-fit J10 and all plugs. Verify RJ45, PoE, the CSI stiffener, standoffs and J5 adapter. |
| [Wiring B](../../assembly/revC/wiring-b.svg) · [Operation](../../../assembly/README.md) | Pico Probe provides SWD. Insulate J7.4. Does the no-BOOT configuration meet this run's needs? |
| [Control logic](../../design/sequence.md) · [Tests](../../../../firmware/README.md) | Review reset acknowledgement, the 300 mA ceiling and what qualifies as a cold start. |
| [Candidate list](parts-review.csv) · [Sourcing](../../analysis/parts.md) · [Cost](../../analysis/cost.md) | Can JLCPCB fit all 132 parts, especially rear J10 and J3 with 1.20 mm stakes? |

[![Component and connector placement, board in top view](../../assembly/revC/placement.svg)](../../assembly/revC/placement.svg)

## Read the schematic

Open [RePlug.kicad_pro](RePlug.kicad_pro) with this entire folder. The root sheet links the Pi header, console and six child sheets. Follow named nets across sheets. Page numbers refer to the PDF.

| Page | Source | Key paths |
|---|---|---|
| 1 | [Root](RePlug.kicad_sch) | J10, J5, U4, U9, Pi rails, UART, I²C and header SWD |
| 2 | [Controller](Controller.kicad_sch) | U7, Y2, L1, C6/C7 and TP9/10 |
| 3 | [Switched power](Power.kicad_sch) | USB_5V, GP26, U15, K2, RS2, U13, J8 and DUT_5V |
| 4 | [DUT interfaces](Interfaces.kicad_sch) | J3, D2 channel order, J4, U20/U21, UART, RUN and retained BOOT sink |
| 5 | [USB hub](Hub.kicad_sch) | U24/U25, R45/R46, Y3 and reset |
| 6 | [Sensing and expansion](Expansion.kicad_sch) | GP27, J9, sensor supply, single-column J12 and buzzer |
| 7 | [Host recovery](Recovery.kicad_sch) | I²C6 at 0x20, U26, Q4, Q5, R63 and TP11–15 |

[Pi 40-pin](rpi4-40p-pinout.csv) · [RP2354A 60 + EP](rp2354a-pinout.csv) · [MCP23008 20 + EP](mcp23008-pinout.csv) · [Service pads](../../design/signals.md)

Physical pin numbers are distinct from BCM and RP GPIO numbers. The CSV tables include explicit NC pins. J10.15 and .16 are free. U9 and U26 share GPIO0/1 with J9, leaving the Pi's I²C1 independent. J12 carries signals only. Use TP5 for ground.

## 3D models

Open the board and press **Alt+3**. Flip to see J10. Install the KiCad 10 standard footprint and 3D libraries. Keep the [local footprints](RePlug.pretty/), [symbols](RePlug.kicad_sym), both library tables and [eight local STEP files](RePlug.3dshapes/) together. The project uses `${KIPRJMOD}` for J3, J4, J5, J10, BZ1, U20/U21, U26 and F1. Other fitted components resolve via `${KICAD10_3DMODEL_DIR}`. The board exported to STEP during review. Nominal models omit contact mechanics and tolerances. Check seating with real parts.

| [Top](../../assembly/revC/kicad-top.jpg) | [Back](../../assembly/revC/kicad-bottom.jpg) |
|---|---|
| ![KiCad top view](../../assembly/revC/kicad-top.jpg) | ![Rear J10](../../assembly/revC/kicad-bottom.jpg) |

For inspection, hide the ratsnest and show pads, Fab, courtyards and Edge.Cuts. Restore ratsnest visibility to highlight one net at a time. The placement CSV records **footprint origins** in mm from the upper left, +Y down, and KiCad board angles. Subtract (100,80) mm from editor positions. L1 is at 0° with dot to the left. The CSV includes bare positions and is unsuitable for a factory CPL.

## Reproduce the checks

Run from this directory with KiCad 10 and Python 3. Keep assertions enabled. The XML and reports are disposable outputs.

~~~sh
kicad-cli sch erc --severity-all -o /tmp/replug-c-erc.txt RePlug.kicad_sch
kicad-cli sch export netlist --format kicadxml -o /tmp/replug-c.xml RePlug.kicad_sch
python3 -B check_review.py /tmp/replug-c.xml
kicad-cli pcb drc --schematic-parity --severity-all -o /tmp/replug-c-drc.txt RePlug.kicad_pcb
~~~

| Recorded evidence | Result |
|---|---|
| [ERC](checks/erc.txt) | No reported errors or warnings across seven sheets |
| [DRC and parity](checks/drc.txt) | 0 rule violations, 0 parity issues, **383 unconnected items**. No tracks, vias or pours. One L2 copper keepout. See ignored checks in the reports. |
| [Review script](check_review.py) · [Output](checks/contract.txt) | 151 footprints including 132 fitted. 545 numbered pads, 538 unique pin keys, 105 named nets and 53 NC. All 122 pin rows, 42 part codes and the placement origins checked. |
| [C11 tests](checks/firmware.txt) | 23 host tests passed. No RP2354A firmware or Pi application was run on hardware. |

From the repository root the host test can also be run directly.

~~~sh
cc -std=c11 -Wall -Wextra -Werror -Wconversion -Wshadow -fsanitize=undefined -fno-sanitize-recover=all \
  -I firmware/include firmware/src/replug_sm.c firmware/test/test_replug_sm.c -o /tmp/replug-c-test
/tmp/replug-c-test
~~~

Placement checks do not establish routability, signal integrity, current capacity or production fit. Use the [handoff](../../design/handoff.md) for unverified items and the implementation sequence. [Draft B](../revB/README.md) remains unchanged.
