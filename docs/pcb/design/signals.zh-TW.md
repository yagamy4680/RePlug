[English](signals.md)

# 訊號分配

[原理圖](../draft/revA/schematic.pdf) 的 Pi 端訊號以 Pi 收發方向命名。元件名稱後的點號接實體腳號。Pi 與 U7 各有自己的 GPIO 編號。

## Pi 4B 主機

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

UART3、UART5 都不啟用 RTS/CTS。UART5 的流量控制會占用 GPIO14/15，這兩腳須保留給 Linux console。確認藍牙、序列埠與實際裝置樹，避免假設 Linux 裝置名稱。J5 是無供電的 3.3 V 邏輯介面。沿用 Pi I²C1 上拉，控制器目標位址暫定 0x2A。U9 位址 0x50，使用獨立 ID 匯流排，寫入保護上拉至 Pi 3.3 V，由 TP1 控制寫入。此匯流排不可接 U13。

## RP2354A 控制器

| U7 GPIO | QFN | Net | 連接端 |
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

U7 使用 I2C0 連接位址 0x40 的 INA226。FAULT_N 與 ALERT_N 都是開漏。通電前先設好故障中斷，切換為輸出前先寫好初值。OE 拉高即斷開，SEL 固定為低。3 腳對 7 腳，4 腳對 6 腳。U21 把 Pi TX 接至 DUT RX，DUT TX 接回 Pi RX。開關沒有電位轉換功能，仍要逐一量測各種供電順序下的漏電與回灌。

U7 的 USB 51、52 腳及不用的 Flash 匯流排接腳懸空。由 J11 燒錄，控制器由本板供電。TP2、TP5、TP8 是地，TP7 是 DUT_5V。本文件的 TP6 只屬於 **Pico 2**。

## 連接埠檢查

- D+ 由 J3 A6/B6 經 U20.3、U20.7 到 J4.3。D− 由 A7/B7 經 U20.4、U20.6 到 J4.2。D2 接 USB_5V，D3 接 DUT_5V。兩個 CC 腳各有 Rd，須測正插及反插。
- J6 依序為地、DUT_RX、DUT_TX、地。J7 為地、RUN_LOW、地、BOOT_LOW。插錯可能讓輸出腳直接接地，無人值守前需防呆轉接座或不同外殼。
- U22、U23 的集極只能拉低。假設 LED 順向壓降 1.2 V，3.3 V 搭配 330 Ω 約 6.4 mA。驗證 GPIO 驅動、CTR、飽和壓降、釋放與不同線長的開機可靠度。外部控制共地，無法提供高有效 BOOT0。

[Pi overlay reference](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [3-pin debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [CAT24C32](https://www.onsemi.com/download/data-sheet/pdf/cat24c32-d.pdf) · [RP2350](https://www.raspberrypi.com/products/rp2350/) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
