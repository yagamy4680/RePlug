[繁體中文](signals.zh-TW.md)

# Signal ownership

The [schematic](../draft/revB/schematic.pdf) names each link from the transmitting endpoint's perspective on the Pi side. Pin numbers after a period are physical terminal numbers. The same GPIO number on the Pi and U7 refers to different silicon.

## Pi 4B host

| Pi BCM | J10 | Net | RePlug |
|---|---|---|---|
| 2 / 3 | 3 / 5 | HOST_SDA / HOST_SCL | U7 GP2 / GP3, I2C1 |
| 4 / 5 | 7 / 29 | PI_TX3 / PI_RX3 | U7 GP1 RX / GP0 TX, UART0 |
| 12 / 13 | 32 / 33 | PI_TX5 / PI_RX5 | U21.3 / U21.4 → U21.7 / U21.6 → J6.2 / J6.3 |
| 14 / 15 | 8 / 10 | PI_TX0 / PI_RX0 | J5.3 / J5.2 |
| 0 / 1 | 27 / 28 | ID_SD / ID_SC | U9.5 / U9.6 |
| 22 / 23 | 15 / 16 | QWIIC_SDA / QWIIC_SCL | J9.3 / J9.4, I2C6 |
| 24 / 25 | 18 / 22 | SWDIO / SWCLK | U7.25 / U7.24, J11.3 / J11.1 |
| 5 V | 2 / 4 | PI_5V | U4.1, U4.3, K2.1, D8.1, D4 + R13, U25.1/3, R59 |
| 3.3 V | 1 / 17 | PI_3V3 | U9.8, R10, R11, R12, C1, J9.2, R41, R42 |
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
| 14 | 18 | BEEP_PWM | R43 → Q3 → BZ1 |
| 15–25 | 19, 27–29, 31–37 | GP15–GP25 | J12.1–11 |
| 26 | 40 | VBUS_ADC | R29 / R30 / C24 |
| 27 | 41 | SENSE_ADC | R39 / R40 / C27 ← J7.3 |
| 28 / 29 | 42 / 43 | GP28 / GP29 | J12.13 / J12.14 |
| USB DM / DP | 51 / 52 | MCU_DM / MCU_DP | R45 / R46 ↔ U24.1 / U24.2 |
| SWCLK / SWDIO | 24 / 25 | SWCLK / SWDIO | J11.1 / J11.3 + J10.22 / J10.18 |
| RUN / QSPI_SS | 26 / 60 | CTRL_RUN / QSPI_CS | TP3 / R6 → TP4 |

U7 uses I2C0 for the INA226 at 0x40. FAULT_N and ALERT_N are open drain. Arm the fault interrupt before enabling power. Initialise output latches before changing pin directions. Pull the OE pins high to disconnect. SEL stays low. Pin 3 routes to 7, and 4 to 6. U21 carries Pi TX to the DUT RX and DUT TX to Pi RX. The switches provide neither level shifting nor guaranteed immunity to phantom power. Measure leakage in all supply orders.

The controller is on hub port 1. For first programming or recovery, use [Pi GPIO SWD](../../openocd-gpio-swd.md) or an external probe on J11, never both. Verify that Pi GPIO24/25 are inputs with no competing driver before using the probe. Halt U7 only with the DUT off. A halted processor can keep GPIO outputs asserted. U7.55–59 are unused flash pins. TP2, TP5 and TP8 are ground, TP7 is DUT_5V. TP6 is on the Pico 2.

## Port checks

- Follow D+ from J3 A6/B6 via D2 to U24.31 and D− from A7/B7 to U24.30. P1 reaches U7 via 27 Ω each. P2 D+ uses U24.4 → U20.3 → U20.7 → D3 → J4.3. D− uses U24.3 → U20.4 → U20.6 → D3 → J4.2. D2 references USB_5V and D3 DUT_5V. Both CC pins have independent Rd. Test both orientations.
- Enable Pi I2C6 on GPIO22/23 with the Pi 4 overlay `dtoverlay=i2c6,pins_22_23`. Confirm the device tree and sensor pull-ups. Keep the ID bus free of sensors. Check J5.1 and J5.5 are open before mating a serial dongle.
- J6 is GND, DUT_RX, DUT_TX, GND. J7 is GND, RUN_LOW, TARGET_3V3, BOOT_LOW. J9 is GND, PI_3V3, QWIIC_SDA, QWIIC_SCL. Do not use a pin-for-pin UART-to-Qwiic adapter. Follow the [harness table](../../assembly/README.md).
- J12 pads 12 and 15 are GND. Pad 16 is CTRL_3V3. Keep it free of loads or external power. The pad names are printed on the back. J12 has no header on the order.
- U22 and U23 collector outputs only pull low. For each 330 Ω resistor, a nominal 1.2 V emitter LED drop gives about 6.4 mA at 3.3 V. Verify GPIO drive, CTR, VCE(sat), release and target boot at both cable lengths. External controls share ground. The design cannot drive a high-active BOOT0 input.

[Pi overlay reference](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [3-pin debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [CAT24C32](https://www.onsemi.com/download/data-sheet/pdf/cat24c32-d.pdf) · [RP2350](https://www.raspberrypi.com/products/rp2350/) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
