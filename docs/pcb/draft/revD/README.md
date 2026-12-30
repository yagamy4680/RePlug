# RePlug · Draft D review

[繁體中文審查清單](README.zh-TW.md) · [Schematic, 10 pages](schematic.pdf) · [KiCad project](RePlug.kicad_pro) · [PCB](RePlug.kicad_pcb) · [A4 actual size](fit-1to1.pdf) · [Circuit and cost](engineering.md)

**Unrouted design review.** 65 × 55 mm, 1.6 mm, four layers, RP2354A. Based on [Draft C](../revC/README.md) at [0471d0e](https://github.com/yagamy4680/RePlug/commit/0471d0ec0578bb2d6b71d6c11f044bb2b27ccf66). No fabrication release, built hardware or flashable D firmware.

[![KiCad view of RePlug D with the two USB-C sockets, vertical service USB, source selector and probe headers](../../assembly/revD/kicad-perspective.jpg)](../../assembly/revD/kicad-perspective.jpg)

## Start here

1. Check the [direct Pico 2 harness](../../assembly/revD/wiring-d.svg) and [connector map](harness.csv). J3 is the host. J14 is for an external 5 V supply. Fit one J16 shunt with all power removed. Never feed J4 or J8 externally.
2. Review [power selection, debug connector, verification and cost](engineering.md). The initial model stays at 300 mA or lower. J8 at 1.5 A is an unqualified hardware test proposal. Standard STDC14 pin 3 only senses voltage.
3. Open the entire folder in KiCad 10.0.8 with the library tables, [local symbols](RePlug.kicad_sym), [footprints](RePlug.pretty/) and [nine STEP models](RePlug.3dshapes/). Keep the KiCad 10 stock footprint and 3D libraries installed. Compare [top](../../assembly/revD/kicad-top.jpg), [rear](../../assembly/revD/kicad-bottom.jpg) and [placement origins](placement-review.csv). The CSV uses top-view coordinates relative to editor (100,80) mm, positive Y down. It includes bare parts and is unsuitable as a factory CPL.
4. Review the [USB and I²C policy](../../../../firmware/revD/README.md). U7 combines supervision with a proposed CMSIS-DAP v2, CDC ACM and vendor HID device. The C11 host tests exercise command admission separately from the old power sequencer. Firmware integration and real browser validation remain open.

| Page | Source | Review |
|---|---|---|
| 1 | [Host](RePlug.kicad_sch) | J10, console, EEPROM, U4 and three extra child sheets |
| 2 | [Controller](Controller.kicad_sch) | U7, buck and local SWD rescue |
| 3 | [DUT power](Power.kicad_sch) | U15, K2, RS2, INA226 and shared J4/J8 output |
| 4 | [Interfaces](Interfaces.kicad_sch) | Host USB, P2, UART5 / CDC selection and existing sinks |
| 5 | [Hub](Hub.kicad_sch) | P3 enabled, P4 disabled, SYS5 to U25 |
| 6 | [Expansion](Expansion.kicad_sch) | GP27, buzzer, Qwiic and assigned J12 test row |
| 7 | [Recovery](Recovery.kicad_sch) | Pi I²C6 to U26 independent of U7 |
| 8 | [Source](Source.kicad_sch) | External J14, U27 system mux and J16 feed choice |
| 9 | [Probe](Probe.kicad_sch) | U29, J11, J13, auxiliary boot sink and reserved SWO |
| 10 | [Service](Service.kicad_sch) | P3 to J15, independent current limiting and data gate |

[Pi header](rpi4-40p-pinout.csv) · [U7](rp2354a-pinout.csv) · [U26](mcp23008-pinout.csv) · [Parts / RFQs](parts-review.csv)

[![Front and back components](../../assembly/revD/placement.svg)](../../assembly/revD/placement.svg)

## Evidence

| Check | Recorded result |
|---|---|
| [ERC](checks/erc.txt) | 0 errors and 0 warnings |
| [DRC](checks/drc.txt) | 0 rule violations, 0 schematic parity issues, **499 unconnected items**. No tracks, vias or copper pours. In1 keepout retained. Review the inherited ignored categories in the reports. |
| [Net and placement assertions](checks/contract.txt) | 195 footprints, 172 fitted, 50 MPNs. 703 numbered pads, 690 ref/pin pairs, 127 complete signal groups, 63 NC. 122 IC/header rows and 43 harness contacts. |
| [Mechanical screen](checks/step.txt) | 172 component groups. No interference above the recorded threshold with nominal models. No mated connectors or Pi included. |
| [Existing C tests](checks/firmware.txt) and [D grant tests](checks/policy.txt) | 23 earlier tests. 835 D command expectations plus assertions. No electrical validation. |

Run in this directory with assertions enabled.

~~~sh
kicad-cli sch erc --severity-all -o /tmp/d-erc.txt RePlug.kicad_sch
kicad-cli sch export netlist --format kicadxml -o /tmp/d.xml RePlug.kicad_sch
python3 -B check_review.py /tmp/d.xml
kicad-cli pcb drc --schematic-parity --severity-all -o /tmp/d-drc.txt RePlug.kicad_pcb
~~~

The screenshots and [STEP check](check_step.py) use local STEP models plus **simplified substitute shapes** for stock library parts. To reproduce that limited check with CadQuery 2.7.0, create a temporary library in an empty directory. The variable applies to this export alone. Repeat with actual models and a real Pi before relying on height or mating clearance.

~~~sh
work=$(mktemp -d)
python3 -B visual_proxies.py "$work/models"
KICAD10_3DMODEL_DIR="$work/models" kicad-cli pcb export step --no-dnp --no-unspecified -o "$work/assembly.step" RePlug.kicad_pcb
python3 -B check_step.py "$work/assembly.step"
~~~

Before routing, close the assembly, USB, power and hardware-in-loop items in the [review checklist](README.zh-TW.md). Retain A–C as history. Identify the owner-approved commit in any detailed routing handoff.

