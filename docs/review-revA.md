[繁體中文](review-revA.zh-TW.md)

# RePlug Rev A review notes

Last updated: 2026-12-26. Review of the unrouted Rev A in [docs/pcb/draft/revA](pcb/draft/revA/README.md).

**These are opinions only. No KiCad design file has been changed, and none will be changed from this review.** Changes described below are for the owner to apply or reject.

## Summary

| Item | Status |
|---|---|
| A1 · Prove the Pico 3.3 V rail is off | **Decided 2026-12-25:** add a sense wire |
| J7 pinout | **Set by the owner 2026-12-25:** 4 pins, GND, RUN, SENSE, BOOT |
| A2 · J7 connector type | **Decided 2026-12-25:** keep 4-pin JST SH, the same as J6 |
| A3 · Cable exits | **Decided 2026-12-25:** no fan. J6 and J7 become side entry on the front edge. J3, J4, J8 and J11 keep their types |
| Camera cable opening | **Requested by the owner 2026-12-25:** the Pi camera must be usable with a straight cable. Proposed: a 5 × 20 mm notch in the front edge |
| New Qwiic connector, J9 | **Decided 2026-12-25:** side entry, on a separate Pi I2C bus, GPIO22/23 |
| A4 · Spring-contact cradle | **Decided 2026-12-26:** build one |
| GPIO pads | **Requested by the owner 2026-12-26:** unused RP2354A pins on pads along the edge beside the Pi's USB and Ethernet ports |
| Space beside J5 | **Requested by the owner 2026-12-26:** room for a 5-pin CP2102 USB dongle plugged straight into J5. **Decided:** J5 becomes a 5-pin socket |
| Buzzer | **Requested by the owner 2026-12-26:** driven by one RP2354A PWM pin |
| Debug link from the Pi | **Decided 2026-12-26:** Pi GPIO24 to SWDIO, GPIO25 to SWCLK |
| USB hub | **Decided 2026-12-26:** one port to the RP2354A, one to the Pico 2 |
| Parts sourcing | **Preference set 2026-12-26:** parts sold by both JLCPCB and a global distributor |
| J3, J4, J5, J10 footprints | Checked. Hole patterns match; small corrections proposed |
| Cost | About NT$10,600 for five boards with factory fixtures and everything above. An estimate |
| Budget | **Decided 2026-12-26:** raised above the original NT$9,000 ceiling, so nothing is dropped. No new ceiling has been set |

## Board decisions

### A1 · Sense the Pico 2 3.3 V rail (decided)

U13 measures only the switched 5 V rail, so it cannot show that the Pico's 3.3 V rail has collapsed. The owner chose to add a sense wire from Pico 2 pin 36 (3V3) to J7, read by U7 GP27.

Proposed circuit: 100 kΩ from J7.3 to GP27, 100 kΩ from GP27 to GND, and 100 nF from GP27 to GND. A 3.3 V rail reads as about 1.65 V. The divider draws about 17 µA from the target and only loads the rail, so it cannot power it.

- **A broken wire looks like a dead rail.** Both read 0 V. Firmware must see a valid 3.3 V reading before and after each power cycle before it reports the cycle as proven.
- **Still to verify on the bench:** the reading and discharge time against a scope, including with J6 and a debug probe connected.

### J7 pinout (set by the owner)

| J7 pin | Rev A today | New | Pico 2 end |
|---|---|---|---|
| 1 | GND | GND | A ground pin; pin 13 in the present cable schedule |
| 2 | RUN_LOW | RUN_LOW | Pin 30 |
| 3 | GND | **SENSE** | Pin 36, 3V3 |
| 4 | BOOT_LOW | BOOT_LOW | TP6 |

The second ground is not essential. RUN and BOOT are slow pull-low signals, SENSE is a steady level, and J6 and the USB cable also share ground. Check the BOOT waveform with a scope at the final cable length.

### A2 · J7 connector type (decided)

The owner chose to keep the 4-pin JST SH, and later asked for the side-entry version (see A3). J6 and J7 stay the same type, so their cables can still be swapped. The new Qwiic connector J9 uses the same 4-pin SH plug, so there are now three. With the new pinout:

| Swap | Result |
|---|---|
| UART cable in J7 | Pico TX meets the SENSE divider instead of ground, so it is no longer shorted. The SENSE reading is false. |
| RUN/BOOT cable in J6 | BOOT is held at ground, which can keep the Pico in BOOTSEL. UART traffic can drive RUN. |
| UART cable in J9 | The Pi's 3.3 V reaches Pico GP1, even when the Pico is off. SCL is held at ground, which blocks that I2C bus. |
| RUN/BOOT cable in J9 | The Pi's 3.3 V reaches RUN, and the I2C lines connect to the Pico's 3V3 rail and BOOT. |

| Option | Effect | Added cost for five |
|---|---|---:|
| 4-pin JST GH, latching (recommended by the review, not chosen) | 1.25 mm pitch against 1.0 mm, so the cables cannot be swapped. Needs a new footprint and a GH cable. Part: [BM04B-GHS-TBT, C161692](https://jlcpcb.com/partdetail/C161692), US$0.3004. | about NT$57 |
| **Keep 4-pin JST SH (chosen)** | No part change. Relies on labels, so it is suitable only when a person checks the cables. | 0 |

The cost covers the part difference, one more feeder and import tax. It excludes the cable. 

**Opinion:** the J9 cases are worse than the original J6/J7 swap, because they put Pi power on Pico pins and can undermine the power-off test. If J9 is added, a different connector type for J6 and J7 is worth another look.

Because the connectors match, label both ends of each cable and check them against the pinout before every unattended run. The cradle end needs the same care.

### A3 · Cable exits (decided)

The owner's answers:

- No fan will be used. This review assumes an open bench with no case. A heatsink up to about 5 mm tall should fit under the board, which is an estimate from the 12 mm gap.
- J6 and J7 change to side entry on the front edge, facing the same way as J5.
- The other JST connectors, J8 and J11, stay as they are. J3 and J4 also stay. J5 keeps its place but gains a pin, as described below.

Part: [SM04B-SRSS-TB, C160404](https://jlcpcb.com/partdetail/C160404), US$0.2272, in stock on 2026-12-25. KiCad has a matching footprint, `JST_SH_SM04B-SRSS-TB_1x04-1MP_P1.00mm_Horizontal`.

The positions below allow for the camera notch and the USB dongle at J5, both described later. They use the board coordinates of the mechanical notes, with each connector face flush with the front edge.

| Connector | Centre X, mm | Centre Y, mm | Courtyard X, mm |
|---|---:|---:|---|
| J9, Qwiic | 31.0 | 52.4 | 27.1 to 34.9 |
| J6, UART | 39.2 | 52.4 | 35.3 to 43.1 |
| Camera notch | 46.5 | | 44.0 to 49.0 |
| J7, RUN/BOOT | 54.0 | 52.4 | 50.1 to 57.9 |

J8 has to move inland to make room. It keeps its part and upward entry. J7 stays on the right, close to U23. This is arithmetic from the footprints, not a KiCad check. The cables leave above the Pi's Micro-HDMI and audio connectors, so include those plugs in the dry fit.

### Camera cable opening (requested)

The Pi's camera will watch the device under test, so its flat cable must rise straight up through RePlug without a bend. Rev A has no opening there.

**Where it must be.** The [Pi 4B drawing](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet.pdf#page=8) puts the camera connector 46.5 mm from the left edge, centred 11.5 mm from the front edge. In RePlug coordinates that is X 46.5, Y 44.0. The usual 15-way camera cable is about 16 mm wide, so it covers about Y 36 to 52. The examples in the HAT+ specification centre this opening at 50 mm and 52.5 mm instead, so their positions should not be copied for a Pi 4B.

**Proposed opening.** A rectangular notch, open to the front edge: X 44.0 to 49.0, Y 35.0 to 55.0, with 1 mm radius inner corners. An open notch lets the board go on or off with the camera cable still connected, which a closed slot does not.

**What is in the way today:**

| Part | Conflict | Suggested move |
|---|---|---|
| U22, the RUN optocoupler | Sits across the opening, X 43.7 to 49.3, Y 34.6 to 46.7 | Turn it sideways above U23, around X 49.5 to 61.5, Y 28.5 to 34.1. RUN then stays on J7's side of the notch. |
| J8 | Takes the front-edge space the connectors now need | Inland, around X 36.5 to 43.4, Y 32.5 to 38.0 |
| R7, R37, R38 and C4 | Under U22's new position | Shift nearby. Keep C4 close to crystal Y2. |

These areas are clear of the other large parts by calculation, with the buzzer below also placed, but the layout must be tried in KiCad. The Pi 4B port correction affects only the right edge, so the front-edge positions, the notch and the hub position do not change. The notch also cuts the ground plane, so signals between the left and right of it must go around its inner end, above Y 35. A 5 mm notch does not leave finger room for the Pi's cable latch. Fit the camera cable before RePlug, or widen the notch if there is space.

The Pi's display connector, on the left edge under J3, is still covered. Nobody has asked for it to be usable.

### J9 · New Qwiic connector (decided)

The owner wants a side-entry Qwiic connector so the Pi can read an I2C temperature sensor. The first request was for the ID bus. After this review, the owner chose a separate bus on GPIO22/23. The [standard pin order](https://learn.adafruit.com/introducing-adafruit-stemma-qt) is 1 GND, 2 3.3 V, 3 SDA, 4 SCL.

**Why not the ID bus.** The [HAT+ specification](https://pip-assets.raspberrypi.com/categories/1215-raspberry-pi-hat/documents/RP-008281-DS-2-hat-plus-specification.pdf) allows only an ID EEPROM on GPIO0 and GPIO1 and says not to connect anything else.

| Option | For | Against |
|---|---|---|
| ID bus, GPIO0/1 (first request, not chosen) | No extra pins or pull-ups. A sensor at an address other than U9's 0x50 can share the bus. | Breaks the specification, although RePlug does not claim HAT compliance. A faulty or misplugged sensor can stop the Pi reading U9 at boot. **It shares a Pi I2C controller with the camera connector.** Raspberry Pi's [overlay notes](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) warn that enabling it can interfere with the Pi Camera, which will be in use. |
| **Separate bus, GPIO22/23 (chosen)** | Pi 4 has a hardware I2C bus there, enabled with `dtoverlay=i2c6,pins_22_23`. A sensor fault cannot affect U9 or the controller. | Uses two free Pi pins, J10.15 and J10.16, and two more 3.9 kΩ pull-ups. |

J9 takes its 3.3 V from the Pi, so a sensor keeps running while the Pico is off.

### GPIO pads for the RP2354A (requested)

The owner wants the unused RP2354A pins brought out along the right edge, beside the Pi's USB and Ethernet ports, as drone flight controllers do.

After A1 uses GP27 and the buzzer uses GP14, 13 pins are free: GP15 to GP25, GP28 and GP29. GP28 and GP29 can also read analogue voltages.

**Proposal:** J12, 16 plated holes at 2.54 mm pitch: the 13 pins, two GND and one 3.3 V. Holes hold a wire better than flat pads and also accept a pin header. There is no part to buy.

| J12 part | Holes | Centre X, mm | Centre Y, mm |
|---|---:|---:|---|
| Outer column | 12 | 63.40 | 18.58 to 46.52 |
| Inner column | 4 | 60.86 | 38.90 to 46.52 |

**Position corrected on 2026-12-26.** The first proposal was a single column from Y 8.5 to 46.6. It was drawn up before the [Pi 4B port correction](pcb/design/mechanical.md#pi-4b-right-edge), and its rear end does not fit:

- Its first two holes sat above the Pi's PoE pins, which cover about X 59 to 64, Y 6.6 to 11.7. Those pins can carry PoE voltage, up to 57 V, if the network cable supplies it, so keep holes and wire ends away from them.
- The same two holes crowded test pad TP2.
- Its first four holes were beside the Ethernet socket, whose metal shell is only about 1.6 mm from the board edge and level with RePlug's top surface.

The new position avoids all three. By calculation it also clears the mounting holes, J11, U23 and the proposed places for U22 and J7. The Pi outlines are scaled from Raspberry Pi's drawing, so check them on a real board.

- Set the pad order during routing, and print each GPIO number beside its pad.
- The signals are 3.3 V and connect straight to the chip, with no protection.
- The 3.3 V pad shares regulator U4 with the controller. Set its current limit once U4's heat has been checked, and print it on the board.
- Solder wires with RePlug off the Pi. The Pi's USB shells stand about 2.4 mm above RePlug's top surface, roughly 5 mm from this edge. Lead wires upward or inward, and use only a vertical pin header.

### Space beside J5 for a USB dongle (requested)

The owner will plug a [CP2102 USB dongle](https://www.icshop.com.tw/products/368030501364) straight into J5. The dongle has five pins and J5 has four today, so the fifth pin would hang past the end of J5. The owner chose to make J5 a 5-pin socket.

**Keep the space from J5 to X 27 clear.** The fifth pin lands at about X 23.2. The shop does not give the dongle's width. Similar modules are listed at 14 to 16 mm wide, which reaches X 26.2 when centred on its five pins. The connector positions above already allow for this, and J8 is no longer beside J5.

| J5 pin | RePlug | Dongle pin |
|---|---|---|
| 1 | Not connected | 3V3 |
| 2 | Pi RX | TXD |
| 3 | Pi TX | RXD |
| 4 | GND | GND |
| 5, new | Not connected | 5V |

- **Confirmed by the owner on 2026-12-26:** this pin order, and 2.54 mm between pins, which matches J5. The dongle's width is still unconfirmed.
- **Pin 5 must stay unconnected.** It covers the dongle's 5 V pin, which comes from the PC. Joining it to the board would tie the PC's supply to the Pi's.
- **Proposed part:** [HCTL PM254-1-05-W-8.5, C2897387](https://jlcpcb.com/partdetail/C2897387), right angle, US$0.1342, about 1,600 in stock on 2026-12-26. The Kinghelm range used today was not found in a 5-pin right-angle version. No 5-pin right-angle socket was found in stock at JLCPCB that a global distributor also sells. The second source would be [Sullins PPTC051LGBN-RC at Digikey](https://www.digikey.com/en/products/detail/sullins-connector-solutions/PPTC051LGBN-RC/S5441-ND/775899), once its drawing is compared.
- **Footprint, from the HCTL drawing:** five 1.02 mm holes at 2.54 mm, adding one at X 23.24 to the present four. The body is 13.1 mm long, X 11.6 to 24.7. Pins to mating face come to about 10.0 mm, scaled in part from the drawing, so the face stays flush with the board edge.
- The dongle extends out over the Pi's power and first Micro-HDMI plugs. Include them in the dry fit.

### Buzzer (requested)

The example part, [PUI AT-0927-TT-6-R](https://jlcpcb.com/partdetail/C3811787), is a 9 mm buzzer rated 3 V and up to 80 mA, and it needs a PWM tone of about 2.7 kHz. Digikey lists it, but **JLCPCB had none in stock on 2026-12-25**, and this board needs every part fitted there.

**Proposed part:** [Same Sky CEM-1203(42), C3812098](https://jlcpcb.com/partdetail/C3812098), also [listed at Digikey](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/CEM-1203-42/412412). It is a through-hole part 12 mm wide, needs a 2.048 kHz tone, is rated 3.5 V and 35 mA with a 3 to 5 V range, and is US$1.36 with 40 available at JLCPCB. PI_5V sits at the top of that range, so leave room for a series resistor.

**Fallback:** [Same Sky CMT-8504-100-SMT-TR, C22359707](https://jlcpcb.com/partdetail/C22359707), also [listed at Digikey](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/CMT-8504-100-SMT-TR/10326202). It is smaller (8.5 mm square) and has about 1,090 available, but costs US$2.36, draws 150 mA and is much louder.

A GPIO pin cannot supply this current, so the buzzer needs a small driver:

- GP14 (U7 pin 18, PWM) through 1 kΩ to the gate of an AO3400A, with 10 kΩ from gate to GND so it stays silent at reset
- the buzzer between PI_5V and the transistor's drain
- a 1N4148WS across the buzzer, cathode to PI_5V

Every driver part is already used on the board. Using PI_5V keeps the buzzer's current off the controller's 3.3 V supply, which is also the reference for the A1 measurement. A 12 mm part fits when centred at about X 29.15, Y 40.45, with TP7, TP8, C26 and R34 moved. This is 0.4 mm further right than first proposed, because the new fifth pad of J5 left only about 0.26 mm to the buzzer's body. The gap is now about 0.58 mm to that pad and 0.32 mm to U21's courtyard. The buzzer and driver add about NT$320 for five boards.

### Debug link from the Pi to the RP2354A (decided)

Connect Pi GPIO24 (J10.18) to SWDIO and GPIO25 (J10.22) to SWCLK. Both pins are free, and they are the defaults in Raspberry Pi's OpenOCD configuration `raspberrypi-swd.cfg`. The Pi can then flash and debug the controller with no extra hardware. The commands are in the [OpenOCD guide](openocd-gpio-swd.md).

- J11 stays as a backup on the same two signals. Never use a debug probe on J11 while the Pi is driving them.
- This is the recovery route when the controller's firmware or USB does not respond.
- While the controller is being flashed, its outputs are released. The existing pull resistors then switch the Pico 2's power and data off.

### USB hub (decided)

J3 feeds a hub on RePlug, so one cable from the Pi reaches both the controller and the Pico 2:

- **Port 1:** to the RP2354A's USB pins, U7.52 (D+) and U7.51 (D−), through 27 Ω resistors close to U7. Both pins are unconnected today.
- **Port 2:** to U20, then J4 and the Pico 2 as now. U20 still disconnects the Pico 2's data.
- **Pico 2 power does not change.** It still runs from J3 through U15 and K2, controlled by the RP2354A. The hub's port-power outputs are not used.

**Proposed part: [Microchip USB2514BI-AEZG-TR, C58940](https://jlcpcb.com/partdetail/C58940), not the 2512.** It is the 4-port version from the same family, in a 6 × 6 mm 36-pin package. The two spare ports are switched off by tying their data pins to 3.3 V.

| Part | JLCPCB, 2026-12-26 | Global distributor |
|---|---|---|
| **USB2514BI-AEZG-TR** | US$2.16, about 10,300 available | [Digikey](https://www.digikey.co.uk/en/products/detail/microchip-technology/USB2514BI-AEZG-TR/3873166) |
| USB2512B-AEZG-TR | US$3.04, 34 available | [Digikey](https://www.digikey.com/en/products/detail/microchip-technology/USB2512B-AEZG-TR/5043024), Mouser, Arrow |

It also needs a 24 MHz crystal, for example [ABM8G-24.000MHZ-18-D2Y-T, C596911](https://jlcpcb.com/partdetail/C596911), also [at Digikey](https://www.digikey.com/en/products/detail/abracon-llc/ABM8G-24-000MHZ-18-D2Y-T/2218019). About 20 small parts go around it, including a 12.0 kΩ 1% resistor on RBIAS. In total the hub adds about NT$830 for five boards.

**Flashing over USB:**

1. Build the controller firmware with the Pico SDK's USB serial port enabled.
2. `stty -F <port> 1200` then restarts it in BOOTSEL mode, and the Pi can copy a UF2 file to it.
3. This only works while that firmware is running. Use the debug link for the first flash and for recovery.

**Check these before routing:**

- **Both devices look alike.** The controller and the Pico 2 are both Raspberry Pi USB devices, so `/dev/ttyACM0` could be either one. Select by hub port, through `/dev/serial/by-path`, or the wrong board may be reset.
- **Heat in U4.** The hub's 3.3 V would come from U4. The datasheet of the older USB2512 lists roughly 105 to 200 mA, depending on use. The figure for the USB2514BI was not confirmed. If U4 gets too hot, give the hub its own AP2112K.
- **Space is tight.** The hub fits at about X 16 to 23, Y 6 to 13, between J3 and U15, if R20, R22 and C23 move. That covers the chip only. Its crystal and small parts must fit around it.
- **USB routing is harder.** The link from the Pi to the hub now runs at 480 Mbit/s, so it needs a proper 90 Ω pair over unbroken ground. Until now the board only carried 12 Mbit/s.
- **Keep the hub on the front.** The largest saving in the cost section depends on J10 being the only part on the back.

Microchip's hub datasheet could not be opened during this review. Take the strap, capacitor and crystal values from it before drawing the circuit.

### Parts sourcing rule (preference)

The owner prefers parts sold by both JLCPCB and a global distributor such as Digikey, Mouser or Arrow. Checked against that:

| Part | Finding | Suggestion |
|---|---|---|
| J10, Kinghelm 2 × 20 socket | No global distributor found | [Sullins PPPC202LFBN-RC, C3322233](https://jlcpcb.com/partdetail/C3322233) meets the rule, with 50 available, but adds about NT$790 for five boards. **Decided 2026-12-26:** keep Kinghelm, with Sullins as the second source. |
| J5, 5-pin socket | No single part meets the rule in stock | HCTL, with Sullins as the second source |
| J3, USB-C | USB4105-GF-A-120 is pre-order only at JLCPCB | [USB4105-GF-A-060, C3025063](https://jlcpcb.com/partdetail/C3025063): same GCT series, 870 available, US$1.46. Check its shell tab length. The pad trim below still applies. |
| R20, 150 kΩ | Out of stock | [Yageo RC0402FR-07150KL, C93947](https://jlcpcb.com/partdetail/C93947) |
| Other UNI-ROYAL resistors | JLCPCB and LCSC only | The same values in Yageo's RC0402FR-07 series, at almost the same price. For example 10 kΩ is C60490 and 100 kΩ is C60491. |
| Everything else | Brands that global distributors normally carry, such as JST, Omron, TI, onsemi and Abracon | Confirm each part number before ordering |

### A4 · Spring-contact cradle (decided)

The owner chose to build one cradle, shared by all five boards.

A cradle is a holder the Pico 2 plugs into. Most signals reach the Pico through its header pins, but BOOTSEL is only available on TP6, a flat pad on the underside. A spring pin in the cradle presses on that pad, so RePlug can force BOOTSEL without a person holding the button.

![Pico 2 cradle concept: TP6 under the board, a spring pin pressing on it, and the three options](review-revA-cradle.png)

No ready-made fixture that reaches TP6 was found. All costs are estimates and include one set of cables.

| Option | Effect | Cost, NT$ |
|---|---|---:|
| **Build one cradle (chosen)** | One set serves all five boards in turn. Keeps automated BOOTSEL. The TP6 probe lead may need soldering, which conflicts with the no-solder plan. | about 1,650 |
| Skip TP6 and flash over SWD | Drops automated BOOTSEL testing, a stated purpose of the board. | about 890, or 1,330 with a debug probe |
| Decide after the boards arrive | Nothing spent now. Automated BOOTSEL stays unproven. | 0 now |

This needs no RePlug schematic change. The cradle itself has not been designed. It must provide:

- sockets for a Pico 2 with header pins
- a spring pin on TP6, about 7.9 mm from the pin 1 edge and 13.3 mm from the USB end, scaled from Figure 4 of the [Pico 2 datasheet](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf). Measure a real board before making it.
- J7 connections: GND to pin 13, RUN to pin 30, SENSE to pin 36, BOOT to TP6
- J6 connections: GND to pins 3 and 8, DUT_RX to pin 2, DUT_TX to pin 1
- labelled or keyed cable ends, because J6 and J7 use the same plug

Still to settle in that design: how to connect the spring pin without soldering, for example with a probe sleeve that takes a crimped wire.

## Schematic changes these decisions imply

Not applied. Reference numbers are suggestions; R38 and C26 are the highest in use today.

| # | Sheet | Change | Follows from |
|---|---|---|---|
| 1 | Interfaces | Move J7.3 from GND to a new net, TARGET_3V3 | A1, pinout |
| 2 | Controller or Interfaces | Add R39, 100 kΩ (C25741), from TARGET_3V3 to a new net, SENSE_ADC | A1 |
| 3 | Same sheet | Add R40, 100 kΩ (C25741), from SENSE_ADC to GND | A1 |
| 4 | Same sheet | Add C27, 100 nF (C1525), from SENSE_ADC to GND, placed near U7 | A1 |
| 5 | Controller | Connect U7 pin 41 (GP27, unconnected today) to SENSE_ADC | A1 |
| 6 | Interfaces | Change J6 and J7 to SM04B-SRSS-TB (C160404), side entry, keeping pin numbers | A3 |
| 7 | Host | Add J9, SM04B-SRSS-TB: 1 GND, 2 PI_3V3, 3 SDA, 4 SCL | Qwiic request |
| 8 | Host | Connect J9.3 to J10.15 (GPIO22, SDA) and J9.4 to J10.16 (GPIO23, SCL) on two new nets. Add R41 and R42, 3.9 kΩ (C413091), from them to PI_3V3 | Qwiic decision |
| 9 | Board only | Cut the camera notch in Edge.Cuts, then move U22, J8, R7, R37, R38 and C4 | Camera request |
| 10 | Controller | Add J12, 16 plated holes in columns of 12 and 4: GP15 to GP25, GP28, GP29, two GND and one CTRL_3V3. Not a purchased part. | GPIO pad request |
| 11 | Host | Change J5 to the 5-pin PM254-1-05-W-8.5 (C2897387), keeping pins 1 to 4 and marking pin 5 as not connected. Keep the front edge clear from J5 to X 27. | Dongle request |
| 12 | Controller | Add BZ1, CEM-1203(42) (C3812098), Q3 AO3400A (C20917), D9 1N4148WS (C60580), R43 1 kΩ and R44 10 kΩ, driven by U7 pin 18 (GP14). Move TP7, TP8, C26 and R34. | Buzzer request |
| 13 | Host and Controller | Connect J10.18 (GPIO24) to SWDIO and J10.22 (GPIO25) to SWCLK, in parallel with J11 | Debug link |
| 14 | Interfaces and Controller | Add U24, USB2514BI-AEZG-TR, and its 24 MHz crystal and support parts. J3 data goes to the hub, port 1 to U7.51 and U7.52 through 27 Ω, port 2 to U20. Ports 3 and 4 off. | USB hub |
| 15 | All | Replace the UNI-ROYAL resistors with Yageo RC0402FR-07, and J3 with USB4105-GF-A-060 | Sourcing rule |

The new resistors and capacitor use values already on the board. SM04B replaces BM04B, so the buzzer is the only new part type apart from the hub circuit. Three SM04B per board instead of two BM04B adds about NT$21 for five boards.

If these are applied, `check_review.py` must change too. Without the hub circuit the board has 106 footprints and 94 populated parts. Add the hub's parts once its circuit is drawn. The script also expects U7.51 and U7.52 to be unconnected, which will no longer be true. Its outline check must accept the notch, its GND group must drop J7.3, and the new sense, Qwiic, buzzer and GPIO nets need their own groups. The mechanical notes, signal map, state machine, cable schedule, parts list and cost notes also need updating, in both languages where paired.

## Connector footprints

J3, J4, J5 and J10 were compared with the manufacturers' drawings on 2026-12-24. All hole positions match, so none needs replacing on footprint grounds. Dimensions are in mm in each footprint's own frame. Full tables: [connector footprint check](https://claude.ai/artifact/JV39fm4SeX1RsLvNk77W53).

| Part | Finding | Proposed correction |
|---|---|---|
| J3 · [GCT USB4105](https://gct.co/files/drawings/usb4105.pdf) | The four DRC errors are two spots, each counted twice. Ground pad to guide hole is 0.1944 against the 0.25 rule. The footprint copies GCT's own layout. | In a project-local copy, shorten pads A1, B12, A12 and B1 from 1.15 to 1.07, centre y -3.720. Calculated gap 0.272. Keep the 0.65 holes and the 0.25 rule. |
| J4 · [Samtec USB-A-S-F-B-TH](https://suddendocs.samtec.com/prints/usb-a-s-x-x-th-x-mkt.pdf) | Signal drill 0.95 against 0.92. Body outline differs. | Drill 0.92. F.Fab front 13.11, flange -3.80 to 10.80, body -2.90 to 9.90, rear -0.99. Courtyard front 13.61, sides -4.30 to 11.30. |
| J5, the 4-pin part now replaced · [Kinghelm KH-2.54FH90-1X4P-H8.5](https://jlcpcb.com/partdetail/3278201-KH_2_54FH90_1X4P_H85/C2932680) | Drill 1.00 against 1.02. Body drawn 0.50 short. | Drill 1.02, pads stay 1.70. F.Fab y -1.52 to 9.14. Courtyard y -2.02 to 9.64. |
| J10 · [Kinghelm KH-2.54FH-2X20P-H8.5](https://jlcpcb.com/partdetail/24088874-KH_2_54FH_2X20P_H85/C22440842) | The 1.02 drill is correct. Body drawn 0.50 short and 0.08 wide. | F.Fab y -1.52 to 49.78, x -3.77 to 1.23. Courtyard y -2.02 to 50.28. |

- **Spacers at H1 and H2:** the longer J10 body leaves about 0.85 mm to a round 5 mm spacer and as little as 0.46 mm to a hex one, before tolerances. Use round spacers there or check the fit.
- **J4 face:** it will sit 0.145 mm beyond the board edge, not 0.025 mm as drawn.

Not verified:

- J10 contact depth, bottom-out depth and accepted pin size, and J5's accepted pin size and depth. Kinghelm does not dimension them.
- J3 solderability after the pad trim. Ask GCT or use a sample.
- Correction, 2026-12-28. Samtec labels 01 and 04. Reading the layout from the component side puts J4.1 at smaller Y (29.15 mm). Verify on a sample.
- DRC with the corrections. The gaps are calculated, and KiCad has not been rerun.
- Fit with real plugs and cables.

## Cost and sourcing

Prices and stock are from 2026-12-24. Details: [five-board cost recheck](https://claude.ai/artifact/En5T1bmgLeEHKfxEdXBL4c). It predates every change in this review, and remains an estimate until JLCPCB quotes a routed board.

- Five boards delivered with factory fixtures: about NT$9,501, against the original NT$9,000 ceiling. With one cradle and one cable set: about NT$11,150.
- Changes since then add about NT$1,090: hub NT$830, buzzer NT$320 and side-entry connectors NT$21, less about NT$80 for J3. That makes about **NT$10,600** for the boards, or about **NT$12,250** with one cradle and cables.
- **Budget, decided 2026-12-26:** the owner agreed to go above NT$9,000 and keep every feature. No new ceiling was given, so confirm the total against JLCPCB's quotation before ordering.
- Largest possible saving: about NT$1,772, if JLCPCB can fit J10, the only part on the back, without double-sided pricing or a fixture. Ask before routing.
- **R20 and J3** need different parts. See the sourcing rule above. TYPE-C-31-M-12 is cheaper than the GCT part but was dropped, because it was suggested only from JLCPCB.
- **J4** has only 87 available, with no in-stock alternative found.

## Still open

1. Which of the connector corrections to accept.
2. The cradle design.
