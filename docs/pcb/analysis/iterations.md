[繁體中文](iterations.zh-TW.md)

# How the design reached Draft C

The early feasibility files also used the name Rev A. Here, **Rev A** means only the netlisted [KiCad project](../draft/revA/README.md). This history covers the feasibility work of 23 December 2026 and the design review through 28 December. The amounts are planning estimates with different inclusions.

| Study | Findings | Disposition |
|---|---|---|
| 85 × 56 mm integrated Pi power | 12 V input, two buck stages, Pi supply output, USB hub and three INA226 channels. Front envelope occupancy was 68.2%. The Pi supply connector conflicted with the lower left fixing area. A later cost reduction still placed the integrated option at about NT$10,500–10,900 for five. | Dropped for this build. No barrel jack, Pi power output or 3.3 V AUX. |
| 65 × 55 mm, RP2040 and one Pico 2 | Keep one shunt, one DUT and a Pi-powered controller. Estimates were NT$6,797 with three user-fitted parts, NT$5,898 with 15 and NT$5,616 with 16. | All three assembly routes require soldering by the owner. Preserve the smaller board and switching architecture only. |
| RP2354A, full assembly | 7 × 7 mm QFN60 with 2 MiB in-package flash. Dropping U8 frees the external flash area for SWD access and core regulator components. The fit study reserved 134 objects, including 98 generic passives. It found four J3 drill clearances. | Adopted the new pinout and internal buck. |
| First electrical review | 94 footprints including four holes and seven test pads. 83 parts use 34 candidate order codes. The earlier J4 envelope now carries pins in a proxy footprint. | [Draft A](../draft/revA/README.md) raised four decisions. The [review](../../review-revA.md) settled them. |
| Draft B | Restores two USB paths with one upstream cable, adds independent 3V3 evidence, camera access, GPIO SWD, sound and Qwiic. 126 fitted parts. | [Current review](../draft/revB/README.md). Raised budget, no routing or release. |

## Decisions driven by procurement

- The same two-part comparison used US$1.0809 + 1.2876 for RP2040 and W25Q16JVSSIQ versus US$1.2420 + 0.3513 for RP2354A and L1. The difference is US$0.7752 per board or about NT$132 over five at 34 TWD/USD, with other costs held fixed.
- This application fits either processor. In-package flash removes the external QSPI bus. The trade is a layout-sensitive regulator. Keep the Pi identity EEPROM, which serves a different purpose. The custom SDK board must use the RP2350 platform with 2 MiB flash.
- Kinghelm C22440842 replaced the US$4.8978 Sullins C3322233 candidate. Its mating depth needs its own qualification. The J5 console socket was restored to the assembly list.
- MSOP FSUSB42MUX replaces the UQFN candidate FSUSB42UMX. The prototype land pattern follows onsemi case 846AP with 1.40 × 0.30 mm pads and 4.40 mm row centres. The earlier ten switch clearance flags are absent. OE is pin 10 on this package.
- U13 uses the DGST pack. The earlier DGSR listing required 17 pieces at that check. Verify orderable quantity and wastage at checkout.

Sources include the integrated floorplan study, the Pico 2 simplification study and the RP2354A full-service estimate. See the [candidate list](parts.md), [cost model](cost.md), [hardware design guide](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) and [switch data sheet](https://www.onsemi.com/download/data-sheet/pdf/fsusb42-d.pdf).

## 2026-12-28 · Draft C

C retains the target functions and adds independent resets. Direct wiring with a Pico Probe replaces the cradle for this build. Earlier amounts and harnesses above are historical. See [current estimate](cost.md).
