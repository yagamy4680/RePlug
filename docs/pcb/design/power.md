[繁體中文](power.zh-TW.md)

# Power domains and protection

~~~mermaid
flowchart TD
  P["Pi 4B · USB-C PSU"] --> H["J10 · 5 V"]
  P --> E["J10 · 3.3 V"]
  E --> ID["U9 · ID EEPROM"]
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

**P1 · One supply chain for the DUT.** The Pi runs from its own USB-C adapter. Do not bridge J10 5 V and J3 VBUS on this board. Grounds and cable shields share GND. Only the J3 path feeds the load. J4 and J8 share the same switch and shunt. Leave J8 empty for the Pico 2. J3 is a captive bench connection to the same Pi, with separate 5.1 kΩ Rd resistors and no PD or source role. This arrangement is for a known Full Speed fixture. No USB or HAT compliance is asserted.

**P2 · Enable sequence.** U15 pin 3 has a 10 kΩ pull-down. Q2 has a gate pull-down. K2 is the non-latching 5 V G6S-2F, with 1 positive and 12 switched to ground. D8 cathode goes to PI_5V. Use COM 4 to NO 5 only. Leave 3 and the second pole open. Check coil polarity and release with the flyback diode fitted. A controller reset requests both devices off together. The software sequence cannot be guaranteed on abrupt power loss.

**P3 · Limit and measure.** R20 = 150 kΩ, 1% is a provisional conservative trip setting, roughly 0.38 A nominal from TI's curve. It may trip before 500 mA. Review the min/max curves, tolerance, cable drop and inrush before increasing it. Limit total operating load to the lower of the configured USB allowance, remaining Pi USB budget and validated board limit. Budget no more than 100 mA before USB 2.0 configuration and 500 mA afterward only if permitted. Hardware overcurrent protection does not enforce enumeration limits.

U13 at 0x40 reads the supply side on pin 10 and DUT side on pins 9 and 8. At 0.5 A, the 20 mΩ shunt drops 10 mV and dissipates 5 mW. Route a Kelvin pair from its pads. At 25 µA per current count, CAL = 0.00512 / (0.000025 × 0.020) = 10240. Subtract the measured empty-port baseline when estimating DUT current. R28 alone draws 5 mA at 5 V. A 1 kΩ bleed takes about 2.81 RC to fall from 5 V to 0.3 V for an ideal capacitor. Verify the actual time under load. GP26 monitors **J3** through a 100 kΩ / 100 kΩ divider with 100 nF. It cannot prove that the target 3.3 V rail is dead.

**P4 · Controller supply.** U4 converts PI_5V to CTRL_3V3. Verify dissipation at maximum measured current. U7 uses the in-package 2 MiB flash and the internal core converter. Pins 49, 48, 50, 47 and 46 are VIN, LX, FB, PGND and filtered AVDD. Pin 61 is grounded. C6 is input bypass, C7 output, C9 follows R3. Confirm the marked L1 terminal, paste and placement rotation against the reference and reel. C17 serves pins 53 and 54. The core loop, ground vias, crystal load and local bypass distances require a routed review.

**P5 · Four-layer intent.** L1 signal and parts, L2 uninterrupted reference, L3 power distribution and slow signals, L4 service signals and ground. Obtain the actual stack-up before calculating 90 Ω differential geometry. Keep D2 and D3 inline, no T stubs or plane cuts, and route away from LX. Confirm reverse current into J3, rail discharge, UART and SWD leakage on the bench.

[Hardware design guide](https://pip-assets.raspberrypi.com/categories/1214-rp2350/documents/RP-008280-DS-2-hardware-design-with-rp2350.pdf) · [TPS25221 §§9.5 and 10](https://www.ti.com/lit/ds/symlink/tps25221.pdf) · [INA226](https://www.ti.com/lit/ds/symlink/ina226.pdf) · [G6S drawing, page 6](https://omronfs.omron.com/en_US/ecb/products/pdf/en-g6s.pdf) · [AP2112](https://www.diodes.com/assets/Datasheets/AP2112.pdf)
