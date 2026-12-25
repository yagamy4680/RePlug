[English](architecture.md)

# Draft B · 如何在 Pico 2 上執行測試

即使 Pico 2 因新版韌體當機，Pi 仍應能接受遠端指令。板上 RP2354A 負責受測板的供電與控制訊號。J3 拔除或 USB 集線器異常時，Pi 還能經 40-pin 排針聯絡 RP2354A。第一套設備有一個受測通道、五片板共用一座治具。相機可觀察受測板，J9 可接溫度感測器。兩者都可在燒錄時省略。

~~~mermaid
flowchart TD
  Pi["Pi 4B"] -->|USB-A| J3["J3 · USB-C"]
  J3 -->|D+ / D-| Hub["U24 · USB2514Bi"]
  Hub -->|P1 · 27 Ω| MCU["U7 · RP2354A"]
  Hub -->|P2| Switch["U20 · USB switch"]
  Switch --> J4["J4 · Pico 2"]
  J3 -->|VBUS| Power["U15 → K2 → RS2"]
  Power -->|DUT_5V| J4
  Power --> J8["J8 · AUX"]
  MCU -.->|OE| Switch
  MCU -.->|GP6 / GP7| Power
  MCU <-->|J7| Boot["RUN · 3V3 · TP6"]
  Pi <-->|J10 · I2C1 / UART3 / SWD| MCU
  Pi <-->|UART5| UA["U21 → J6"]
  MCU -.->|OE| UA
  Pi -->|I2C6| S["J9 · Qwiic"]
~~~

三組 5 V 共地。J10 供應控制器、集線器、繼電器線圈與蜂鳴器。J3 VBUS 供應受控負載。只有通過分流器的 DUT_5V 送到 J4 和 J8。Pico 範例讓 J8 空接。

## [Draft A 審查](../../review-revA.zh-TW.md)逐項對照

| PR #1 項次 | Draft B 實作 | 待確認 |
|---|---|---|
| 1～5 · A1 | Pico 第 36 腳經 J7.3、R39/R40 與 C27 到 GP27。 | 每輪確認高、低、再高。缺線或間歇接觸不良會使驗證失效。 |
| 6 · A2/A3 | J6、J7 前緣側插 SH，不裝風扇。 | 三座相同。線材兩端都需標示，每次組裝須核對。 |
| 7～8 | J9 使用 GPIO22/23，以 3.9 kΩ 上拉到 PI_3V3。 | 確認外接感測器並聯上拉。GPIO0/1 專供 U9。 |
| 9 | 前緣 5 × 20 mm 相機缺口，內角 R1。U22 轉向、J8 內移，調整 R7、R37、R38、C4、Y2。 | 先插排線再疊板。高速 USB 回流不能跨越缺口。 |
| 10 | J12 採 12 + 4 鍍通孔，背面印腳號。 | 裸接 3.3 V I/O。U4 實測前第 16 孔只作量測。 |
| 11 | J5 改為五腳，兩端 NC。 | 實測 CP2102 寬度、插到底的深度與線材空間。 |
| 12 | GP14 經 Q3、R43/R44、D9、串聯 R59 驅動 BZ1。移動 TP7/8 與 U21 周邊。 | 以實際線圈檢查暫選的 18 Ω、音量與電流。 |
| 13 | GPIO24/25 與 J11 共用控制器 SWD。 | 同時只允許一個驅動端，拔除 J3 測復原。 |
| 14 | U24 用獨立穩壓器 U25。P1 接 U7，P2 接 U20，停用 P3/P4。 | 實測重置、設定腳取樣、裝置辨識、供電行為與溫升。 |
| 15 | Yageo RC0402FR-07 取代 UNI-ROYAL。J3 改 060。 | 確認整板代工報價、固定腳與修改後的焊盤。 |
| A4 | 五片共用一座帶排針 Pico 2 治具，以預接線的彈簧探針接底部 TP6。 | [治具需求](../../assembly/README.md#one-shared-cradle)。探針位置與治具尚未實測。 |

## 這輪建議確認的三件事

**B1 · USB 供電控制與狀態回報。** 建議維持同一台 Pi 供應 J3 與 J10 的固定測試環境。U24 依設定腳以自供電模式啟動，PRTPWR 空接、OCS 採內部上拉。U15 與 U7 在本板處理故障。主機關閉集線器埠不能證明 J4 已斷電。若日後要支援通用集線器的電源與過流回報，需在佈線前決定如何協調兩者。本版沒有 USB 合規宣告。

**B2 · 前緣與封裝。** 依原提議擺放時，SH 固定焊盤會超出板邊 0.175 mm。建議先採內退 0.75 mm 的位置，再用實物檢查插到底的空間。請搭配[試裝圖](../draft/revB/fit-1to1.pdf)看 CP2102 外框、相機排線、J3 修改焊盤與 J4 第一腳方向。KiCad 的間距檢查無法證明焊接品質。

**B3 · 斷電證據與復原。** 每次寫入都核對集線器埠與裝置身分。集線器重置可能同時讓兩台 USB 裝置消失，此時停止測試、隔離受測板，必要時經排針 SWD 復原 U7。[C11 模型](../../../firmware/README.md)尚需對照實機，特別是主機租約、USB 設定前的電流、缺乏 3V3 證據的處理。請一併檢查共用治具接點，並評估看門狗重置後是否需要先確認故障。

[六頁原理圖](../draft/revB/schematic.pdf) · [電源](power.zh-TW.md) · [訊號](signals.zh-TW.md) · [動作順序](sequence.zh-TW.md) · [機構](mechanical.zh-TW.md)

[USB251xB/xBi, DS00001692E](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DataSheets/USB251xB-xBi-Data-Sheet-DS00001692.pdf) · [USB2514B checklist, DS00004541A](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DesignChecklist/USB2512B-Hardware-Design-Checklist-00004541.pdf) · [RP2350 family](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) · [GPIO overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README)
