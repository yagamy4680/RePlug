# Bench assembly · Pico 2 example

This is a dry-fit and acceptance plan for a future assembled build. Rev A cannot be powered as drawn because the PCB is unrouted.

![Pi 4B, RePlug and Pico 2 cabling](../pcb/assembly/pico2-wiring.jpg)

## Identify the host connections

With the Pi 4B component side up and the 40-pin row at the top, RJ45 occupies the **upper right**, beside that row. The blue USB 3.0 pair is in the middle. The black USB 2.0 pair is nearest the bottom edge with the Pi USB-C power connector. Use the upper socket of the black pair in this example. [View the open sockets](../pcb/assembly/README.md#pi-4b-port-order).

## Parts outside the PCBA

Use a Pi 4B with its own power adapter, four 12 mm M2.5 spacers and small heads, a factory-headered Pico 2, two short USB **data** cables, two pre-crimped JST-SH harnesses and a professionally assembled or ready-made fixture. The target cradle must receive the existing header pins, route the two signal harnesses and make a spring contact to the underside of TP6. Its shape in the render is a concept. A compatible fixture has not been sourced or designed for manufacture. Do not plan on soldering a wire to TP6.

All RePlug soldering, including the rear socket, edge shells, console socket and AUX header, is assigned to JLCPCB. Do not accept a partially populated build to recover budget. The user should only fasten hardware, plug in cables and program the controller.

## Dry fit with all power disconnected

1. Check J10 orientation against the Pi pin 1 mark. Verify that the two header rows are aligned over all 40 positions. Install the spacers and lower the board vertically. Stop at any tilt or hard stop.
2. Verify 12 mm at all corners before tightening. Check the back of the RJ45 shell against the 65 mm board edge first. Check the nearby PoE pins against the underside below TP1 and TP2. Inspect both USB stacks, header engagement, cooling, protruding tails and ribbons. Use the [dimension sheet](../pcb/assembly/placement.svg).
3. Try the two left USB plugs together and in both USB-C orientations. With the upstream USB loop in place, plug and unplug an Ethernet lead. Keep its latch accessible and avoid pulling on J3. Fit the console plug above the Pi supply lead. Confirm finger access with J6, J7 and optional J11 fitted.
4. Confirm each unpowered harness end to end by pin number. The red and violet plugs fit each other's receptacles. A swap can short the Pico TX output to ground. Require a keyed fixture or a connector change before unattended use.

## Cable schedule

| Render | Link | Pin mapping and purpose |
|---|---|---|
| Dark grey | External PSU → Pi USB-C | The only Pi power input. The drawing truncates the lead. |
| Cyan | Pi black USB 2.0 Type-A → J3 USB-C | Upstream data and switched-path input. Start with a flexible 0.5 m lead routed around the back. |
| Amber | J4 USB-A → Pico 2 Micro-B | Switched data and DUT power. Trial length 0.20–0.25 m. Keep J8 open. |
| Violet | J6 → cradle | 1 GND → Pico pin 3, 2 DUT_RX → pin 2 GP1, 3 DUT_TX ← pin 1 GP0, 4 GND → pin 8. |
| Red | J7 → cradle | 1 GND → Pico pin 13, 2 RUN → pin 30, 3 GND → pin 28, 4 BOOT → TP6 underside spring contact. Keep the probe lead and return together and as short as possible. |
| Optional | J5 → 3.3 V USB UART | 1 open, 2 Pi RX ← adapter TX, 3 Pi TX → adapter RX, 4 ground. No 5 V logic or adapter supply. |
| Optional | J11 → controller probe | 1 SWCLK, 2 GND, 3 SWDIO. RePlug powers U7. This connection does not program the Pico 2. |

Lengths are starting points for a physical trial. The USB-C input must come from the same Pi. Neither SH connector is Qwiic. Use a continuity-checked harness with keyed ends or unmistakable labels. Never infer pin 1 from wire colour.

## Acceptance after a routed build

Test each of the five units. With the stack disconnected, check for shorts and use a fixture that can isolate each J10 contact. Common rails can mask open pins. On a current-limited setup, prove default OFF, program U7 via SWD, verify the ID EEPROM on its own bus, and exercise the DUT output first with a dummy load. Confirm the trip current, relay sequence, reset and missing-host responses. Scope DUT_5V and Pico 3V3 together before claiming a full cycle. Then prove Full Speed enumeration, UART loopback, BOOTSEL, UF2 recovery and repeated normal boots with the TP6 probe attached and removed.

[State machine](../pcb/design/sequence.md) · [Schematic review](../pcb/draft/revA/README.md) · [Pico 2 reference](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
