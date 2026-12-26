# Draft B · Hardware review

**Review the architecture, main signals, placement and finished outline.** The board has four copper layers and no tracks, vias or pours. Fabrication, firmware integration and handoff follow a separate decision. The [Draft A project](../revA/) and the [owner's review](../../../review-revA.md) remain available for comparison.

[Changes 1–15](../../design/architecture.md) · [繁體中文對照與待確認項目](../../design/architecture.zh-TW.md) · [Six sheets](schematic.pdf) · [Placement](../../assembly/revB/placement.svg) · [Paper fit check](fit-1to1.pdf) · [3D views](../../assembly/README.md)

## Pin assignments

Both CSVs follow physical pin order. Filter **Status** to find unused pins or compare **Net** across the two files. **Pi direction** and **U7 direction** describe the intended signal flow at each device. For example, `PI_RX3` runs from U7 pad 2 (GP0 TX) to J10 pin 29 (Pi GPIO5 RX).

| CSV | GPIO use in Draft B | Other pins |
|---|---|---|
| [rpi4-40p-pinout.csv](rpi4-40p-pinout.csv) · Pi 4B J10 | 12 assigned, 2 reserved for the ID EEPROM, 14 NC | 4 supply pins and 8 grounds |
| [rp2354a-pinout.csv](rp2354a-pinout.csv) · U7 | 17 assigned, 13 on J12 for expansion | All supply, ground and dedicated pins, including the exposed ground pad (KiCad pad 61) |

`NC` means the schematic explicitly leaves the pin open. Check the Pi pin mux before reusing a GPIO. U7 pads 55–59 are marked `Flash (NC)` because the RP2354A uses in-package flash. Keep these pads open. `Expansion` means the GPIO reaches an unpopulated J12 pad and has no assigned role.

See the [signal paths](../../design/signals.md), [Pi header numbering](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#gpio-pinout) and [RP2354A pinout](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008373-DS-4-rp2350-datasheet.pdf#page=16). The CSVs reflect the schematic and PCB pad nets before routing. Firmware and Linux pin settings still need verification.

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

## Open the board in 3D

Keep the entire [revB directory](./) together. Open [RePlug.kicad_pro](RePlug.kicad_pro), open the PCB and press **Alt+3** in the PCB Editor. Flip the board to inspect J10. Both the board and the local footprint library reference the [six local STEP files](RePlug.3dshapes/) through `${KIPRJMOD}/RePlug.3dshapes/`. Updating from the footprint library retains the model links. If the editor was already open when you updated, close it and reopen the project.

| [KiCad · component side](../../assembly/revB/kicad-top.jpg) | [KiCad · socket side](../../assembly/revB/kicad-bottom.jpg) |
|---|---|
| ![USB inputs, buzzer and console](../../assembly/revB/kicad-top.jpg) | ![Rear J10 and through-hole tails](../../assembly/revB/kicad-bottom.jpg) |

These project models use nominal dimensions in millimetres. They are simplified solids made for this review. Contact springs, retention force, lead forming tolerances, solder and plug clearance require a physical check.

| Ref | Local STEP | Reference and placement check |
|---|---|---|
| J10 | [Kinghelm KH-2.54FH-2X20P-H8.5](RePlug.3dshapes/Kinghelm_KH-2.54FH-2X20P-H8.5.step) | [C22440842](https://jlcpcb.com/partdetail/24088874-KH_2_54FH_2X20P_H85/C22440842) and the [footprint review](../../../review-revA.md#connector-footprints). The 51.30 × 5.00 × 8.50 socket opens below the board. The 40 tails exit on top. Confirm actual insertion depth. |
| J3 | [GCT USB4105-GF-A-060](RePlug.3dshapes/GCT_USB4105-GF-A-060.step) | [GCT drawing](https://gct.co/files/drawings/usb4105.pdf). The shell faces left, flush with X = 0. Height 3.31. The four 0.60 stakes and two guide posts stop inside the board. |
| J4 | [Samtec USB-A-S-F-B-TH](RePlug.3dshapes/Samtec_USB-A-S-F-B-TH.step) | [Samtec drawing](https://suddendocs.samtec.com/prints/usb-a-s-x-x-th-x-mkt.pdf). The flange extends 0.145 beyond the left edge. Check the formed retention legs and pin 1 against a sample. |
| J5 | [HCTL PM254-1-05-W-8.5](RePlug.3dshapes/HCTL_PM254-1-05-W-8.5.step) | [HCTL drawing](https://datasheet.lcsc.com/datasheet/pdf/257354a5e367715fc15840c0c48ae88f.pdf?productCode=C2897387). Overall 10.20 minus half the 0.40 tail gives 10.00 from the hole centre to the mating face at Y = 55. |
| BZ1 | [Same Sky CEM-1203(42)](RePlug.3dshapes/Same_Sky_CEM-1203_42.step) | [Same Sky drawing, p. 2](https://www.sameskydevices.com/product/resource/cem-1203-42-.pdf#page=2). Ø12 × 8.50, 6.50 pitch, plus mark at pad 1. The model shows the full 5.30 lead length before trimming. |
| U20, U21 | [onsemi 846AP](RePlug.3dshapes/onsemi_846AP_MSOP10.step) | [MSOP-10 drawing](https://www.onsemi.com/download/package-drawing/pdf/846ap.pdf). 3 × 3 body, 4.90 lead span and 0.50 pitch. Check the dot at pin 1 on both rotations. |

The other 119 fitted locations use the standard KiCad 10 model library. Install the 3D packages and check `KICAD10_3DMODEL_DIR` if those parts are missing. H1–H4, the seven test pads and J12 deliberately have no component bodies.

A KiCad 10.0.8 STEP export contained all 126 fitted references. Cross-sections just inside the board aligned with 59 drilled positions on J3, J4, J5, J10 and BZ1, including guide holes and stakes. No modelled solid on the seven added placements intersected the board substrate or another component. This check covers nominal CAD geometry only.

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
