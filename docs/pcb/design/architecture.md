[繁體中文](architecture.zh-TW.md)

# Draft B · How a test reaches the Pico 2

The Pi should remain reachable when a bad image hangs the Pico. A local RP2354A owns the power switch and target signals. The Pi can still reach the RP2354A through the header if J3 is unplugged or the USB hub fails. The first test setup uses one channel and one shared contact cradle. The camera watches the device and J9 can read a temperature sensor. Neither peripheral is required to flash firmware.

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

All three 5 V nets share ground. They have different roles. J10 feeds the controller, hub, relay coil and sounder. J3 VBUS feeds the switched load. Only the measured DUT_5V rail reaches J4 and J8. J8 stays empty in the Pico example.

## Changes since the [Rev A review](../../review-revA.md)

| PR #1 item | Draft B implementation | What still needs checking |
|---|---|---|
| 1–5 · A1 | J7.3 from Pico pin 36 through R39/R40 and C27 to GP27. | Record high, low and high again. An absent or intermittent lead can invalidate a run. |
| 6 · A2/A3 | J6 and J7 use side-entry SH. No fan. | Three identical shells. Mark and check both ends before each setup. |
| 7–8 | J9 with 3.9 kΩ pull-ups to PI_3V3 on GPIO22/23. | Check the sensor's parallel pull-ups. GPIO0/1 remain dedicated to U9. |
| 9 | Open 5 × 20 mm camera notch with R1 roots. U22 rotated. J8 moved inboard. R7, R37, R38, C4 and Y2 moved. | Fit ribbon before stacking. Keep the high-speed USB return path clear of the notch. |
| 10 | 12 + 4 plated holes at J12, with back labels. | Bare 3.3 V I/O. Reserve pad 16 for sensing only until U4 is characterised. |
| 11 | J5 becomes a five-contact console socket with both ends NC. | Measure dongle width and lead clearance. |
| 12 | GP14 drives BZ1 through Q3, R43/R44, D9 and series R59. TP7/8 and U21 bypass network moved. | Check the 18 Ω trial resistor, sound and current with the real coil. |
| 13 | GPIO24/25 share U7 SWD with J11. | One driver only. Prove recovery with J3 removed. |
| 14 | U24 on its own U25 regulator. P1 to U7. P2 to U20. P3/P4 disabled. | Verify reset, straps, device identity, power contract and heat. |
| 15 | Yageo RC0402FR-07 replaces UNI-ROYAL. J3 uses the 060 version. | Obtain an assembly quote, qualify stakes and pad trim. |
| A4 | One shared headered Pico 2 cradle, with underside TP6 spring contact and a prewired harness. | [Fixture brief](../../assembly/README.md#one-shared-cradle). No proven cradle or probe geometry yet. |

## Items for this review

**B1 · Power control and USB reporting.** Keep the reviewed arrangement for a fixed bench using the same Pi for J3 and J10. U24 starts in self-powered strap mode. Its PRTPWR outputs are open and OCS inputs use internal pull-ups. U15 and U7 handle faults locally. A host port-off request cannot prove that J4 is off. A general-purpose hub would need coordinated port enable and overcurrent reporting. Decide whether that behaviour is required before routing. No USB compliance claim.

**B2 · Front access and footprints.** The proposed SH origin would put the metal anchor 0.175 mm beyond the PCB. Retain the 0.75 mm setback unless plug measurements require an offset change. Check the 5-pin CP2102 envelope, camera ribbon, J3 land trim and J4 pin 1 using the [fit sheet](../draft/revB/fit-1to1.pdf). Clearance in KiCad does not qualify a solder joint.

**B3 · Evidence and recovery.** Use hub path plus identity for every write. A hub reset can remove both USB devices. Stop the run, isolate the DUT and recover U7 over header SWD if needed. Treat the [C11 model](../../../firmware/README.md) as a starting point. Host lease, pre-configuration current and missing 3V3 evidence still need hardware policy. Review the shared fixture contact and whether to require a fault acknowledgement after a watchdog reset.

[Six schematic sheets](../draft/revB/schematic.pdf) · [Power](power.md) · [Signal map](signals.md) · [Sequence](sequence.md) · [Fit](mechanical.md)

[USB251xB/xBi, DS00001692E](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DataSheets/USB251xB-xBi-Data-Sheet-DS00001692.pdf) · [USB2514B checklist, DS00004541A](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DesignChecklist/USB2512B-Hardware-Design-Checklist-00004541.pdf) · [RP2350 family](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) · [GPIO overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README)
