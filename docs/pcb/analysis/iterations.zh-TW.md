[English](iterations.md)

# 從可行性評估到 Draft C

早期可行性報告也曾使用 Rev A 名稱。本 repo 的 **Rev A** 指的是已有網表的 [KiCad 專案](../draft/revA/README.md)。以下彙整 2026 年 12 月 23 日的可行性評估至 28 日的設計審查。各輪計價範圍不同，金額只供決策參考。

| 階段 | 評估結果 | 決定 |
|---|---|---|
| 85 × 56 mm 整合 Pi 電源 | 12 V 輸入、雙降壓、Pi 供電輸出、USB Hub、三路 INA226。正面占位約 68.2%，供電接頭與左下角固定區衝突。後續精簡估價仍約五片 NT$10,500–10,900。 | 這次移除 DC Jack、Pi 供電輸出與 3.3 V AUX。 |
| 65 × 55 mm，RP2040 配單片 Pico 2 | Pi 供電，保留單一分流器和一個受測裝置。自行焊接 3、15、16 顆時，各估 NT$6,797、5,898、5,616。 | 三種做法都需自焊。保留小板和切換架構。 |
| RP2354A 全代工 | QFN60 外形 7 × 7 mm，封裝內含 2 MiB Flash。省下 U8 的區域可安排 SWD 和核心穩壓元件。134 個試排物件中有 98 個通用阻容，J3 有四筆孔距問題。 | 採用此基準，依新腳位及內建降壓重畫。 |
| 首次電路審查 | 94 個封裝含四孔和七個測試點。83 個上件位置、34 種候選訂料碼。J4 由外框改成有接腳的替代封裝。 | [Draft A](../draft/revA/README.md) 提出的四項決策均已在[審查紀錄](../../review-revA.zh-TW.md)確認。 |
| Draft B | 一條上游線恢復兩條 USB 路徑，增加 3V3 獨立證據、相機缺口、GPIO SWD、聲音回饋與 Qwiic。126 件上件。 | [本輪審查](../draft/revB/README.md)。預算已提高，未佈線、未放行。 |

## 採購對設計的影響

- 固定其他成本後，RP2040 搭配 W25Q16JVSSIQ 為 US$1.0809 + 1.2876，RP2354A 搭配 L1 為 US$1.2420 + 0.3513。每片差 US$0.7752，以 34 換算五片約省 NT$132。
- 兩款處理器都能控制單通道。封裝內 Flash 省去板外 QSPI 匯流排，代價是需嚴格控制降壓迴路。Pi 辨識 EEPROM 功能不同，予以保留。SDK 自訂板型採 RP2350 平台，Flash 大小為 2 MiB。
- Kinghelm C22440842 取代單價 US$4.8978 的 Sullins C3322233，需重新驗證接觸深度。J5 Console 排母恢復上件。
- MSOP 的 FSUSB42MUX 取代 UQFN 版 FSUSB42UMX。依 onsemi 846AP 暫採 1.40 × 0.30 mm 焊盤、兩排中心距 4.40 mm。原有十筆開關間距問題已消失，此封裝的 OE 是第 10 腳。
- U13 採 DGST 包裝。先前查到 DGSR 最低預購量為 17 顆，下單前要再確認庫存與損耗量。

資料來自整合版試排、Pico 2 精簡版與 RP2354A 全代工三次評估。另見[候選料表](parts.zh-TW.md)、[成本模型](cost.zh-TW.md)、[硬體設計指南](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) 和[訊號開關規格書](https://www.onsemi.com/download/data-sheet/pdf/fsusb42-d.pdf)。

## 2026-12-28 · Draft C

保留既有功能，新增獨立重置，改用直接接線與 Pico Probe。治具只留作未來選項，現行預算見[成本](cost.zh-TW.md)。上方數字與接法僅代表各版歷史狀態。
