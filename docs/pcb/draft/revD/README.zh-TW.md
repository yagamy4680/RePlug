# RePlug Draft D 設計審查

[10 頁原理圖](schematic.pdf) · [KiCad 工程](RePlug.kicad_pro) · [PCB](RePlug.kicad_pcb) · [正背配置圖](../../assembly/revD/placement.svg) · [A4 原尺寸圖](fit-1to1.pdf) · [設計計算與料件依據](engineering.md)

**本版供原理圖、零件配置和接線審查。** 延續 Draft C 的 65 × 55 mm、四層、1.6 mm 板厚、Pi 4B 孔位與 CSI 缺口。未佈線、未下單，尚未有實機。目標是讓裝有排針和 DEBUG 座的 Pico 2 放在麵包板上，用 RePlug 燒錄、看 UART、控制供電，再用量測結果判斷是否真的冷啟動。

[![Draft D 立體預覽](../../assembly/revD/kicad-perspective.jpg)](../../assembly/revD/kicad-perspective.jpg)

## 先看變更

| 項目 | D 版做法 | 審查重點 |
|---|---|---|
| A　外部 5 V | J14 為 USB-C 電源輸入。U27 選控制板電源，J16 獨立選 DUT 來源 | 外部電源消失時，DUT 不會自動轉接到 PC。J3 單線無法啟動整板 |
| B　除錯座 | J11 為 Pico SWD。J13 用單一 14-pin SMT footprint，首批五片全裝 STDC14。J12 沿用 C 版測試孔 | 1.27 mm 間距，中央焊墊 3–12 對應 Cortex-10。換裝 10-pin 需更改錫膏、裝配與極性圖。已上 14-pin 時用映射轉接線 |
| C　Hub P3 | J15 採直立 USB-A，可接外部除錯器。U30 切電，U31 切資料 | 預設關閉。P3 電流不經 U13。關閉外部除錯器不能直接證明 DUT 已斷電 |
| D　VTREF 與高阻 | U29 在 J11、J13 間切換。GP27 讀 J7.3 或 J13.3。U21 在 Pi UART5 與 USB CDC 間切換 | 僅支援 3.3 V 邏輯。未做電平轉換。斷電前先隔離 SWD、UART 和 USB |
| E　開機控制 | 保留 J7.2 RUN、J7.4 BOOT。新增 TP18 第二路開汲極與 TP19 GND | 只能拉低或釋放。Pico 2 直接接線無法硬體強制 BOOTSEL |
| USB 控制 | P1 的 U7 規劃為 CMSIS-DAP v2、CDC ACM、獨立 vendor HID。HID 和 I²C1 共用控制權 | 目前有 C11 命令測試。尚未完成 RP2354A 韌體移植、Chrome 操作頁或燒錄實測 |

## 電源與接線

**斷開全部電源後才可移動 J16，且一次只裝一個短路帽。** 位置由操作者宣告，板上無法讀回。J16 不裝時，DUT 主電源保持開路。短路帽應由供應商配套，先確認 3 A 額定與插拔空間。J3 是上游資料與主機 VBUS，J14 僅接指定的 5.1 V / 3 A 供應器。兩個 USB-C 功能不同。

| 情境 | 接法 | 供電與限制 |
|---|---|---|
| Pi 4B ＋ Pico 2 | Pi 用自己的電源，Pi USB-A 接 J3，J16 接 1–2 | U15 限流。依 USB 已核准電流和 300 mA 兩者取低，列舉前要另限電流 |
| Pi 4B ＋ 外部供電 | Pi 保持供電，另接 J14，J16 接 2–3 | U28 供 DUT。先關 DUT，再移除外部電源，最後才關 Pi |
| Windows / macOS | 拆離 Pi，先接 J14，再接電腦到 J3。優先 J16 接 2–3 | P1、P2、P3 的 USB 通道可規劃使用。無 Pi UART5、I²C6 救援和 J9 感測器供電 |

U27 優先採 Pi 的 5 V 供應控制板，另一路為 J14。這個自動切換只供控制板和 P3。Pi 未供電但仍插著時，I²C、UART、SWD 有反向餵電風險，驗證前禁止此組合。J14 有兩顆 Rd，沒有 PD 或 CC 電流辨識。外接 15 W 是整體供電預算。**J4 與 J8 共用同一條受控電源，僅擇一送電，兩者皆不可回灌。** 外部路徑限流典型值約 1.66 A。J8 連續 1.5 A 只是負載驗證項目，目前軟體上限維持 300 mA。

[![Pico 2 麵包板直接接線](../../assembly/revD/wiring-d.svg)](../../assembly/revD/wiring-d.svg)

| RePlug | Pico 2 | 用途 |
|---|---|---|
| J4 USB-A | Micro-B | 受控電源和 DUT USB。不要再接第二條供電線 |
| J11.1 / .2 / .3 | DEBUG 同腳號 | SWCLK / GND / SWDIO，使用 JST-SH 3-pin 直通線 |
| J6.2 / .3 | 實體 pin 2 GP1 RX / pin 1 GP0 TX | U7 TX 對 DUT RX，U7 RX 接 DUT TX。J6.1、.4 為 GND |
| J7.2 / .3 | pin 30 RUN / pin 36 3V3 OUT | 控制重置、量測目標電壓。J7.1 接地，J7.4 單獨絕緣 |

三芯線只承載 SWD。完整的電壓監測仍需 J7，UART 也要接 J6。J6、J7、J9 外形相同，兩端須標號，尤其 J9.2 有電。J10.18、.22 與 TP9、TP10 是 U7 自身的救援介面，避免接到 DUT。

**自製 STM32 板**可改接 J13。pin 3 僅感測目標電壓，pin 4、6 為 SWDIO、SWCLK，pin 12 為 nRESET，pin 13 接目標 RX，pin 14 接目標 TX。SWO 只到 TP16。標準腳位不送 5 V。若客製板有專用供電腳，用 J8 另拉到已確認的電源入口。已用 J13 UART 時不再接 J6。Cortex-10 請用 [14 對 10 轉接線](https://www.tag-connect.com/product/stdc14-cortex10-14-pin-stdc14-to-10-pin-cortex-ribbon-cable-50-mil-connectors)，檢查第 1 腳、堵孔及外殼。請勿直接套入普通 10-pin IDC。

## 由主機控制

1. 先讀 [USB、HID 和 I²C 命令規格](../../../../firmware/revD/README.md)。一次只有一個寫入者。兩端都可查狀態或要求 OFF。未取得控制權，不能接通除錯或供電。U7 當機或進 ROM 時，獨立 HID 也會消失。Pi 仍可透過 U26 走另一條 I²C6 復原。
2. 瀏覽器規劃走 HTTPS，首次由使用者選取裝置。WebUSB 配 CMSIS-DAP v2 與 probe-web，Web Serial 看 CDC，WebHID 控制切電。Windows 只讓 DAP 介面綁 WinUSB。要驗證兩個系統的乾淨環境和重連，才可宣稱只裝 Chrome 就可用。
3. SWD log 以目標端 RTT buffer 為第一個驗證案例。上電後優先測附加但不重置。一般 printf 不會自動出現在 SWD。STDC14 腳位相容也不代表實作 ST-LINK 協定。
4. 冷啟動前先確認目標 3V3 原本存在，再隔離資料、釋放 RUN / BOOT、關 P3 和兩路供電，待電流衰減後開 K2。依 Pico 2 校正結果檢查感測線與 5 V、3V3，兩軌都符合低電壓條件至少 500 ms 才能留存冷啟動證據。缺線、異常放電或有其他供電時標成無法判定。
5. 後續跨平台驗證先考慮 MicroMod ATP ＋ STM32F405。須有已上件的 SWD 座或可用的免焊轉接件，另查 RTC 電池、RESET、BOOT 與 UART。Nucleo-H743ZI 依實際板號處理板載 ST-LINK 和電源跳線。兩者都要先排除多重驅動與供電。其他 MCU 家族維持候選。

## 本次驗證與下個關卡

| 證據 | 結果 |
|---|---|
| [ERC](checks/erc.txt) ／ [DRC](checks/drc.txt) | ERC 0 錯誤、0 警告。PCB 規則違規 0、圖板不一致 0，**499 項待佈線**。沿用既有檢查設定，無新增排除 |
| [電路與接腳檢查](checks/contract.txt) | 195 個 footprint，172 個上件。127 組命名訊號、63 個 NC，122 筆晶片與排針腳位、43 筆線束接點比對通過 |
| [3D 初查](checks/step.txt) | 172 組元件，14,706 對。未見超過門檻的實體交疊。部分為簡化模型。未含 Pi、本體焊錫、短路帽、插頭和線材 |
| [原有測試](checks/firmware.txt) ／ [D 版控制測試](checks/policy.txt) | 23 項原有主機測試通過。D 版驗證 835 次命令預期結果，包含 256 種路徑組合。兩套模型尚未整合到板端 |

**待核對的機構項目**包括 J3、J4、J14 同時插入的間隙，J15 直立高度，J16 短路帽能否取下，J13 與 CSI 軟排線、J12 及 J7 的間距，12 mm 堆疊、PoE 排針、RJ45、Pi USB 外殼與背面焊點。請用 [原尺寸 PDF](fit-1to1.pdf) 以 100% 列印，量過 50 mm 校正尺再比對。

**五片成本仍未定案。** 依前版費率，已計入項目約 NT$11,339–11,757，另有 8 種料件待報價，尚未含電源、短路帽和線材。板上 98 件正面、74 件背面，應詢 JLCPCB 雙面、通孔及背面插座完整代工。不可用原來的 NT$9,000 作為已達標結論。[費用計算](engineering.md#5--cost-for-five-fully-assembled-boards)

[Pi 40-pin](rpi4-40p-pinout.csv) · [RP2354A](rp2354a-pinout.csv) · [MCP23008](mcp23008-pinout.csv) · [線束](harness.csv) · [候選 BOM](parts-review.csv) · [配置 CSV](placement-review.csv) · [重跑指令](README.md#evidence)

進入正式佈線前，先確認供電與保護、外接線組、3.3 V 限制、板廠可上件性和插拔空間。佈線後還需檢查 USB 90 Ω 差分對、回流、降壓迴路、Kelvin 感測、熱與故障狀態。保留此次審查用版本，下一階段以業主確認的 commit 為準。

