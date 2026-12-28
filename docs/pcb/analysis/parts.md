[繁體中文](parts.zh-TW.md)

# Draft C · Parts for five assembled boards

[Line items from KiCad](../draft/revC/parts-review.csv) · [Placement review](../draft/revC/placement-review.csv) · [Estimate](cost.md) · [Previous parts list](https://github.com/yagamy4680/RePlug/blob/c9d85938b5c1b262ad4e1f17edcaf9708b92653a/docs/pcb/analysis/parts.md)

Each board has **132 fitted positions with 42 candidate ordering codes**. JLCPCB must source and install all of them, including J10 on the back and the through-hole parts. Leave J12 bare. No cradle, J11 or manual completion. Where possible, prefer parts also available at DigiKey. Obtain the exact MPN through JLCPCB sourcing if needed. Never approve a partial build.

## Close before releasing the BOM

- U26 uses [C144211](https://jlcpcb.com/partdetail/MCP23008-E/ML/C144211), QFN-20 with a grounded exposed pad. Check tape alternative C623183 for the same ML package. Verify pin 1, stencil and thermal pad against the [Microchip drawing](https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP23008-and-MCP23008-Data-Sheet-DS20001919.pdf).
- Prefer [J3 with 1.20 mm stakes](https://jlcpcb.com/partdetail/USB4105-GF-A-120/C5184243). If unavailable, check the 0.95 mm C3020560 against the [GCT drawing](https://gct.co/files/drawings/usb4105.pdf) and model. Accept C3025063 at 0.60 mm only after the assembler agrees on paste-in-hole fill, retention and strain relief for a 1.6 mm panel. Any change needs another fit review.
- [C28/C29](https://jlcpcb.com/partdetail/C1557) are 0402, 27 pF, C0G, ±5%, 50 V. Confirm effective load on Y3. Check C6/C7 pad wetting and 4.7 µF parts under DC bias. Confirm L1 dot and factory rotation on the actual reel.
- [F1](https://jlcpcb.com/partdetail/SMD0603-010-24V/C70048) is a resettable fuse. Its 100 mA hold and 300 mA trip ratings entail a thermal delay. Test host stability, recovery and voltage drop. If a short resets the Pi, evaluate active limiting before release.
- Recheck all codes and assembly stock, particularly BZ1, J4, U13, U26, Y3, J3, C1557 and low-value passives. Confirm J4 orientation, J5 depth, J10 contact engagement, rear solder access, and buzzer sound port. Catalog entries cannot reserve production inventory.

The dot repeats the MPN. A dash means no historical unit price. Prices carry over only for matching candidates. Counts exclude attrition. This table and the CSV are for review only.

| Refs | Value | MPN | JLCPCB | Each | Five | Historical USD/unit |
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
