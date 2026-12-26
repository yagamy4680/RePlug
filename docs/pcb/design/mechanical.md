[繁體中文](mechanical.zh-TW.md)

# Mechanical decisions

![Dimensioned placement](../assembly/revB/placement.svg)

The top view uses the finished board's upper left as (0, 0) with X to the right and Y towards the Pi power jack. Add (100, 80) mm for KiCad coordinates. The RePlug outline starts 0.5 mm inward from the Pi 4B top edge. The PCB has a front notch, R3 outer corners and four Ø2.70 mm non-plated M2.5 holes. Centres are X = 3.50 and 61.50, Y = 3.00 and 52.00. The pitch is 58 × 49 mm. At the short edge the hole centre is only 3 mm from the outline. A Ø5 head leaves 0.5 mm nominal. Do not assume standard wide washers fit.

J10 is the only rear part. Its pad 1 is (8.37, 4.27), pad 2 (8.37, 1.73). The 12 mm face gap assumes 8.5 mm male height and 8.5 mm socket height, giving 5 mm nominal engagement. The remaining body-to-Pi gap is 3.5 mm. Confirm the socket's entry recess, effective contact range, 0.64 mm square pin compatibility, 1.02 mm trial drill and bottom-out margin. Never use screw torque to close a fit error.

## Draft B · Plug and cable envelopes

[Top view](../assembly/revB/placement.svg) · [A4 paper fit sheet](../draft/revB/fit-1to1.pdf) · [Front view with CP2102 and camera](../assembly/revB/console-camera.jpg)

| Feature | Nominal geometry in mm | Review |
|---|---|---|
| J3 / J4 | Left at Y 14.345 and 32.650. Centre separation 18.305. | 11.8 and 16 mm plug widths leave about 4.4 mm. Try both USB-C orientations. |
| J5 | Pin 1 at (13.08, 45). Pin 5 at (23.24, 45). X centre 18.16. | Keep the front clear to X 27. A 16 mm dongle reaches X 26.16, leaving 0.84 to that limit. Verify its real width and simultaneous Pi USB-C and micro-HDMI access. |
| J9 / J6 / J7 | X 31.0 / 39.2 / 54.0. All three face +Y. Origins at Y 51.65. | From Y 52.40 an SH anchor would reach 55.175. Moving in 0.75 leaves 0.575 copper setback. The nominal plastic face ends at Y 54.225. Check latch access and insertion over the edge. |
| CSI | The Pi drawing gives X 46.5 and Y 55.5 − 11.5 = 44.0. Cut X 44–49, Y 35–55, R1 internal radii. | Nominal 16 mm ribbon spans Y 36–52. Fit it first. No finger room in the slot. Verify full cable stiffener, latch and bend under a real load. The DSI socket remains covered. |
| J8 / J11 | Upward PH2 at X 40.275 and upward SH3 at X 57.775. J8 is inside the board beside the notch. | Leave J8 empty for Pico 2. Check an upright cable does not push the ribbon or block J11. |
| J12 | Outer 12 at X 63.40, Y 18.58–46.52. Inner four at X 60.86, Y 38.90–46.52. Ø1.00 holes, Ø1.70 lands. | Outer copper ends 0.75 inside the edge. Only bare holes. Keep metal tools away from PoE and USB shells. |
| BZ1 | Centre (31.65, 41.62), Ø12, pitch 6.5. | At the proposed (29.15, 40.45), the reviewed courtyard crowds J5. U21 moved right. Confirm the sound opening stays clear. |
| Clearance above the board | Allow 10 for K2, 9 for BZ1 and 8 for J4. The 12 mm gap plus PCB puts the RePlug component surface 13.6 above the Pi. | Open bench without a fan. Allow an initial 25 above a mated vertical plug area. Check the real heatsink, plugs, cables and board flex. |

## Pi 4B right edge

The [Pi 4B product photograph](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008344-DS-7-raspberry-pi-4-product-brief.pdf#page=2) identifies the sockets. The [official mechanical drawing](https://datasheets.raspberrypi.com/rpi4/raspberry-pi-4-mechanical-drawing.pdf) gives the three port centre distances from the Pi bottom edge and the shell heights above the Pi board. The drawing uses the USB-C power edge as the bottom. In RePlug coordinates that edge is at Y = 56.00 − 0.50 = 55.50 mm. Subtract each distance from 55.50 mm.

| From the 40-pin edge toward power | From Pi bottom (mm) | RePlug centre Y (mm) | Height Z (mm) | Use in this example |
|---|---:|---:|---:|---|
| RJ45 | 45.75 | 9.75 | 13.5 | Keep network access clear |
| USB 3.0, blue pair | 27.00 | 28.50 | 16.0 | Available |
| USB 2.0, black pair | 9.00 | 46.50 | 16.0 | Upper socket to J3 |

**Check horizontal clearance.** RePlug spans Z = 12.0–13.6 mm. The RJ45 shell reaches 1.5 mm above its underside, and the USB stacks reach 4.0 mm above it. These heights rule out overlapping the port bodies in plan. The scaled drawing puts the inner shell edges near X = 66.6 mm for RJ45 and X = 70.4 mm for USB. With the board ending at X = 65 mm, that suggests roughly 1.6 mm and 5.4 mm of lateral space. Those X values are estimates read from the outline. They have no supplier tolerance. Check shield tabs, solder, post play and board alignment on a real stack before relying on either gap.

**Check below H2.** The Pi PoE header centre projects to about (61.5, 9.14) mm, 6.14 mm toward the power edge from H2. Its projected area overlaps the top-side test pads TP1 and TP2. These pads have no through tails. Keep that underside area clear and check the tallest Pi pin against the assembled gap. Fit the Ethernet boot and USB lead together and check latch access. The new [side view](../assembly/README.md#pi-4b-port-order) shows the order with the cables removed.

## Project footprint changes

Applied for review only. J3 uses USB4105-GF-A-060, with 0.60 mm stakes. The ground lands A1/B12/A12/B1 are 1.07 long at local Y −3.720. Minimum rounded-pad to Ø0.65 NPTH distance is 0.2723 against the unchanged 0.25 rule. Check wetting, retention and solder fill on 1.6 mm FR-4. J4 has Ø0.92 signal drills, face +13.11 and rear −0.99 in its local Y. The flange extends about 0.145 past the board. Confirm pin 1 and shell attachment with a sample. J5 uses five Ø1.02 drills at 2.54 pitch, a 13.1 body and a provisional 10 mm projection. J10 has Ø1.02 drills, a 51.30 × 5 body and about 0.85 to a Ø5 spacer at H1/H2. Use round spacers. Courtyards include assembly margins. No mechanical fit or DFM sign-off has occurred.

[Pi 4B](https://datasheets.raspberrypi.com/rpi4/raspberry-pi-4-mechanical-drawing.pdf) · [GCT](https://gct.co/files/drawings/usb4105.pdf) · [Samtec](https://suddendocs.samtec.com/prints/usb-a-s-x-x-th-x-mkt.pdf) · [JST](https://www.jst-mfg.com/product/pdf/eng/eSH.pdf) · [3D](../assembly/README.md)
