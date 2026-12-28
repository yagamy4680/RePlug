[繁體中文](README.zh-TW.md)

# Draft C · Pi 4B and Pico 2 assembly review

[Dimensioned plan](revC/placement.svg) · [A4 paper fit](../draft/revC/fit-1to1.pdf) · [Mechanical dimensions](../design/mechanical.md) · [Bench guide](../../assembly/README.md)

## B · Direct harness for this revision

[![Top view of the Pi, RePlug, Pico Probe and Pico 2 with cable ends and pin numbers](revC/wiring-b.svg)](revC/wiring-b.svg)

Use a Pico 2 with fitted headers and DEBUG connector. J4 alone supplies the target. Insulate the loose J7.4 lead. Use a separate Pi USB port for Pico Probe and leave its UART and supply disconnected. Verify the actual pin numbers under the latches. J6, J7 and J9 accept the same plug and have different pin 2 functions. [A · Future cradle](revC/wiring-a.svg) illustrates an alternative with an underside TP6 contact. There is no cradle in this build.

## KiCad board views

| [Top](revC/kicad-top.jpg) | [Rear](revC/kicad-bottom.jpg) |
|---|---|
| ![Component side showing the front notch, J12 and the edge connectors](revC/kicad-top.jpg) | ![Bottom with J10](revC/kicad-bottom.jpg) |

[Open the project in 3D](../draft/revC/README.md#3d-models). These KiCad renders show orientation. Use the footprint and vendor drawings for measurement. Local connector, sounder and IC models approximate the envelopes. Cables and the Pi appear in the wiring drawing.

![Draft C board dimensions with the rear header projected on the front](revC/placement.svg)

## Fit before layout

1. Print at actual size and verify the 58 × 49 mm mounting pattern. Use four round M2.5 spacers with a nominal 12 mm gap. Check H1/H2 against J10 and the PoE pins. Measure engagement without forcing the board down.
2. Fit the CSI ribbon first. Pass its stiffener through the 5 × 20 mm notch. Check J8 and the screw heads. Try J5 with the actual serial adapter, Pi power, HDMI and the three SH plugs installed. Keep J8 empty in operation.
3. Fit J3, J4, the probe USB plug, Ethernet and both SH leads together. Check strain, latch access and the bend toward the DUT. Test that a loose SWD lead cannot touch the J12 holes.

## Pi 4B port order

![Pi side elevation with black USB, blue USB and Ethernet](revB/pi4b-ports.jpg)

This earlier view is retained only for the Pi port order. **RJ45 is nearest the 40-pin header.** From there toward the Pi power edge come blue USB 3.0 and black USB 2.0. Verify the estimated 1.6 mm side gap at the RJ45 shield on a physical stack. The [earlier stack](revB/stack.jpg) and [console example](revB/console-camera.jpg) show the unchanged edge positions. Use the C drawings for J12, reset logic, component positions and all wiring.
