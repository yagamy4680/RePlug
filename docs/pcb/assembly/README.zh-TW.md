[English](README.md)

# Draft C · Pi 4B 與 Pico 2 組裝審查

[尺寸圖](revC/placement.svg) · [A4 紙樣](../draft/revC/fit-1to1.pdf) · [機構尺寸](../design/mechanical.zh-TW.md) · [操作手冊](../../assembly/README.zh-TW.md)

## B · 本版採用直接接線

[![Pi、RePlug、Pico Probe 與 Pico 2 接頭位置及腳位](revC/wiring-b.svg)](revC/wiring-b.svg)

選用已裝排針與 DEBUG 接頭的 Pico 2。DUT 只能由 J4 供電。J7.4 懸空並單獨絕緣。Pico Probe 另接 Pi USB，探針的 UART 與電源留空。依卡扣位置確認腳號，J6、J7、J9 可插入同一種插頭，但第 2 腳各有不同用途。[方案 A](revC/wiring-a.svg)僅說明將來如何以治具接觸底面 TP6。本版不含治具。

## KiCad 板件視圖

| [正面](revC/kicad-top.jpg) | [背面](revC/kicad-bottom.jpg) |
|---|---|
| ![正面、開槽、J12 與板邊接頭](revC/kicad-top.jpg) | ![背面 J10](revC/kicad-bottom.jpg) |

[在 KiCad 中檢視 3D](../draft/revC/README.md#3d-models)。圖片供辨識方向，尺寸以封裝及原廠圖面為準。專案內的接頭、蜂鳴器與 IC 模型為外形近似。線材及 Pi 請見接線圖。

![C 版尺寸及背面排座投影](revC/placement.svg)

## 佈線前試裝

1. 原尺寸列印，確認孔距 58 × 49 mm。以四支圓形 M2.5 隔柱試裝 12 mm 板間距。核對 H1、H2、J10 及 PoE 針腳。不可用螺絲強迫 J10 就位。
2. 先插入 CSI 排線，將補強片穿過 5 × 20 mm 槽，檢查 J8 及螺絲頭。裝上實際 J5 串列轉接器、Pi 電源、HDMI 與三個 SH 插頭測試。操作時 J8 留空。
3. 同時接上 J3、J4、探針 USB、網路線及兩條 SH 線。檢查應力、卡扣空間、往 DUT 的彎曲半徑以及鬆脫的 SWD 線是否可能碰到 J12 空孔。

## Pi 4B 連接埠順序

![Pi 側面黑色 USB、藍色 USB 與網路孔](revB/pi4b-ports.jpg)

沿用舊版側視圖僅用於辨識 Pi 連接埠。**RJ45 最靠近 40 針排座**，往 Pi 電源方向依序為藍色 USB 3.0、黑色 USB 2.0。用實物確認 RJ45 外殼與板邊約 1.6 mm 的估計間距。[前版堆疊](revB/stack.jpg)及[主控台示意](revB/console-camera.jpg)只供核對未變動的板邊位置。J12、重置、零件擺位與所有接線依 C 版圖面。
