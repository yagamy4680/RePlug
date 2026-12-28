[繁體中文](signals.zh-TW.md)

# Signal ownership and service pads

[Pi 4B · J10](../draft/revC/rpi4-40p-pinout.csv) · [RP2354A · U7](../draft/revC/rp2354a-pinout.csv) · [MCP23008 · U26](../draft/revC/mcp23008-pinout.csv) · [KiCad](../draft/revC/schematic.pdf)

| J10 | BCM | Net | Endpoint / 對端 |
|---|---|---|---|
| 3, 5 | 2, 3 | HOST_SDA, HOST_SCL | I²C1 ↔ U7.4, U7.5 · 0x2A |
| 7, 29 | 4, 5 | PI_TX3, PI_RX3 | UART3 → U7.3 RX, ← U7.2 TX |
| 8, 10 | 14, 15 | PI_TX0, PI_RX0 | UART0 → J5.3, ← J5.2 |
| 32, 33 | 12, 13 | PI_TX5, PI_RX5 | U21.3→7 → J6.2, U21.4←6 ← J6.3 |
| 18, 22 | 24, 25 | SWDIO, SWCLK | U7.25 + TP9, U7.24 + TP10 |
| 27, 28 | 0, 1 | ID_SD, ID_SC | I²C6 ↔ U9.5/6, U26.20/19, J9.3/4 |
| 15, 16 | 22, 23 | NC | — |

| Pad / 焊盤 | Signal / 訊號 |
|---|---|
| TP1 / TP2 | ID_WP / GND |
| TP3 / TP4 / TP5 | CTRL_RUN / CTRL_BOOT via R6 / GND |
| TP7 / TP8 | DUT_5V / GND |
| TP9 / TP10 | SWDIO / SWCLK |
| TP11 / TP12 / TP13 / TP14 / TP15 | HUB_3V3 / CORE_1V1 / USB_5V / LIMITED / HUB_RST_N |
| J12.1–11 / 12 / 13 | GP15–25 / GP28 / GP29 |

Numbers after a period identify physical pins. U7.5 and J10.5 are open drain. A stalled U7 may stretch the clock. Keep U26 on the separate bus and reserve 0x20 and 0x50 there. U13 at 0x40 is local to U7 I²C0. J12 is unprotected, with TP5 for ground. U7 pads 55–59 are externally open flash pins.

TP6 belongs to the Pico 2 underside. J7.4 is open in B. Do not attach a probe to TP9/10 while the Pi drives these nets. See [cabling](../../assembly/README.md) and [Pi SWD](../../openocd-gpio-swd.md).
