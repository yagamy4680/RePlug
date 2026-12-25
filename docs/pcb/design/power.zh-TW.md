[English](power.md)

# 電源分區與保護

~~~mermaid
flowchart TD
  P["Pi 4B · USB-C PSU"] --> H["J10 · 5 V"]
  P --> E["J10 · 3.3 V"]
  E --> ID["U9 · ID EEPROM"]
  H --> A["U4 · CTRL_3V3"]
  H --> C["K2 coil · Q2 and D8"]
  A --> M["U7 · RP2354A"]
  A --> I["U13 · INA226"]
  A --> S["U20 and U21"]
  M --> L["L1 · CORE_1V1"]
  P --> J["Pi USB 2.0 Type-A to J3 · USB_5V"]
  J --> T["U15 · TPS25221"]
  T --> R["K2 · contacts 4 and 5"]
  R --> B["RS2 · 20 mΩ"]
  B --> D["DUT_5V"]
  D --> O["J4 · USB-A"]
  D --> X["J8 · AUX"]
  D --> Y["R28 and D6 branch"]
  I -. "Kelvin" .-> B
  I -. "VBUS" .-> D
~~~

**P1 · DUT 單一供電路徑。** Pi 使用自己的 USB-C 電源。板上禁止直接跨接 J10 的 5 V 與 J3 VBUS。共地，外殼接地。負載只由 J3 供電，J4、J8 共用開關及分流器。接 Pico 2 時 J8 留空。J3 只接同一部 Pi，兩條 CC 分別以 5.1 kΩ 下拉，無 PD 或供電端功能。目標是已知的 Full Speed 實驗治具，未宣稱 USB 或 HAT 認證。

**P2 · 啟動順序。** U15 第 3 腳有 10 kΩ 下拉，Q2 的閘極也有下拉。K2 用非保持型 G6S-2F 5 V，1 腳接正電、12 腳由 Q2 拉低。D8 陰極接 PI_5V。只用 COM 4 到 NO 5，第 3 腳與另一組接點懸空。實測須確認線圈極性及裝了續流二極體後的釋放時間。控制器重置時兩個開關都回到關閉，突發掉電時無法保證軟體時序。

**P3 · 限流與量測。** R20 暫用 150 kΩ、1%，依 TI 曲線典型約 0.38 A，可能未達 500 mA 已動作。調整前要核對上下限、容差、線損和湧入電流。總負載以 USB 配置允許值、Pi 剩餘 USB 預算和實測板限值中的最低值為準。USB 2.0 完成配置前最多預算 100 mA，配置後也要得到允許才可到 500 mA。硬體過流保護無法執行列舉時的取電規範。

U13 位址 0x40，供電端接第 10 腳，DUT 端接第 9、8 腳。0.5 A 經過 20 mΩ 時壓降 10 mV、耗散 5 mW。從分流電阻焊盤獨立拉 Kelvin 線。電流每格 25 µA 時，CAL = 0.00512 / (0.000025 × 0.020) = 10240。估算 DUT 電流須扣除空載基線，光 R28 在 5 V 就消耗 5 mA。1 kΩ 洩放電阻讓理想電容從 5 V 降至 0.3 V 約需 2.81 RC。實際時間需帶載測量。GP26 透過兩顆 100 kΩ 和 100 nF 讀取 **J3**，無法判斷目標板 3.3 V 是否已消失。

**P4 · 控制器電源。** U4 從 PI_5V 產生 CTRL_3V3，須以最大實測電流驗證溫升。U7 使用封裝內 2 MiB Flash 與內建核心降壓。49、48、50、47、46 腳依序為 VIN、LX、FB、PGND 和濾波後的 AVDD。61 腳接地。C6 為輸入、C7 為輸出，C9 接在 R3 之後。依參考圖及捲帶確認 L1 點記端、錫膏與貼裝角度。C17 共用於 53、54 腳。佈線後須再檢查核心電源迴路、接地孔、晶體負載與去耦距離。

**P5 · 四層規劃。** 第一層為訊號與元件、第二層連續參考地、第三層配電與慢速訊號、第四層服務訊號及接地。取得工廠實際疊構後再算 90 Ω 差分尺寸。D2、D3 順線放置，避免分支、跨分割和接近 LX。實測回灌到 J3、放電及 UART、SWD 漏電。

[硬體指南](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) · [TPS25221 第 9.5、10 節](https://www.ti.com/lit/ds/symlink/tps25221.pdf) · [INA226](https://www.ti.com/lit/ds/symlink/ina226.pdf) · [G6S 第 6 頁](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g6s.pdf) · [AP2112](https://www.diodes.com/assets/Datasheets/AP2112.pdf)
