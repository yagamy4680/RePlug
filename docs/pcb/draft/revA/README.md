# Rev A · first design review

**Status — ready for a signal and placement review. Fabrication is blocked.** This is a Pi 4B fixture for one USB Full Speed Pico 2. Keep Rev A open until the decisions below are applied. Routing, manufacturing release and the development handoff have not started.

[Project goal](../../design/purpose.md) · [Four-sheet PDF](schematic.pdf) · [Board drawing](../../assembly/placement.svg) · [3D stack and cables](../../assembly/README.md) · [Sourcing](../../analysis/parts.md) · [Budget](../../analysis/cost.md)

## Review decisions

**A1–A4 were decided on 25–26 December 2026.** The answers are in the [review notes](../../../review-revA.md) and are not applied to these files yet. The table below keeps the original questions.

| ID | Decision for the owner | Proposed direction and consequence |
|---|---|---|
| A1 | Should a production test be able to prove that the Pico 3V3 rail is off without an external instrument? | U13 measures the switched 5 V rail only. Use a scope for initial qualification. If unattended proof is required, add a protected, high-impedance target sense input and a dedicated contact before routing. |
| A2 | Accept different connector sizes for J6 and J7? | Prefer changing J7 to a distinct keyed connector, possibly with the added sense contact. Today both are SH 4. A swapped harness can ground an active TX pin. Do not rely on colour for unattended operation. |
| A3 | Is the proposed cable exit usable with the intended Pi cooler, case and console adapter? | Keep J3 and J4 left, J5 front and J6/J7/J8 upward if actual plugs pass the dry fit. Move J5 if the lower Pi supply plug or fingers interfere. |
| A4 | Is a headered Pico 2 in a separate spring-contact cradle acceptable? | The automated BOOTSEL example depends on this accessory. If an existing cradle is unavailable, budget for an assembled fixture or reassess the target interface. Its cost is outside the current PCBA estimate. |

## Review in KiCad 10

Open [RePlug.kicad_pro](RePlug.kicad_pro) with the full directory intact, using the standard KiCad 10 footprint libraries. Local symbol and footprint tables resolve the review-specific parts. The board embeds the footprint geometry. For the PCB, hide the ratsnest to inspect placement and switch it back on to trace a selected net. Inspect F.Fab, B.Fab, both courtyards, pads, Edge.Cuts and Comments. External 3D model libraries are optional. The [assembly renders](../../assembly/README.md) include accessories that are not part of the KiCad model.

| Sheet | Inspect | Review result |
|---|---|---|
| [1 · Host](RePlug.kicad_sch) | J10 physical numbering, U4, U9 and J5 | ID bus separate. Pi 5 V feeds the LDO and coil. GPIO14/15 remain console pins. |
| [2 · Controller](Controller.kicad_sch) | RP2354A, regulator, crystal, SWD | GPIO allocation and supplies match the draft. Validate L1 orientation and short PGND, LX and FB paths during layout. |
| [3 · Power](Power.kicad_sch) | U15, K2, RS2, U13, J8 | Default off. COM 4 to NO 5. Correct shunt polarity. R20 is a conservative trial value and must be qualified with the intended load. |
| [4 · Interfaces](Interfaces.kicad_sch) | J3 to J4, U20, U21, J6 and J7 | Two independent CC resistors. D+ and D− preserve polarity. UART crosses once. Open collectors only sink. Verify leakage, optocoupler release and contact loading. |

See the [physical pin table](../../design/signals.md) and [power sequence](../../design/sequence.md). These are the initial engineering review findings. They do not constitute bench validation.

## Placement and Edge.Cuts findings

**Pi 4B orientation correction, 2026-12-24.** The previous assembly model put the host USB lead where the RJ45 jack belongs. With the 40-pin header at the top, the right edge runs from RJ45 to blue USB 3.0 to black USB 2.0. The example now connects the black pair to J3. Check the narrow gap at RJ45 and the PoE pins under H2 first. See the [mechanical reference](../../design/mechanical.md#pi-4b-right-edge) and [right-side view](../../assembly/README.md#pi-4b-port-order). The correction changes the host model and cable path. RePlug's schematic, footprints and Edge.Cuts remain unchanged.

![Connector locations and projected height stack](../../assembly/placement.svg)

- **Board outline.** 65 × 55 mm, 1.6 mm, four copper layers. Four R3 arcs join four straight edges. Four Ø2.70 mm NPTHs are on 58 × 49 mm centres. Use small heads. J10 is on B.Cu. The other components are on the front.
- **J3 fabrication blocker.** The USB4105 footprint has two physical hole-to-copper sites at 0.1944 mm against the 0.2500 mm rule. The shared pad names generate four reports. Check the [GCT drawing](https://gct.co/files/drawings/usb4105.pdf), finished hole tolerance and JLCPCB clearance. If the stack cannot support this geometry, choose another connector or a manufacturer-qualified footprint. No global rule relaxation was applied.
- **Mechanical blockers.** J4 uses a Molex 67643-based six-pad proxy for the Samtec order code. J5 and J10 use generic Kinghelm socket proxies. Verify drill sizes, mounting tabs, mating faces, insertion depth and socket orientation. J10 presently assumes 1.02 mm finished holes. Check the upright JST latches, SWD cable access, Pi USB/Ethernet shells, PoE pins, ribbons, cooling and actual simultaneous plug clearance. No enclosure is defined.
- **Before routing.** Move D3 as close to the J4 signal pins as practical. Optimise the U15–K2–RS2 path and Kelvin pickup. Place the regulator and bypass loops from the reference layout. Recheck L1 dot, crystal clearance and OE pull-ups. Confirm the stack-up with JLCPCB. The current positions are candidates.
- **Before ordering.** Apply the A1–A4 decisions, match every actual package and JLC code, review the routed board, clear ERC/DRC, verify the CPL and panel rails, and obtain a fully populated quote and confirm it with the owner against the [budget](../../analysis/cost.md). Do not generate an order from this review directory.

## Checks captured with KiCad 10.0.8

| Evidence | Result |
|---|---|
| [ERC](checks/erc.txt) | 0 errors, 0 warnings under the recorded checks |
| [PCB DRC with schematic parity](checks/drc.txt) | 0 schematic parity issues. Four J3 hole-clearance errors. 248 unconnected items on this deliberately unrouted board. No courtyard overlap reported. |
| [Independent contract assertions](checks/contract.txt) | 94 footprints, 83 fitted parts, 34 candidate codes. 363 numbered pads correspond to 356 distinct reference/pin pairs. 59 named nets and 52 NC nets. 45 selected signal groups match. |

The assertions compare the exported schematic against actual PCB pads and a separate map of expected connections. Several symbols use passive pins, so an ERC pass cannot certify polarity, voltage margins, pin mux or hardware sequencing. The checks do not prove fit, return paths, signal quality or power integrity.

Run from this directory with KiCad 10 and Python 3. Temporary files go outside the project.

~~~sh
review_dir=$(mktemp -d)
kicad-cli sch erc -o "$review_dir/erc.txt" RePlug.kicad_sch
kicad-cli sch export netlist --format kicadxml -o "$review_dir/nets.xml" RePlug.kicad_sch
python3 check_review.py "$review_dir/nets.xml"
kicad-cli pcb drc --schematic-parity -o "$review_dir/drc.txt" RePlug.kicad_pcb
kicad-cli sch export pdf -o "$review_dir/schematic.pdf" RePlug.kicad_sch
~~~

## Source attribution

The local review footprints adapt KiCad library geometry for the MSOP, USB-A and pin sockets. Standard footprints retain their original library names. See the [KiCad library licence and design exception](https://www.kicad.org/libraries/license/). Recheck modified land patterns against the selected manufacturers' drawings before use.
