[English](signals.md)

# 訊號分配

[原理圖](../draft/revB/schematic.pdf) 的 Pi 端訊號以 Pi 收發方向命名。元件名稱後的點號接實體腳號。Pi 與 U7 各有自己的 GPIO 編號。

## Pi 4B 主機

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
| 14 | 18 | BEEP_PWM | R43 → Q3 → BZ1 |
| 15–25 | 19, 27–29, 31–37 | GP15–GP25 | J12.1–11 |
| 26 | 40 | VBUS_ADC | R29 / R30 / C24 |
| 27 | 41 | SENSE_ADC | R39 / R40 / C27 ← J7.3 |
| 28 / 29 | 42 / 43 | GP28 / GP29 | J12.13 / J12.14 |
| USB DM / DP | 51 / 52 | MCU_DM / MCU_DP | R45 / R46 ↔ U24.1 / U24.2 |
| SWCLK / SWDIO | 24 / 25 | SWCLK / SWDIO | J11.1 / J11.3 + J10.22 / J10.18 |
| RUN / QSPI_SS | 26 / 60 | CTRL_RUN / QSPI_CS | TP3 / R6 → TP4 |

U7 使用 I2C0 連接位址 0x40 的 INA226。FAULT_N 與 ALERT_N 都是開漏。通電前先設好故障中斷，切換為輸出前先寫好初值。OE 拉高即斷開，SEL 固定為低。3 腳對 7 腳，4 腳對 6 腳。U21 把 Pi TX 接至 DUT RX，DUT TX 接回 Pi RX。開關沒有電位轉換功能，仍要逐一量測各種供電順序下的漏電與回灌。

控制器位於集線器第 1 埠。首次燒錄或復原時，選用 [Pi GPIO SWD](../../openocd-gpio-swd.md) 或 J11 外接探針，避免同時驅動。接探針前確認 Pi GPIO24/25 為輸入且沒有其他驅動端。先關閉受測板再暫停 U7，因為暫停的處理器可能保持 GPIO 輸出。U7.55～59 為未用的 Flash 接腳。TP2、TP5、TP8 接地，TP7 是 DUT_5V，TP6 位於 Pico 2。

## 連接埠檢查

- J3 A6/B6 經 D2 到 U24.31 為 D+，A7/B7 到 U24.30 為 D−。P1 兩線各串 27 Ω 接 U7。P2 的 D+ 走 U24.4 → U20.3 → U20.7 → D3 → J4.3，D− 走 U24.3 → U20.4 → U20.6 → D3 → J4.2。D2 接 USB_5V，D3 接 DUT_5V。兩個 CC 腳各有 Rd，須測正反插。
- Pi 4 使用 `dtoverlay=i2c6,pins_22_23` 在 GPIO22/23 開啟 I2C6。核對裝置樹與感測器上拉。ID 匯流排不外接感測器。插串列轉接板前檢查 J5.1、J5.5 空接。
- J6 依序為 GND、DUT_RX、DUT_TX、GND。J7 為 GND、RUN_LOW、TARGET_3V3、BOOT_LOW。J9 為 GND、PI_3V3、QWIIC_SDA、QWIIC_SCL。不可把 UART 線直接插入 Qwiic。請依[線材表](../../assembly/README.md)檢查。
- J12 的第 12、15 孔為地，第 16 孔為 CTRL_3V3。不可外加電源或負載。腳名印在背面，出貨不裝排針。
- U22、U23 的集極只能拉低。假設 LED 順向壓降 1.2 V，3.3 V 搭配 330 Ω 約 6.4 mA。驗證 GPIO 驅動、CTR、飽和壓降、釋放與不同線長的開機可靠度。外部控制共地，無法提供高有效 BOOT0。

[Pi overlay reference](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [3-pin debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [CAT24C32](https://www.onsemi.com/download/data-sheet/pdf/cat24c32-d.pdf) · [RP2350](https://www.raspberrypi.com/products/rp2350/) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
