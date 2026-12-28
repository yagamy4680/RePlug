[繁體中文](handoff.zh-TW.md)

# Draft C review and mini6 handoff

[PR #2](https://github.com/yagamy4680/RePlug/pull/2) · [1/3](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8080668034) · [2/3](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8080668405) · [3/3](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8080668778) · [B1–B3, C1–C4, PT](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134249733) · [A4](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134596129)

**Status** · Awaiting review. Start detailed KiCad design, including routing, only after the owner accepts [Draft C](../draft/revC/README.md). Record the accepted commit in the follow-up issue. Keep the draft directory as the reference and copy the project and its local libraries into the working design. No purchase, build or design of the alternate cradle is included.

## Acceptance questions

1. Do the [schematic](../draft/revC/schematic.pdf) and [pin maps](signals.md) implement the [owner decisions](architecture.md)? Check that U7 alone can enable power. The Pi can reset the hub and controller even if U7 stalls I²C1. A sensor can still disable I²C6 and U9 discovery.
2. Is the [placement](../assembly/revC/placement.svg) acceptable with the [front slot and mounting holes](mechanical.md)? Identify any remaining interference and preserve access to J10, J5, J6, J7 and J9.
3. Does [direct wiring B](../../assembly/README.md) meet the recovery goal with SWD, J7.4 insulated and forced BOOTSEL unavailable? Review fault recovery and the limits of [cold-start evidence](sequence.md).

PT-1 sets both HOST_SCL ends to open-drain I/O. PT-2 corrects L1 in the RP2354A rows. PT-3 covers 40 J10, 61 U7 and 21 U26 pins including exposed pads. C2 removes R41/R42 and frees GPIO22/23. C4 leaves only GP15–25, GP28, GP29 on J12. Use TP5 for ground. [Checks](../draft/revC/checks/contract.txt)

## Review disposition

Rows include open work. Measurements here refer to coordinates or host simulations unless explicitly stated. No physical board has been tested.

| ID | Change or next verification |
|---|---|
| RB-01 | L1.1 DOT → CORE_1V1 on the left, L1.2 → LX. Added Fab and silk marks, 0° in the review table. Match reel and placement preview. |
| RB-02 | Stack C6 at (47.725,17.60), C7 at (47.725,16.50), L1 at (47.70,14.70). L2 keepout stored. Confirm the custom pad gap and route the loop first. |
| RB-03 | D2.1/6 carry DM, 3/4 DP. Y3 and its passives sit below the pair. C32 moved clear. Four D2/Y3-to-U24 centre lines no longer cross. Review actual J3 escape and return plane. |
| RB-04 | Superseded by C3. U26.9 drives Q4 with R63 in the drain, U26.10 drives Q5. Halt U7 and verify independent hub and controller resets, including startup and Pi reboot. |
| RB-05 | R29/30/39/40 now 10 kΩ. Check ADC gain, leakage and timing at the rails. |
| RB-06 | Two GP27 wire probes bracket ≥500 ms low. Simulate removal while off. Calibrate open versus connected and measure probe backfeed. |
| RB-07 | Watchdog, brownout and unknown reset latch Fault. Test acknowledgement separately from restart. Validate scratch writes and reset cause on U7. |
| RB-08 | F1 on J9.2, 100 mA hold / 300 mA trip. Verify fault current, thermal delay, host survival and I²C backfeed. |
| RB-09 | J3 uses 1.20 mm stakes. Obtain PCBA stock and retention approval. |
| RB-10 | C28/C29 use C1557, 27 pF C0G. Recheck supply and Y3 frequency. |
| RB-11 | C19 is 4.7 µF at U7.23. Check load steps and Y2 escape. |
| RB-12 | R20 remains 150 kΩ. Model ceiling 300 mA. Qualify U15 trip per board and enforce the lower USB allowance in the host. |
| RB-13 | C21/23/25/26/40/41 supply centres are 1.551–1.957 mm from the IC pads. Keep the ground returns equally short. |
| RB-14 | Withdrawn by C1. J11 removed. TP9 and TP10 beside TP3. Never drive from two SWD hosts. |
| RB-15 | Project rules and seven classes saved. Resolve impedance and pair recognition before routing. |
| RB-16 | TP11–15 expose HUB_3V3, CORE_1V1, USB_5V, LIMITED and HUB_RST_N. Validate access. |
| RB-17 | Rotated U20 and K2 by 180° and moved R45/R46. K2.5 to RS2.1 is 7.652 mm straight. Route Kelvin sense at the inner edges. |
| RB-18 | Corrected GP27 in firmware notes and the Samtec pin 01/04 erratum in the A review. |
| RB-19 | CFG=00 advertises individual power. Test a Linux port-off request with U13. J4 can remain live. Only U7 owns power. |
| RB-20 | Owner deferred the cradle. Use diagram B only. Keep A as a concept. No TP6 contact or forced BOOTSEL. |
| RB-21 | Bench only, no DUT, limited supply. Check welded K2 with K2 commanded open and U15 briefly on. Verify the opposite failure separately. No automatic test pulse. |
| RB-22 | Driver requirement. Bound GP14 tone duration, force low on fault, measure worst-case BZ1 and R59 heat. |
| RB-23 | Confirm BZ1, J4 and U13 in the live factory BOM before release. |
| RB-24 | Use the A4 fit sheet with real J10, SH leads, CSI ribbon, J5 dongle and RJ45 plug. |
| RB-25 | Release Pi-facing outputs on lease loss. Measure both Pi halt modes with 5 V present. |
| RB-26 | Retain blue D5 pending a brightness sample. |
| RB-27 | Ask for selective or wave solder clearance around J10 and R50 before final placement. |
| RB-28 | Disable autosuspend for this hub or prove overnight suspend and resume, with identity rechecked. |

## Detailed design after acceptance

1. **Before routing** confirm MCU and hub reference circuits, pin 1 and pad stacks against manufacturer drawings. Request the actual four-layer stack-up and mixed assembly clearances. Validate the [mechanical trial](../assembly/README.md), J10 insertion, J3 stakes, R50 clearance and exposed-pad stencil. Preserve the approved interface and use the [parts list](../analysis/parts.md) to review every supplier substitution.
2. **Core first** follow [RP2350 §6.3.8, figures 26–28](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) and the [hardware guide](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf). The C6/C7 centre gap of 0.52 mm allows 0.20 mm LX with 0.16 mm clearance each side on paper. Verify assembly tolerances before use. Keep LX short, return C9 on a dedicated ground via, keep feedback quiet and inspect the L2 exclusion under L1/LX after fill.
3. **USB and return paths** calculate 90 Ω differential geometry from the selected stack. Check KiCad recognises each DP/DM pair. Audit both J3 plug orientations, merge the duplicate USB-C pins locally, route through D2 into U24 on one layer over solid L2 and avoid crystal nets. Check P1, P2, U20, D3, J4 and Kelvin sense paths. Inspect actual lengths, skew, vias, reference changes, current paths and thermal limits.
4. **Review defaults in mm** use minimum track/clearance 0.15, copper-to-edge 0.30, via 0.50/0.25 minimum and 0.60/0.30 typical. Widths are Default 0.20, XTAL 0.15, Switch 0.20, Core 0.40, Power3V3 0.35, Power5V 0.60. USB90 starts at 0.18 width and gap. These are editable starting points. Document the final dimensions and return planes.
5. **Return for review** supply native schematic/PCB, updated pin maps, ERC, filled-board DRC with zero unintended opens and matching schematic, impedance and critical path evidence, assembly drawings, 3D fit checks, fab output review, BOM/CPL previews and [five-board quote](../analysis/cost.md). The draft checker intentionally rejects routing. Split its electrical and placement assertions for the implementation and record changes. Never disable checks just to pass.
6. **Bring-up plan** separate board review from the subsequent firmware and bench work. Qualify GP27 and watchdog behaviour, U26 reset timing and boot defaults with CSI active, sensor bus faults, U15 trips, thermal behaviour and both USB orientations. Collect rail traces and USB identities with a connected and released Pico Probe. A host test cannot close these items.
