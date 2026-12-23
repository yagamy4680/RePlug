[繁體中文](mechanical.zh-TW.md)

# Mechanical decisions

![Dimensioned placement](../assembly/placement.svg)

The top view uses the finished board's upper left as (0, 0) with X to the right and Y towards the Pi power jack. Add (100, 80) mm for KiCad coordinates. The RePlug outline starts 0.5 mm inward from the Pi 4B top edge. The PCB has four straight edges, R3 corners and four Ø2.70 mm non-plated M2.5 holes. Centres are X = 3.50 and 61.50, Y = 3.00 and 52.00. The pitch is 58 × 49 mm. At the short edge the hole centre is only 3 mm from the outline. A Ø5 head leaves 0.5 mm nominal. Do not assume standard wide washers fit.

J10 is the only rear part. Its pad 1 is (8.37, 4.27), pad 2 (8.37, 1.73). The 12 mm face gap assumes 8.5 mm male height and 8.5 mm socket height, giving 5 mm nominal engagement. The remaining body-to-Pi gap is 3.5 mm. Confirm the socket's entry recess, effective contact range, 0.64 mm square pin compatibility, 1.02 mm trial drill and bottom-out margin. Never use screw torque to close a fit error.

| Review section | Nominal calculation or allowance | Validation |
|---|---|---|
| Left USB pair | J3 and J4 centres differ by 18.305 mm. Overmould widths 11.8 and 16 mm leave about 4.4 mm between plugs. | Mate the thickest intended cables simultaneously and reverse USB-C. Check J3 guide holes and J4 tabs. |
| Front edge | J5 centre X 16.89. J8, J6 and J7 open upward. | Fit J5 with the lower Pi power lead, Micro-HDMI plugs and upper JST harnesses installed. Check removal under strain. |
| Vertical space | Allow 10 mm over K2, 8 mm over J4, 25 mm over the JST exits. | These are design allowances. Obtain maximum vendor heights and cable bend data. The 25 mm allowance gives 38.6 mm above the Pi PCB surface. |
| Right edge | The model leaves the Pi USB and Ethernet connectors exposed. | Measure shell setback, PoE pins, solder tails, J11 access, fan, heat sink, CSI and DSI ribbons. Neither a PoE HAT nor a case is included. |

The schematic and board use a six-pad USB-A placement proxy at J4 and generic sockets at J5 and J10. Match the Samtec and Kinghelm drawings before routing. At J3, two Ø0.65 mm guide holes in the GCT footprint generate four DRC flags because A1/B12 and A12/B1 share land positions. The closest hole-to-copper distance is 0.1944 mm against 0.2500 mm. Do not shrink the holes or lower global clearance to pass. Resolve the land pattern and fabrication capability together.

[Pi 4B dimensions](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet.pdf#page=8) · [GCT](https://gct.co/files/drawings/usb4105.pdf) · [Samtec](https://www.samtec.com/products/usb-a-s-f-b-th) · [3D assembly](../assembly/README.md)
