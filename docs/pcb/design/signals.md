[繁體中文](signals.zh-TW.md)

# Signal ownership

The [schematic](../draft/revA/schematic.pdf) names each link from the transmitting endpoint's perspective on the Pi side. Pin numbers after a period are physical terminal numbers. The same GPIO number on the Pi and U7 refers to different silicon.

## Pi 4B host

| Pi BCM | J10 | Net | RePlug |
|---|---|---|---|
| 2 / 3 | 3 / 5 | HOST_SDA / HOST_SCL | U7 GP2 / GP3, I2C1 |
| 4 / 5 | 7 / 29 | PI_TX3 / PI_RX3 | U7 GP1 RX / GP0 TX, UART0 |
| 12 / 13 | 32 / 33 | PI_TX5 / PI_RX5 | U21.3 / U21.4 → U21.7 / U21.6 → J6.2 / J6.3 |
| 14 / 15 | 8 / 10 | PI_TX0 / PI_RX0 | J5.3 / J5.2 |
| 0 / 1 | 27 / 28 | ID_SD / ID_SC | U9.5 / U9.6 |
| 5 V | 2 / 4 | PI_5V | U4.1, U4.3, K2.1, D8.1, D4 + R13 |
| 3.3 V | 1 / 17 | PI_3V3 | U9.8, R10, R11, R12, C1 |
| GND | 6, 9, 14, 20, 25, 30, 34, 39 | GND | GND |

Enable UART3 and UART5 with no RTS/CTS. UART5 flow control would occupy GPIO14/15. Keep those pins for the Linux console, verify the Bluetooth and serial configuration, and resolve serial device names from the running device tree. J5 is a 3.3 V logic interface with no supply. Use Pi I²C1 pull-ups. Set the controller target to 0x2A provisionally. U9 at 0x50 has its own ID bus, a 3.3 V write-protect pull-up and TP1 for controlled programming. Never put U13 on that bus.

## RP2354A controller

| U7 GPIO | QFN | Net | Endpoint |
|---|---|---|---|
| 4 / 5 | 7 / 8 | MON_SDA / MON_SCL | U13.4 / U13.5 |
| 6 | 9 | PWR_EN | U15.3 |
| 7 | 10 | K2_EN | R23 → Q2.1 |
| 8 / 9 | 12 / 13 | FAULT_N / ALERT_N | U15.4 / U13.3 |
| 10 / 11 | 14 / 15 | USB_OE_N / UART_OE_N | U20.10 / U21.10 |
| 12 / 13 | 16 / 17 | RUN_REQ / BOOT_REQ | R35 → U22 / R37 → U23 |
| 26 | 40 | VBUS_ADC | R29 / R30 / C24 |
| SWCLK / SWDIO | 24 / 25 | SWCLK / SWDIO | J11.1 / J11.3 |
| RUN / QSPI_SS | 26 / 60 | CTRL_RUN / QSPI_CS | TP3 / R6 → TP4 |

U7 uses I2C0 for the INA226 at 0x40. FAULT_N and ALERT_N are open drain. Arm the fault interrupt before enabling power. Initialise output latches before changing pin directions. Pull the OE pins high to disconnect. SEL stays low. Pin 3 routes to 7, and 4 to 6. U21 carries Pi TX to the DUT RX and DUT TX to Pi RX. The switches provide neither level shifting nor guaranteed immunity to phantom power. Measure leakage in all supply orders.

U7 USB pins 51 and 52 remain open. Also leave unused flash bus pins open. Use J11 for firmware and a target-powered probe interface. TP2, TP5 and TP8 are ground. TP7 is DUT_5V. The name TP6 in these documents belongs only to the **Pico 2**.

## Port checks

- J3 A6/B6 → U20.3 → U20.7 → J4.3 is D+. A7/B7 → U20.4 → U20.6 → J4.2 is D−. D2 references USB_5V, D3 references DUT_5V. Both CC pins have independent Rd. Check both plug orientations.
- J6 is ground, DUT_RX, DUT_TX, ground. J7 is ground, RUN_LOW, ground, BOOT_LOW. Wrong mating can ground a driving output. Require a keyed adapter or distinct housings before unattended use.
- U22 and U23 collector outputs only pull low. For each 330 Ω resistor, a nominal 1.2 V emitter LED drop gives about 6.4 mA at 3.3 V. Verify GPIO drive, CTR, VCE(sat), release and target boot at both cable lengths. External controls share ground. The design cannot drive a high-active BOOT0 input.

[Pi overlay reference](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [3-pin debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [CAT24C32](https://www.onsemi.com/download/data-sheet/pdf/cat24c32-d.pdf) · [RP2350](https://www.raspberrypi.com/products/rp2350/) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
