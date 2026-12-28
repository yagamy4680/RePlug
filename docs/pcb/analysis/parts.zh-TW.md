[English](parts.md)

# Draft C · 五片全代工候選料件

[KiCad 料件表](../draft/revC/parts-review.csv) · [擺位表](../draft/revC/placement-review.csv) · [費用估算](cost.zh-TW.md) · [前版料件表](https://github.com/yagamy4680/RePlug/blob/c9d85938b5c1b262ad4e1f17edcaf9708b92653a/docs/pcb/analysis/parts.zh-TW.md)

每片 **132 個上件位置、42 個候選料號**。所有料件都由 JLCPCB 採購及上件，含背面 J10 與穿孔零件。J12 留空。移除 J11，本版不含治具，不需要使用者自行補焊。優先選 DigiKey 也能買到的零件，必要時委託 JLCPCB 代購指定原廠料號。缺料不得同意漏件出貨。

## BOM 放行前

- U26 採用 [C144211](https://jlcpcb.com/partdetail/MCP23008-E/ML/C144211)，QFN-20 裸露焊盤接地。捲帶備選 C623183 需核實為同一 ML 封裝。依 [Microchip 圖面](https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP23008-and-MCP23008-Data-Sheet-DS20001919.pdf)核對第一腳、鋼網與散熱焊盤。
- 優先採 [J3 的 1.20 mm 固定腳版本](https://jlcpcb.com/partdetail/USB4105-GF-A-120/C5184243)。若無法上件，依 [GCT 圖面](https://gct.co/files/drawings/usb4105.pdf)與模型核對 0.95 mm 的 C3020560。若要用 0.60 mm 的 C3025063，須先取得工廠對 1.6 mm 板厚之通孔回焊填錫、固定強度與線材應力保護的確認。換件要重做組裝檢查。
- [C28/C29](https://jlcpcb.com/partdetail/C1557) 選用 0402、27 pF、C0G、±5%、50 V。實測 Y3 負載，檢查 C6/C7 焊盤吃錫和 4.7 µF 料件的直流偏壓降容。以實際捲帶與上件預覽確認 L1 圓點方向。
- [F1](https://jlcpcb.com/partdetail/SMD0603-010-24V/C70048) 為自復式保險絲，保持電流 100 mA、跳脫電流 300 mA，熱動作有延遲。實測壓降、復歸及主機穩定性。若短路造成 Pi 重置，放行前須評估主動限流。
- 全部料號需重查代工庫存，尤其是 BZ1、J4、U13、U26、Y3、J3、C1557 和小被動元件。確認 J4 方向、J5 深度、J10 接觸長度、背面焊接空間與蜂鳴器音孔。型錄有資料仍需確認實際配料。

圓點表示同原廠料號，橫線表示無歷史單價。僅相同料號沿用舊價格。用量未含耗損。本表與 CSV 僅供審查。

| 位號 | 規格 | 原廠料號 | JLCPCB | 每片 | 五片 | 歷史單價 USD |
|---|---|---|---|---:|---:|---:|
| BZ1 | · | CEM-1203(42) | [C3812098](https://jlcpcb.com/partdetail/C3812098) | 1 | 5 | 1.3600 |
| C1, C10, C11, C12, C13, C14, C15, C16, C17, C18, C20, C23, C24, C25, C26, C27, C30, C31, C32, C33, C34, C35, C37, C38, C42 | 100n | CL05B104KO5NNNC | [C1525](https://jlcpcb.com/partdetail/C1525) | 25 | 125 | — |
| C2, C5, C6, C7, C9, C19, C40, C41 | 4u7 | CL05A475KP5NRNC | [C368809](https://jlcpcb.com/partdetail/342854-CL05A475KP5NRNC/C368809) | 8 | 40 | — |
| C3, C4 | 15p | GJM1555C1H150JB01D | [C88877](https://jlcpcb.com/partdetail/MurataElectronics-GJM1555C1H150JB01D/C88877) | 2 | 10 | — |
| C21, C22, C36, C39 | 1u | CL05A105KA5NQNC | [C52923](https://jlcpcb.com/partdetail/C52923) | 4 | 20 | — |
| C28, C29 | 27p | 0402CG270J500NT | [C1557](https://jlcpcb.com/partdetail/C1557) | 2 | 10 | — |
| D2, D3 | · | USBLC6-2SC6 | [C7519](https://jlcpcb.com/partdetail/C7519) | 2 | 10 | 0.1614 |
| D4, D5, D6 | · | LTST-C190TBKT | [C125096](https://jlcpcb.com/partdetail/LiteOn-LTSTC190TBKT/C125096) | 3 | 15 | 0.0293 |
| D8, D9 | · | 1N4148WS-7-F | [C60580](https://jlcpcb.com/partdetail/DiodesIncorporated-1N4148WS_7F/C60580) | 2 | 10 | 0.0326 |
| F1 | 100mA hold | SMD0603-010-24V | [C70048](https://jlcpcb.com/partdetail/SMD0603-010-24V/C70048) | 1 | 5 | — |
| J3 | · | USB4105-GF-A-120 | [C5184243](https://jlcpcb.com/partdetail/USB4105-GF-A-120/C5184243) | 1 | 5 | — |
| J4 | · | USB-A-S-F-B-TH | [C3197723](https://jlcpcb.com/partdetail/Samtec-USB_A_S_F_BTH/C3197723) | 1 | 5 | 1.0695 |
| J5 | · | PM254-1-05-W-8.5 | [C2897387](https://jlcpcb.com/partdetail/C2897387) | 1 | 5 | 0.1342 |
| J6, J7, J9 | · | SM04B-SRSS-TB(LF)(SN) | [C160404](https://jlcpcb.com/partdetail/C160404) | 3 | 15 | 0.2272 |
| J8 | · | B2B-PH-K-S(LF)(SN) | [C131337](https://jlcpcb.com/partdetail/JST-B2B_PH_K_S_LF_SN/C131337) | 1 | 5 | 0.0311 |
| J10 | · | KH-2.54FH-2X20P-H8.5 | [C22440842](https://jlcpcb.com/partdetail/24088874-KH_2_54FH_2X20P_H85/C22440842) | 1 | 5 | 0.4281 |
| K2 | · | G6S-2F DC5 | [C16707](https://jlcpcb.com/partdetail/OmronElectronics-G6S_2FDC5/C16707) | 1 | 5 | 1.3641 |
| L1 | 3u3 | AOTA-B201610S3R3-101-T | [C42411119](https://jlcpcb.com/partdetail/AbraconLLC-AOTA_B201610S3R3_101T/C42411119) | 1 | 5 | 0.3513 |
| Q2, Q3, Q4, Q5 | · | AO3400A | [C20917](https://jlcpcb.com/partdetail/AO3400A/C20917) | 4 | 20 | 0.0780 |
| RS2 | 20m / 1% | RL2512FK-070R02L | [C326611](https://jlcpcb.com/partdetail/YAGEO-RL2512FK070R02L/C326611) | 1 | 5 | 0.1239 |
| R3 | 33 | RC0402FR-0733RL | [C138002](https://jlcpcb.com/partdetail/C138002) | 1 | 5 | — |
| R10, R11, R25, R26, R33, R34 | 3k9 | ERJ2RKF3901X | [C413091](https://jlcpcb.com/partdetail/PANASONIC-ERJ2RKF3901X/C413091) | 6 | 30 | — |
| R5, R7, R12, R21, R22, R24, R27, R29, R30, R36, R38, R39, R40, R44, R50, R53, R55, R56, R57, R58, R60, R61, R62 | 10k | RC0402FR-0710KL | [C60490](https://jlcpcb.com/partdetail/C60490) | 23 | 115 | — |
| R4, R6, R13, R15, R23, R28, R43 | 1k | RC0402FR-071KL | [C106235](https://jlcpcb.com/partdetail/C106235) | 7 | 35 | — |
| R14, R35, R37, R63 | 330 | RC0402FR-07330RL | [C105875](https://jlcpcb.com/partdetail/C105875) | 4 | 20 | — |
| R20 | 150k | RC0402FR-07150KL | [C93947](https://jlcpcb.com/partdetail/C93947) | 1 | 5 | — |
| R31, R32 | 5k1 | RC0402FR-075K1L | [C105872](https://jlcpcb.com/partdetail/C105872) | 2 | 10 | — |
| R45, R46 | 27 | RC0402FR-0727RL | [C138021](https://jlcpcb.com/partdetail/C138021) | 2 | 10 | — |
| R47 | 12k | RC0402FR-0712KL | [C114760](https://jlcpcb.com/partdetail/C114760) | 1 | 5 | — |
| R48, R49, R51, R52, R54 | 100k | RC0402FR-07100KL | [C60491](https://jlcpcb.com/partdetail/C60491) | 5 | 25 | — |
| R59 | 18 | RC1206FR-0718RL | [C137378](https://jlcpcb.com/partdetail/C137378) | 1 | 5 | — |
| U4, U25 | · | AP2112K-3.3TRG1 | [C51118](https://jlcpcb.com/partdetail/DiodesIncorporated-AP2112K_33TRG1/C51118) | 2 | 10 | 0.1658 |
| U7 | · | RP2354A | [C41378174](https://jlcpcb.com/partdetail/Raspberry_Pi-RP2354A/C41378174) | 1 | 5 | 1.2420 |
| U9 | · | CAT24C32WI-GT3 | [C81193](https://jlcpcb.com/partdetail/onsemi-CAT24C32WIGT3/C81193) | 1 | 5 | 0.3230 |
| U13 | · | INA226AIDGST | [C2653870](https://jlcpcb.com/partdetail/TexasInstruments-INA226AIDGST/C2653870) | 1 | 5 | 0.9278 |
| U15 | · | TPS25221DBVR | [C470965](https://jlcpcb.com/partdetail/TexasInstruments-TPS25221DBVR/C470965) | 1 | 5 | 0.2545 |
| U20, U21 | · | FSUSB42MUX | [C11355](https://jlcpcb.com/partdetail/onsemi-FSUSB42MUX/C11355) | 2 | 10 | 0.2756 |
| U22, U23 | · | LTV-817S-TA1 | [C125121](https://jlcpcb.com/partdetail/LiteOn-LTV_817STA1/C125121) | 2 | 10 | 0.0961 |
| U24 | · | USB2514BI-AEZG-TR | [C58940](https://jlcpcb.com/partdetail/C58940) | 1 | 5 | 2.1600 |
| U26 | · | MCP23008-E/ML | [C144211](https://jlcpcb.com/partdetail/MCP23008-E/ML/C144211) | 1 | 5 | — |
| Y2 | 12MHz / 10pF | ABM8-272-T3 | [C20625731](https://jlcpcb.com/partdetail/AbraconLLC-ABM8_272T3/C20625731) | 1 | 5 | 0.3941 |
| Y3 | 24MHz / 18pF | ABM8G-24.000MHZ-18-D2Y-T | [C596911](https://jlcpcb.com/partdetail/C596911) | 1 | 5 | — |
