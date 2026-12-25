[English](mechanical.md)

# 機構決策

![尺寸定位圖](../assembly/placement.svg)

從上方看，成品左上角是 (0, 0)，X 向右、Y 朝 Pi 電源插座。換算 KiCad 座標須加 (100, 80) mm。RePlug 上緣比 Pi 4B 上緣往內 0.5 mm。四條直邊、四角 R3、四個 M2.5 非鍍通孔，孔徑 2.70 mm。孔中心 X 為 3.50、61.50，Y 為 3.00、52.00，孔距 58 × 49 mm。上下邊距孔中心只有 3 mm，直徑 5 mm 的螺絲頭僅餘 0.5 mm，寬墊片需另確認。

背面只有 J10。第 1 腳 (8.37, 4.27)，第 2 腳 (8.37, 1.73)。若板距 12 mm，公針與母座各高 8.5 mm，標稱插入量 5 mm，母座底部與 Pi 板面相隔 3.5 mm。需核對入口凹陷、有效接觸深度、0.64 mm 方針、暫採的 1.02 mm 鑽孔及插到底餘量。禁止用螺絲硬壓。

| 區域 | 標稱計算或預留 | 驗證 |
|---|---|---|
| 左邊 USB | J3 與 J4 中心相差 18.305 mm。插頭外殼寬 11.8、16 mm 時，兩者約隔 4.4 mm。 | 同時插入預定最粗的線，翻轉 USB-C 再測。檢查 J3 定位孔和 J4 固定腳。 |
| 前緣 | J5 中心 X 16.89。J8、J6、J7 朝上。 | 同時插入下方 Pi 供電線、Micro-HDMI 和上方 JST 線組，驗證 J5 能否插拔與受力。 |
| 高度 | K2 上方預留 10 mm，J4 預留 8 mm，JST 出線預留 25 mm。 | 這些是從 RePlug 板面起算的設計預留，需核對原廠最大高度與線材彎曲資料。預留 25 mm 時，從 Pi 板面起總高 38.6 mm。 |
| 右邊 | RJ45 最靠近後方 40-pin 排針及 X = 65 mm 的板邊。兩組 USB 位於更前方。 | 實測金屬殼邊距、PoE 排針、焊腳、J11 可及性、風扇、散熱器、CSI、DSI 排線。未含 PoE HAT 或外殼。 |

## Pi 4B 右側接頭

依 [Pi 4B 官方實板照片](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008344-DS-7-raspberry-pi-4-product-brief.pdf#page=2)辨識插座，並由[官方機構圖](https://datasheets.raspberrypi.com/rpi4/raspberry-pi-4-mechanical-drawing.pdf)取得接頭中心距 Pi 下緣的尺寸及金屬殼高度。俯視時 40-pin 排針在上方，USB-C 供電端在下方。Pi 下緣換算到 RePlug 座標為 Y = 56.00 − 0.50 = 55.50 mm。各中心的 Y 值以 55.50 mm 減去原圖的下緣距離。

| 從排針側往供電側 | 距 Pi 下緣 (mm) | RePlug 中心 Y (mm) | 高出 Pi 板面 Z (mm) | 接線範例 |
|---|---:|---:|---:|---|
| RJ45 | 45.75 | 9.75 | 13.5 | 保留網路線插拔空間 |
| USB 3.0 藍色雙層 | 27.00 | 28.50 | 16.0 | 保留可用 |
| USB 2.0 黑色雙層 | 9.00 | 46.50 | 16.0 | 由上層插座接到 J3 |

**檢查水平方向。** RePlug 板體占用 Z = 12.0～13.6 mm。RJ45 金屬殼比 RePlug 底面高 1.5 mm，USB 雙層座高出 4.0 mm。因此板框在俯視方向要避開這些金屬殼。按圖面比例估讀，RJ45 內側約在 X = 66.6 mm，USB 約在 X = 70.4 mm。RePlug 右緣是 X = 65 mm，估計側向餘量分別約 1.6 mm 與 5.4 mm。這兩個 X 值沒有原廠公差，實際間隙須將金屬凸片、焊錫、螺柱間隙和板子偏移納入實測。

**檢查 H2 下方。** Pi 的 PoE 排針中心約在 (61.5, 9.14) mm，即 H2 往供電端 6.14 mm。它的投影和正面 TP1、TP2 部分重疊。兩個測試點都沒有穿板焊腳，該處背面仍要保留淨空，實測排針最高點和組裝後板距。網路線與 USB 線同時插入後，須確認仍能操作網路線卡榫。[右側視圖](../assembly/README.md#pi-4b-port-order)顯示移除線材後的插孔順序。

## 其餘封裝檢查

J4 採有六個焊盤的 USB-A 替代封裝，J5、J10 使用通用排母。佈線前須核對 Samtec 與 Kinghelm 圖面。J3 的 GCT 封裝有兩個直徑 0.65 mm 定位孔，因 A1/B12、A12/B1 各共用位置，共產生四筆 DRC。孔到銅最近 0.1944 mm，規則為 0.2500 mm。不要靠縮孔或放寬全板規則通過，需同時解決焊盤和製程能力。

[Pi 4B 尺寸](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet.pdf#page=8) · [GCT](https://gct.co/files/drawings/usb4105.pdf) · [Samtec](https://www.samtec.com/products/usb-a-s-f-b-th) · [3D 組裝](../assembly/README.md)
