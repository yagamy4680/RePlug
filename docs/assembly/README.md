# Bench assembly · Draft B with Pico 2

This plan is for dry fitting and a future routed build. The review PCB has no traces. **J7.3 now senses Pico pin 36. Retire the Draft A harness that grounded this position.**

![Proposed Pi, RePlug and shared cradle](../pcb/assembly/revB/pico2-wiring.jpg)

## One shared cradle

Use a Pico 2 with factory-fitted headers. The cradle must accept its pins and reach underside TP6 with a spring probe. Commission one assembled holder with prewired or crimped probe contacts and two labelled JST-SH harnesses. Use it on each of the five RePlug boards in turn. The [concept](../review-revA-cradle.png) still needs an actual socket and a tolerance check. The initial TP6 estimate is 7.9 mm from the pin 1 edge and 13.3 mm from the USB end. Confirm the underside orientation, actual coordinates, travel and contact force on a physical board before making a fixture.

JLCPCB must procure and fit every RePlug board component, including rear J10, shells and through-hole parts. A partially assembled board or a loose TP6 wire would defeat the no-solder requirement. No fixture supplier has been qualified.

## Dry fit with all power disconnected

1. Use the [1:1 outline](../pcb/draft/revB/fit-1to1.pdf). Set actual size and verify the 50 mm ruler. Fit the Pi camera ribbon and close its latch first. Fit four round M2.5 spacers, 12 mm tall with 5 mm outside diameter and small screw heads. Pitch is 58 × 49 mm. Use an open bench without a fan.
2. Align J10 pin 1 and both rows, slide the slot over the ribbon and lower the board vertically. Stop at any resistance. Confirm 12 mm separation at each corner without preload. Check PoE pins under H2, heatsink, socket contact depth and tails. Inspect the [right-hand ports](../pcb/assembly/README.md#pi-4b-port-order). RJ45 sits closest to the header.
3. Insert J3 and J4 together. Test both USB-C orientations. Check access to the Ethernet latch, SD card, Pi power, micro-HDMI, J5 and the three front harnesses. Inspect the ribbon stiffener, plug latches, buzzer, mounting heads and J8. Confirm no cable takes the weight of the cradle or puts side load on J10.

## Cable schedule

**J6, J7 and J9 accept the same four-contact plug.** Label each end by connector and function. Check continuity and pin 1 before connecting power. J9 can supply Pi 3.3 V with the DUT off. Swapping plugs can drive a control pin, backfeed a rail or short a signal. Only J9 supports Qwiic.

| Link | Endpoint map and review |
|---|---|
| Dark grey · PSU → Pi USB-C | Sole Pi power input. Lead truncated in the drawing. |
| Cyan · Pi black USB 2.0 upper Type-A → J3 USB-C | Data and upstream VBUS from the same Pi as J10. Try 0.5 m around the back. |
| Amber · J4 USB-A → Pico 2 Micro-B | Data and measured power. Try 0.20–0.25 m. Leave J8 open. |
| Violet · J6 UART → cradle | 1 GND → Pico 3, 2 DUT_RX → Pico 2 (GP1), 3 DUT_TX ← Pico 1 (GP0), 4 GND → Pico 8. |
| Red · J7 control → cradle | 1 GND → Pico 13, 2 RUN_LOW → Pico 30, 3 TARGET_3V3 ← Pico 36, 4 BOOT_LOW → TP6. Keep the probe lead and return short. |
| J5 · CP2102 option | Verify 3.3 V logic. Match 1 NC to 3V3, 2 Pi RX to TXD, 3 Pi TX to RXD, 4 GND to GND, 5 NC to 5V. Check actual module orientation. |
| J9 · optional sensor | 1 GND, 2 PI_3V3, 3 SDA, 4 SCL. Check pull-ups on the sensor board. |
| J11 · optional U7 probe | 1 SWCLK, 2 GND, 3 SWDIO. Use either the Pi GPIO25/24 driver or J11. Put the other driver in high impedance. Halt U7 only with the DUT off. |

## Acceptance after a routed build

Test each unit. Check for shorts and test each J10 contact independently. Common rails can mask open pins. Prove default off with current limiting. Program U7 via SWD, check the ID EEPROM, then test U15, K2, trip current and reset with a dummy load. Verify hub ports 1 and 2, fault isolation and host loss. J4 can stay powered when the host disables its USB port.

Scope DUT_5V and Pico 3V3 together. Compare the traces to U13 and GP27 during discharge and restart. Test UART backfeed, a missing probe, an open sense wire and a stuck target. Prove BOOTSEL, UF2 recovery and repeated boots with the TP6 contact attached and removed. Record firmware identity, failures and recovery attempts.

[State sequence](../pcb/design/sequence.md) · [Review guide](../pcb/draft/revB/README.md) · [Pico 2 reference](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
