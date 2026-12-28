[English](power.md)

# 電源分區與保護

~~~mermaid
flowchart TD
  P["Pi 4B · USB-C PSU"] --> H["J10 · 5 V"]
  P --> E["J10 · 3.3 V"]
  E --> ID["U9 · ID EEPROM"]
  E --> U26["U26 · MCP23008"]
  E --> F["F1 · 100 mA hold"] --> J9["J9 · Qwiic"]
  H --> U25["U25 · HUB_3V3"]
  U25 --> U24["U24 · USB2514Bi"]
  H --> BZ["R59 → BZ1 → Q3"]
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

**P1 · DUT 單一供電路徑。** Pi 使用自己的 USB-C 電源。板上禁止直接跨接 J10 的 5 V 與 J3 VBUS。共地，外殼接地。負載只由 J3 供電，J4、J8 共用開關及分流器。接 Pico 2 時 J8 留空。J3 只接同一部 Pi，兩條 CC 分別以 5.1 kΩ 下拉，無 PD 或供電端功能。集線器上游可達 High Speed（480 Mbit/s），兩個預定裝置使用 Full Speed（12 Mbit/s）。未宣稱 USB 或 HAT 認證。

**P2 · 啟動順序。** U15 第 3 腳有 10 kΩ 下拉，Q2 的閘極也有下拉。K2 用非保持型 G6S-2F 5 V，1 腳接正電、12 腳由 Q2 拉低。D8 陰極接 PI_5V。只用 COM 4 到 NO 5，第 3 腳與另一組接點懸空。實測須確認線圈極性及裝了續流二極體後的釋放時間。控制器重置時兩個開關都回到關閉，突發掉電時無法保證軟體時序。

**P3 · 限流與量測。** R20 維持 150 kΩ。審查依 TI 公式估算跳脫約 321–408 mA，典型 366 mA，仍須逐板驗證。控制器上限 300 mA，含 J8 與板上負載。主機須另外限制 USB 配置前的 100 mA 預算，始終以實際授權、Pi 可用額度和板上限值的最低值為準。僅靠 U15 或模型無法執行枚舉政策。

U13 位址 0x40，供電端接第 10 腳，DUT 端接第 9、8 腳。0.5 A 經過 20 mΩ 時壓降 10 mV、耗散 5 mW。從分流電阻焊盤獨立拉 Kelvin 線。電流每格 25 µA 時，CAL = 0.00512 / (0.000025 × 0.020) = 10240。估算 DUT 電流須扣除空載基線，光 R28 在 5 V 就消耗 5 mA。1 kΩ 洩放電阻讓理想電容從 5 V 降至 0.3 V 約需 2.81 RC。實際時間需帶載測量。GP26 透過兩顆 10 kΩ 和 100 nF 讀取 **J3**，無法判斷目標板 3.3 V 是否已消失。

**P4 · 控制器電源。** U4 從 PI_5V 產生 CTRL_3V3，須以最大實測電流驗證溫升。U7 使用封裝內 2 MiB Flash 與內建核心降壓。49、48、50、47、46 腳依序為 VIN、LX、FB、PGND 和濾波後的 AVDD。61 腳接地。C6 為輸入、C7 為輸出，C9 接在 R3 之後。依參考圖及捲帶確認 L1 點記端、錫膏與貼裝角度。C17 共用於 53、54 腳。佈線後須再檢查核心電源迴路、接地孔、晶體負載與去耦距離。 L1 第 1 腳圓點端接 CORE_1V1，第 2 腳接 LX。C19 為 4.7 µF，靠近 U7.23。C9 獨立接地孔留待佈線。

**P5 · 四層規劃。** 第一層為訊號與元件、第二層除電感及 LX 禁銅區外為連續參考地、第三層配電與慢速訊號、第四層服務訊號及接地。取得工廠實際疊構後再算 90 Ω 差分尺寸。D2、D3 順線放置，避免分支、跨分割和接近 LX。實測回灌到 J3、放電及 UART、SWD 漏電。

[硬體指南](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) · [TPS25221 第 9.5、10 節](https://www.ti.com/lit/ds/symlink/tps25221.pdf) · [INA226](https://www.ti.com/lit/ds/symlink/ina226.pdf) · [G6S 第 6 頁](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g6s.pdf) · [AP2112](https://www.diodes.com/assets/Datasheets/AP2112.pdf)

## Draft C · 集線器與電壓偵測

U25 是由 J10 供電的第二顆 AP2112K。Microchip 列出 USB2514Bi 在高速主機設定完成後，單埠基準最大電流 85 mA，第二個活動埠再加 25 mA。按 110 mA 估算，5.0 V 時穩壓器耗散約 0.187 W，5.25 V 時約 0.215 W。若共用 U4，控制器旁就要額外承擔這些熱量，因此本版分開供電。無風扇疊板時須持續傳輸並量測兩顆穩壓器溫升。另查電容直流偏壓、Pi、相機、感測器、K2、BZ1 和其他 USB 負載。110 mA 僅計集線器 IC。

| 項目 | 初版值與驗證 |
|---|---|
| VBUS 與重置 | R48/R49 為 U24.27 專用的兩顆 100 kΩ 分壓。依檢查表圖 7-1，RESET_N 採 R50/C39，10 kΩ 與 1 µF。量測電源上升、快速重啟，確認供電穩定後維持低至少 1 µs。若不足，改用重置監控 IC。 |
| 設定腳 | R51/R52 各以 100 kΩ 下拉 CFG0/1。依檢查表第 8 節，R53 以 10 kΩ 上拉 NR0，R54 以 100 kΩ 下拉 NR1。NR1:0 = 01 代表 P1 固定。須比對資料表通用的 47～100 kΩ 建議。R55～R58 依 DS00001692E 在 P3/P4 每條線各用 10 kΩ 上拉。硬體檢查表也允許停用埠直接接 3.3 V，本版保留電阻方便逐線檢查。PRTPWR 空接，OCS 使用內部上拉。 |
| 時脈 | Y3 為 24 MHz，CL = 18 pF。暫估每側引腳與走線寄生 9 pF，C28/C29 各用 27 pF，實測起振及頻偏。R47 為 12 kΩ、1% 接地。 |
| 旁路 | 六個電源腳用 C30～35，另共用 C36 的 1 µF。C37/C38 為獨立的 CRFILT、PLLFILT 各 100 nF。第 11 腳和裸焊盤 37 接地。 |
| 蜂鳴器 | Q3 以 2048 Hz、暫定 50% 工作比短鳴。PI_5V 可能超過蜂鳴器的 5 V 工作上限。R59 採 1206 的 18 Ω 限流，D9 箝位。定案前量測線圈兩端波形、溫升與音量。 |
| ADC | R29/30、R39/40 都用 10 kΩ／10 kΩ 配 100 nF。3.3 V 時消耗 165 µA。受驅時 5 kΩ 對應 0.5 ms，開路約 1 ms。逐板驗證 0.3、3.0、3.3 V 和 GP27 上拉響應。 |

**測試環境限制。** U24 宣告自供電，但 J4 使用受控的上游 VBUS。PRTPWR2 無法切斷此電源，OCS2 也不會回報本地跳脫。若過早開啟負載，J3 突入電流也要算入下游。待集線器就緒才讓 DUT 上電，另查上游額度、線損及設定前電流。既有模型的 300 mA 上限無法執行 100 mA 的設定前限制。先限於同一台 Pi 的固定治具，擴大用途前重審供電及描述元。

[USB251xB/xBi, DS00001692E](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DataSheets/USB251xB-xBi-Data-Sheet-DS00001692.pdf) · [USB2514B checklist, DS00004541A](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DesignChecklist/USB2512B-Hardware-Design-Checklist-00004541.pdf) · [RP2350 family](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) · [GPIO overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README)

**J9 風險。** F1 串在 PI_3V3 至 J9.2，100 mA 為保持電流，標稱跳脫 300 mA，動作有延遲。確認壓降、限流台架短路與復歸，不保證 Pi 不重啟。無法阻止訊號回灌。U26.9 高經 Q4 及 R63（330 Ω）放電 C39，U26.10 高經 Q5 拉低 CTRL_RUN。
