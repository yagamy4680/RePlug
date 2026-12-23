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
| 右邊 | 模型保留 Pi USB 與網路插座操作空間。 | 實測金屬殼邊距、PoE 排針、焊腳、J11 可及性、風扇、散熱器、CSI、DSI 排線。未含 PoE HAT 或外殼。 |

J4 採有六個焊盤的 USB-A 替代封裝，J5、J10 使用通用排母。佈線前須核對 Samtec 與 Kinghelm 圖面。J3 的 GCT 封裝有兩個直徑 0.65 mm 定位孔，因 A1/B12、A12/B1 各共用位置，共產生四筆 DRC。孔到銅最近 0.1944 mm，規則為 0.2500 mm。不要靠縮孔或放寬全板規則通過，需同時解決焊盤和製程能力。

[Pi 4B 尺寸](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008341-DS-1-raspberry-pi-4-datasheet.pdf#page=8) · [GCT](https://gct.co/files/drawings/usb4105.pdf) · [Samtec](https://www.samtec.com/products/usb-a-s-f-b-th) · [3D 組裝](../assembly/README.md)
