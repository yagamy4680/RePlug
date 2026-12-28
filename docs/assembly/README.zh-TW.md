[English](README.md)

# 直接接線與復原

[![B · 本版直接接線](../pcb/assembly/revC/wiring-b.svg)](../pcb/assembly/revC/wiring-b.svg)

## 線材與腳位

使用已裝排針及 DEBUG 座的 Pico 2、預壓端子線和對應的 SWD 轉接線。圖中的 Pico Probe 是已裝排針、執行 debugprobe 預設韌體的 Pico。不同 CMSIS-DAP 探針依訊號名稱核對。ST-LINK-V3 僅用於 STM32 目標板。

| From / 來源 | Pin or cable / 線材 | To / 目的 |
|---|---|---|
| Pi 4B | USB-C PSU | Pi power |
| Pi header | 1–40 ↔ 1–40 | J10 rear socket |
| Pi USB 2.0 A | A to C, USB 2.0 data | J3 |
| J4 | USB-A to Micro-B, 5 V + data | Pico 2 USB |
| J6.1 / J6.4 | GND / GND | Pico 3 / 8 |
| J6.2 | DUT_RX | Pico 2 (GP1 RX) |
| J6.3 | DUT_TX | Pico 1 (GP0 TX) |
| J7.1 | GND | Pico 13 |
| J7.2 | RUN_LOW | Pico 30 (RUN) |
| J7.3 | TARGET_3V3 | Pico 36 (3V3 OUT) |
| J7.4 | BOOT_LOW | B · NC, insulated / 懸空絕緣 · A · TP6 |
| Pi second USB-A | USB data | Pico Probe Micro-B |
| Probe 4 (GP2) / 3 / 5 (GP3) | SWCLK / GND / SWDIO | DUT DEBUG 1 / 2 / 3 |
| J5 optional | 1 NC, 2 RX, 3 TX, 4 GND, 5 NC | CP2102 TXD → 2, RXD ← 3, GND ↔ 4 |
| J9 optional | 1 GND, 2 SENS_3V3, 3 SDA, 4 SCL | 3.3 V sensor |
| J8 / J12 | AUX / GPIO | Leave open / 本版不用 |

斷電核對導通並標示線材兩端。J6、J7、J9 外殼相同，不可依線色供電。常見紅色第 2 線在 J6 是 RX，在 J7 是 RUN。淘汰舊版 J7.3 接地線，否則會短路 Pico 3V3。先穿 CSI 排線，裝 12 mm 隔柱，垂直插入 J10 並確認咬合，再鎖螺絲。插上 J3、J4、J6、J7，最後才裝選配轉接器。J7.4 獨立絕緣。探針只接 SWD 三線，UART 與供電懸空。若 SWD 回灌，釋放訊號或拔除探針。J7.3 鬆脫也會讀到低電位，斷電時須驗線。

## 主機設定與復原

1. 即使 U9 已燒錄，也要把必要 overlays 寫進 Pi 啟動用的 `config.txt`。啟用 GPIO2/3 的 I²C1 與 `dtoverlay=i2c6,pins_0_1`。勿同時啟用 `i2c_vc` 或 `i2c0`。UART3、UART5 停用硬體流控，GPIO14/15 留給 Linux console。實機核對 pin mux、匯流排編號及藍牙設定。
2. 由單一程式管理 U26（0x20）。**每次主機啟動**先清除 OLAT（0x0A ← 0x00），再寫 IODIR（0x00 ← 0xFC），讀回確認後才能開始。上電時 GP0/1 是輸入，R61/R62 下拉。Pi 重啟可能保留先前重置狀態，讀寫失敗須停測。GP0 高經 Q4、R63 拉低 Hub reset，GP1 高經 Q5 拉低 U7 RUN。變更一位時保留另一位。明確釋放後核對電源及枚舉。
3. U9 使用 0x50，J9 感測器不可使用 0x20 或 0x50。R10、R11 各 3.9 kΩ，核對模組並聯上拉、線容及上升時間。感測器卡住可能阻斷開機 EEPROM 讀取與兩路重置。停測並嘗試 I²C bus clear，無效時斷電拔除感測器。阻塞期間 U7 只能由 Pi SWD 復原，Hub 無獨立重置路徑。CSI 串流期間須反覆操作 U26 驗證共存。
4. Hub 枚舉前不開啟 J4。Port-off 與 `uhubctl` 無法切斷 J4，以 U7、U13、SENSE 為準。記錄 Hub 重置，該輪作廢，改走排針控制，重驗裝置身分並明確解除故障。針對這顆 Hub 停用 autosuspend，或驗證隔夜喚醒。
5. 用 SWD 燒錄及救援當機的 Pico。強制 BOOTSEL 已停用。使用 UF2 須韌體配合或人工按鍵。主機須在讀值安全後明確解除故障，另下指令才重新供電。詳見[狀態機](../pcb/design/sequence.zh-TW.md)。

## A · 未設計的替代方案

[治具圖](../pcb/assembly/revC/wiring-a.svg)預留兩條直通 SH 線、插座與 TP6 彈針。USB 與 DEBUG 須可插拔。本版不含治具。

[Pi overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [Probe firmware pins](https://github.com/raspberrypi/debugprobe/blob/master/include/board_pico_config.h) · [Keyed debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
