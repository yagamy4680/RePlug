[English](architecture.md)

# Draft C · 電源、復原與控制權

[B review](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8080668405) · [C1–C4](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134249733) · [A4 superseded](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134596129)

兩則業主裁定優先於獨立審查建議。直接接線 B 取代先前的治具要求。兩路重置改走 ID 匯流排，即使 U7 卡住並拉低 HOST_SCL，Pi 仍有機會重置 U7。

~~~mermaid
flowchart TD
  P["Pi 4B"] -->|USB to J3| H["U24 hub"]
  H -->|P1| M["U7 RP2354A"]
  H -->|P2 via U20| D["J4 · Pico 2"]
  P -->|USB| T["Pico Probe"]
  T -->|SWD| D
  P <-->|I2C1 / UART3 / SWD| M
  P <-->|UART5 via U21| A["J6 · target UART"]
  M -->|GP6 / GP7| W["U15 + K2"]
  V["J3 VBUS"] --> W
  W -->|RS2| D
  M <-->|J7| S["RUN + SENSE"]
  P -->|I2C6 · GPIO0/1| I["ID_SD / ID_SC"]
  I --> X["U26 · 0x20"]
  I --> E["U9 · 0x50"]
  I --> J["J9 sensor"]
  X -->|Q4 + R63| H
  X -->|Q5| M
~~~

| 決定 | 實作 |
|---|---|
| B1 | U7 獨占 U15 與 K2。J4、J8 共用 DUT_5V。Pi 經 U26 重置元件。PRTPWR 與 OCS 不參與電源控制。 |
| B2 | 保留 65 × 55 mm 板框、缺口及邊緣接頭位置。J6、J7 各自維持四腳。 |
| B3 | 看門狗及欠壓重置均鎖定 Fault。斷電證據要求兩次通過校準的驗線讀值，兩電源持續低電位至少 500 ms。 |
| C1 | 移除 J11。Pi GPIO24/25 接 U7 SWD。TP9/TP10 靠近 TP3。撤回 RB-14 的串聯電阻建議。 |
| C2 | J9 與 U9、U26 共用 GPIO0/1。板上僅留 R10/R11 上拉。GPIO22/23 未接。F1 僅保護供電。 |
| C3 | U26 GP0 驅動 Q4 閘極，GP1 驅動 Q5。R63 位於 Hub 重置汲極路徑。兩個閘極預設下拉。 |
| C4 | 右側 J12 單排 13 孔，不含電源與地。以 TP5 為接地參考。 |
| A4 | C 版不設計、不購買治具。使用 Pico Probe 救援 DUT。J7.4 絕緣並停用強制 BOOTSEL。 |

刻意共用 Pi ID 腳位，無法宣稱 HAT 相容。故障感測器可阻斷兩路重置與 EEPROM 辨識。保留本機啟動設定並依[復原程序](../../assembly/README.zh-TW.md)操作。Hub 宣告的電源功能無法實際控制 J4，須由 U7 回報 DUT 狀態。

[審查與交接](handoff.zh-TW.md) · [接腳](signals.zh-TW.md) · [電源](power.zh-TW.md) · [狀態機](sequence.zh-TW.md) · [機構](mechanical.zh-TW.md)
