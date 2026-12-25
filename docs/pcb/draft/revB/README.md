# Draft B · Hardware review

**Review the architecture, main signals, placement and finished outline.** The board has four copper layers and no tracks, vias or pours. Fabrication, firmware integration and handoff follow a separate decision. The [Draft A project](../revA/) and the [owner's review](../../../review-revA.md) remain available for comparison.

[Changes 1–15](../../design/architecture.md) · [繁體中文對照與待確認項目](../../design/architecture.zh-TW.md) · [Six sheets](schematic.pdf) · [Placement](../../assembly/revB/placement.svg) · [Paper fit check](fit-1to1.pdf) · [3D views](../../assembly/README.md)

## Decisions for this review

| ID | Proposed direction | What could change the design |
|---|---|---|
| B1 · Power | Use the same Pi for J10 and J3. Give the hub a separate U25 regulator. Let U7 own U15 and K2. | U24 advertises self-power but J4 draws switched J3 VBUS. Host port-off can leave J4 live. If host switching or overcurrent reporting is required, revisit PRTPWR2, OCS2, VBUS and the descriptor before routing. |
| B2 · Physical access | Accept the side-entry setback and camera notch for a paper fit trial. Use a preassembled, labelled harness. | Test the CP2102 envelope, SH plug overhang, ribbon, round spacers and real connector engagement. Check J3 solderability and J4 pin 1. |
| B3 · Cold start | Require a high–low–high trace of Pico 3V3, discharge of DUT_5V and the correct post-boot identity. Stop on missing evidence and require an explicit restart after a fault. | Qualify the shared TP6 fixture and sense contact. Define watchdog fault retention, host loss and USB current policy before unattended operation. |

## Trace one Pico 2 run

Use the [ideal run](../../design/purpose.md) and [state sequence](../../design/sequence.md). Follow the top-level hierarchy in [RePlug.kicad_pro](RePlug.kicad_pro) with this whole directory and the standard KiCad 10 libraries. The [signal table](../../design/signals.md) lists pin numbers. The [power diagram](../../design/power.md) separates the header and USB rails.

| Page | What to trace |
|---|---|
| [1 · Host](RePlug.kicad_sch) | Check J10 against physical Pi pin numbers. Keep U9 on the ID bus. J5 pins 1 and 5 are open. Verify GPIO22/23 to J9 and GPIO24/25 to U7 SWD. |
| [2 · Controller](Controller.kicad_sch) | Check U7 core converter and flash variant. Follow GP26 versus GP27. Verify SWD recovery with J3 absent and J11 disconnected. |
| [3 · Switched power](Power.kicad_sch) | Trace J3 VBUS through U15, K2 and RS2 to J4/J8. Check U13 polarity, fault return and the default-off states. |
| [4 · Interfaces](Interfaces.kicad_sch) | Follow U20 USB polarity and U21 UART crossing. Confirm the two active-low sinks and J7 pin 3 to Pico pin 36. Retire the old J7 ground lead. |
| [5 · Hub](Hub.kicad_sch) | Check VBUS detection, reset, 24 MHz crystal, U25 and straps. P1 reaches U7 through 27 Ω. P2 goes to U20. P3/P4 each have two 10 kΩ pull-ups. |
| [6 · Sensing and expansion](Expansion.kicad_sch) | Check J9 and its pull-ups, the GP27 divider and filter, GP14 buzzer driver and both groups of J12 holes. Leave pad 16 unloaded. |

## Inspect the board

Open [RePlug.kicad_pcb](RePlug.kicad_pcb). Hide the ratsnest, show both Fab layers, pads, courtyards, silkscreen and Edge.Cuts, then restore connections to highlight individual nets. Start at J10 on the back. Check the 65 × 55 mm profile, R3 corners and four Ø2.70 mm holes on 58 × 49 mm centres. Inspect the 5 × 20 mm open notch with R1 corners and J12 near the right edge.

![Draft B placement and dimensions](../../assembly/revB/placement.svg)

Print the [A4 fit sheet](fit-1to1.pdf) at actual size. Verify the 50 mm scale and use only the 1:1 view for fitting. Check [plug envelopes and shell heights](../../design/mechanical.md) and the [cable plan](../../../assembly/README.md). The three front SH connectors are interchangeable mechanically and have different pinouts. The cradle is a concept. The renders show approximate external assemblies.

## Recorded checks

| Check | Result and limits |
|---|---|
| [KiCad 10.0.8 ERC](checks/erc.txt) | Zero errors and warnings. Several pins are passive in the review symbols. Verify direction, straps and voltage levels by inspection. |
| [PCB DRC and schematic parity](checks/drc.txt) | Zero DRC violations and zero footprint errors. **364 unconnected items** remain by design. J3 ground to guide hole now measures 0.2723 mm against 0.25 mm. |
| [Net and geometry checks](checks/contract.txt) | 511 numbered pads match 503 distinct pins. All 102 named nets and 41 explicit NC pins match the expected map. The script also checks board geometry, holes and selected connector land patterns. |
| [Candidate parts](parts-review.csv) | 138 footprints, 126 fitted positions, 41 candidate codes. Four mounting holes, seven test points and J12 require no placement. See [sourcing](../../analysis/parts.md) and [cost](../../analysis/cost.md). |
| [C11 state machine](../../../../firmware/README.md) | 20 host tests passed. No USB stack, board driver or hardware measurements are implied. |

Reproduce the electrical and mechanical checks from this directory with KiCad 10 and Python 3. Leave Python assertions enabled.

~~~sh
review_dir=$(mktemp -d)
kicad-cli sch erc -o "$review_dir/erc.txt" RePlug.kicad_sch
kicad-cli sch export netlist --format kicadxml -o "$review_dir/nets.xml" RePlug.kicad_sch
python3 check_review.py "$review_dir/nets.xml"
kicad-cli pcb drc --schematic-parity -o "$review_dir/drc.txt" RePlug.kicad_pcb
kicad-cli sch export pdf -o "$review_dir/schematic.pdf" RePlug.kicad_sch
~~~

The local libraries include land patterns adapted from the KiCad MSOP, USB and header libraries. See the [KiCad library licence and design exception](https://www.kicad.org/libraries/license/). Verify the selected drawings, process, tolerances and sample fit before treating any modified footprint as production-ready.
