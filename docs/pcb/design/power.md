[繁體中文](power.zh-TW.md)

# Power domains and protection

~~~mermaid
flowchart TD
  P["Pi 4B · USB-C PSU"] --> H["J10 · 5 V"]
  P --> E["J10 · 3.3 V"]
  E --> ID["U9 · ID EEPROM"]
  E --> U26["U26 · MCP23008"]
  E --> F["F1 · 100 mA hold"] --> J9["J9 · Qwiic"]
  H --> U25["U25 · HUB_3V3"]
  U25 --> U24["U24 · USB2514Bi"]
  H --> BZ["R59 → BZ1 → Q3"]
  H --> A["U4 · CTRL_3V3"]
  H --> C["K2 coil · Q2 and D8"]
  A --> M["U7 · RP2354A"]
  A --> I["U13 · INA226"]
  A --> S["U20 and U21"]
  M --> L["L1 · CORE_1V1"]
  P --> J["Pi USB 2.0 Type-A to J3 · USB_5V"]
  J --> T["U15 · TPS25221"]
  T --> R["K2 · contacts 4 and 5"]
  R --> B["RS2 · 20 mΩ"]
  B --> D["DUT_5V"]
  D --> O["J4 · USB-A"]
  D --> X["J8 · AUX"]
  D --> Y["R28 and D6 branch"]
  I -. "Kelvin" .-> B
  I -. "VBUS" .-> D
~~~

**P1 · One supply chain for the DUT.** The Pi runs from its own USB-C adapter. Do not bridge J10 5 V and J3 VBUS on this board. Grounds and cable shields share GND. Only the J3 path feeds the load. J4 and J8 share the same switch and shunt. Leave J8 empty for the Pico 2. J3 is a captive bench connection to the same Pi, with separate 5.1 kΩ Rd resistors and no PD or source role. The upstream hub link can operate at High Speed (480 Mbit/s). The two intended endpoints are Full Speed (12 Mbit/s). No USB or HAT compliance is asserted.

**P2 · Enable sequence.** U15 pin 3 has a 10 kΩ pull-down. Q2 has a gate pull-down. K2 is the non-latching 5 V G6S-2F, with 1 positive and 12 switched to ground. D8 cathode goes to PI_5V. Use COM 4 to NO 5 only. Leave 3 and the second pole open. Check coil polarity and release with the flyback diode fitted. A controller reset requests both devices off together. The software sequence cannot be guaranteed on abrupt power loss.

**P3 · Limit and measure.** Keep R20 at 150 kΩ. The review estimates a trip range of 321–408 mA, nominal 366 mA, from the TI equations. Test every board. Cap the controller at 300 mA total including J8 and local loads. The host must also enforce a 100 mA pre-configuration budget and the lower of authorised USB current, Pi headroom and board limit. U15 and the model cannot enforce USB enumeration policy.

U13 at 0x40 reads the supply side on pin 10 and DUT side on pins 9 and 8. At 0.5 A, the 20 mΩ shunt drops 10 mV and dissipates 5 mW. Route a Kelvin pair from its pads. At 25 µA per current count, CAL = 0.00512 / (0.000025 × 0.020) = 10240. Subtract the measured empty-port baseline when estimating DUT current. R28 alone draws 5 mA at 5 V. A 1 kΩ bleed takes about 2.81 RC to fall from 5 V to 0.3 V for an ideal capacitor. Verify the actual time under load. GP26 monitors **J3** through a 10 kΩ / 10 kΩ divider with 100 nF. It cannot prove that the target 3.3 V rail is dead.

**P4 · Controller supply.** U4 converts PI_5V to CTRL_3V3. Verify dissipation at maximum measured current. U7 uses the in-package 2 MiB flash and the internal core converter. Pins 49, 48, 50, 47 and 46 are VIN, LX, FB, PGND and filtered AVDD. Pin 61 is grounded. C6 is input bypass, C7 output, C9 follows R3. Confirm the marked L1 terminal, paste and placement rotation against the reference and reel. C17 serves pins 53 and 54. The core loop, ground vias, crystal load and local bypass distances require a routed review. L1.1 (dot) goes to CORE_1V1, L1.2 to LX. C19 is 4.7 µF by U7.23. Give C9 its own ground via during routing.

**P5 · Four-layer intent.** L1 signal and parts, L2 continuous reference except the L1/LX keepout, L3 power distribution and slow signals, L4 service signals and ground. Obtain the actual stack-up before calculating 90 Ω differential geometry. Keep D2 and D3 inline, no T stubs or plane cuts, and route away from LX. Confirm reverse current into J3, rail discharge, UART and SWD leakage on the bench.

[Hardware design guide](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) · [TPS25221 §§9.5 and 10](https://www.ti.com/lit/ds/symlink/tps25221.pdf) · [INA226](https://www.ti.com/lit/ds/symlink/ina226.pdf) · [G6S drawing, page 6](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g6s.pdf) · [AP2112](https://www.diodes.com/assets/Datasheets/AP2112.pdf)

## Draft C · Hub and sensing

U25 is a second AP2112K, fed by J10. Microchip's high-speed configured figures for USB2514Bi give 85 mA maximum base plus 25 mA for the second active port. At 110 mA the extra regulator dissipates about 0.187 W at 5.0 V or 0.215 W at 5.25 V. At the same 5 V, sharing U4 would add that dissipation beside the controller. Keep U25 separate for this draft. Measure both regulators during sustained transfers in a fanless stack. Check output capacitance under bias and allow for the Pi, camera, sensor, K2, BZ1 and other USB loads. The 110 mA figure covers only the hub IC.

| Element | Draft value and intent |
|---|---|
| VBUS and reset | R48/R49 are a separate 100 kΩ divider for U24.27. R50/C39 use 10 kΩ and 1 µF on RESET_N per checklist Fig. 7-1. Verify ramp, quick restart and ≥1 µs low after supplies stabilise. Use a supervisor if reset is marginal. |
| Straps | R51/R52 pull CFG0/1 down at 100 kΩ. R53 pulls NR0 high at 10 kΩ per checklist §8. R54 pulls NR1 low at 100 kΩ. NR1:0 = 01 marks P1 fixed. Check NR0 against the data sheet's generic 47–100 kΩ table. R55–R58 pull each P3/P4 line high at 10 kΩ per DS00001692E. The hardware checklist also allows a direct 3.3 V tie for unused ports. Use the resistor option for individual inspection. PRTPWR open, OCS internal pull-ups. |
| Timing | Y3 is 24 MHz with CL = 18 pF. C28/C29 use 27 pF as a starting estimate with 9 pF pin and trace parasitic per side. Measure startup and frequency. R47 is 12 kΩ, 1% to ground. |
| Bypass | C30–35 at the six supply pins, C36 shared 1 µF. C37/C38 are separate 100 nF CRFILT and PLLFILT capacitors. Ground pin 11 and exposed pad 37. |
| Buzzer | Q3 switches at 2048 Hz, initially 50% duty, short tones. PI_5V can exceed the sounder's 5 V operating limit. R59 18 Ω, 1206 limits current, D9 clamps reverse voltage. Test the actual differential waveform, temperature and sound before fixing the value. |
| ADC | R29/30 and R39/40 use 10 kΩ / 10 kΩ and 100 nF. At 3.3 V the divider draws 165 µA. The driven 5 kΩ equivalent gives 0.5 ms, about 1 ms open. Check 0.3, 3.0 and 3.3 V and the GP27 pull-up response on every board. |

**Bench power limitation.** U24 declares self-power, but J4 uses switched upstream VBUS. PRTPWR2 cannot remove that supply and OCS2 does not report a local trip. J3 inrush must include the switched branch if it comes up early. Keep the DUT off until the hub is ready. Verify the upstream allowance, actual cable drop and unconfigured current separately. The existing model's 300 mA ceiling cannot enforce a 100 mA pre-configuration allowance. Use the fixed Pi fixture only. Revisit power switching and descriptors before any wider use.

[USB251xB/xBi, DS00001692E](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DataSheets/USB251xB-xBi-Data-Sheet-DS00001692.pdf) · [USB2514B checklist, DS00004541A](https://ww1.microchip.com/downloads/aemDocuments/documents/UNG/ProductDocuments/DesignChecklist/USB2512B-Hardware-Design-Checklist-00004541.pdf) · [RP2350 family](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) · [GPIO overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README)

**J9 exposure.** F1 sits between PI_3V3 and J9.2. It holds 100 mA and has a 300 mA trip rating with a delay. Measure drop and recovery on a current-limited fixture. A host reset remains possible. F1 cannot prevent signal backfeed. U26.9 high discharges C39 via Q4 and R63 (330 Ω). U26.10 high pulls CTRL_RUN low via Q5.
