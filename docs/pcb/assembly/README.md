# Draft B · Pi 4B and Pico 2

[Dimensioned plan](revB/placement.svg) · [Print at 100% on A4](../draft/revB/fit-1to1.pdf) · [Mechanical dimensions](../design/mechanical.md) · [Bench connections](../../assembly/README.md)

These views show the proposed assembly. Body sizes, plugs, probe hardware and cable bends are approximate. Use the board drawing and real mating parts for measurements.

## KiCad board views

These two views come from the [Draft B PCB and STEP models](../draft/revB/README.md#open-the-board-in-3d). Use them for connector orientation and pin positions. The separate stack views below show cables and the Pi.

| [Component side](revB/kicad-top.jpg) | [Rear socket](revB/kicad-bottom.jpg) |
|---|---|
| ![Top with J3, J4, J5 and BZ1](revB/kicad-top.jpg) | ![Bottom with the 40-position J10 socket](revB/kicad-bottom.jpg) |

## Console and camera

![Front of the stack with a CP2102 adapter and the camera ribbon through the notch](revB/console-camera.jpg)

J5 exposes five positions. Only the three middle contacts connect. The example assumes a 16 mm wide CP2102 adapter. Check the adapter, its USB lead, Pi power plug and micro-HDMI cables together. J9, J6 and J7 are shown unplugged here. Try all three side-entry plugs with the adapter attached. Install the camera ribbon first, then lower the board around it. The 5 × 20 mm opening gives no room to operate the latch.

## Board and fasteners

![Stack seen from the left with the front edge cut and four mounting points](revB/stack.jpg)

The USB-C upstream and USB-A target ports face left. From left to right at the front are J5, J9, J6, the camera slot and J7. J8 faces up beside the slot. Check the two right-hand screw heads, bare J12 holes, J10 contact depth and Pi PoE pins on the [fit sheet](../draft/revB/fit-1to1.pdf). Check clearance under the board separately. The open bench assumes no fan.

## Pico 2 example

![Reference wire directions from the Pi 4B through RePlug to a shared Pico 2 cradle](revB/pico2-wiring.jpg)

The cyan loop connects the Pi to J3. Amber connects J4 to Pico USB. Violet carries J6 UART. Red carries J7 control and sensing. The dark Pi power lead ends outside the illustrated run. J8, J9 and J11 are open. The holder represents the [shared fixture](../../assembly/README.md#one-shared-cradle). Its internal harness and TP6 compression still need a mechanical design.

## Pi 4B port order

![Right side seen from outside the Pi with black USB, blue USB and RJ45 from left to right](revB/pi4b-ports.jpg)

In this side view **RJ45 is on the right**, nearest the 40-pin connector. The black USB pair on the left is nearest the power edge. In the top view with the header above the board, the order from top to bottom is RJ45, blue USB 3.0, black USB 2.0. The example takes the upper black socket. Check the Ethernet plug latch and shield against the board at H2. The [estimated 1.6 mm lateral gap](../design/mechanical.md#pi-4b-right-edge) has no tolerance allowance.

## Earlier views

[Draft A plan](placement.svg) · [Stack](stack.jpg) · [Cable example](pico2-wiring.jpg) · [Port order](pi4b-ports.jpg). Keep the former images for comparison. Use the Draft B wiring table for the changed J7 pinout.
