# Draft D · Circuit decisions and validation

[Review guide](README.md) · [繁體中文](README.zh-TW.md) · [Schematic](schematic.pdf) · [43 harness contacts](harness.csv) · [Policy](../../../../firmware/revD/README.md)

This review supersedes the C power and connection diagrams for this folder only. Primary bench target is a fitted Pico 2. One DUT, common ground, **3.3 V I/O**. The Nucleo-H743ZI remains a board-specific bring-up case. Additional MCU families, a dedicated MicroMod carrier, ST-LINK emulation, a browser application and flight-controller harnesses have no release commitment here.

## 1  Power allocation

~~~mermaid
flowchart TD
  PI["J10 • Pi 5 V"] --> M["U27 • system mux"]
  E["J14 • fixed 5 V supply"] --> M
  M --> S["SYS5"]
  S --> A["U4, U25, K2 coil and buzzer"]
  S --> P["U30 • service limiter"]
  P --> Q["J15 • service VBUS"]
  E --> X["U28 • external limiter"]
  H["J3 • host VBUS"] --> T["U15 • host limiter"]
  T --> J["J16 • one shunt"]
  X --> J
  J --> K["K2 • NO"]
  K --> R["RS2 + U13"]
  R --> D["J4 or J8 • DUT 5 V"]
~~~

| Use | System rail | J3 host | DUT route | Restrictions |
|---|---|---|---|---|
| Pi, light DUT | J10 from separately powered Pi | Pi USB-A | J16 1–2, GP6 drives U15 | Reserve Pi headroom. USB-authorised power is an independent limit. |
| Pi, external DUT feed | Pi preferred on U27, J14 available | Pi USB-A | J16 2–3, GP22 drives U28 | Connect a dedicated J14 supply. Shut down DUT before removing Pi power. |
| Detached PC | J14 through U27 | One computer | Prefer J16 2–3 | Remove the Pi, power J14 first, connect J3 last. No Pi UART, ID/Qwiic, nor I²C6 rescue. |
| No shunt | SYS5 still needed | Either host | Open contact path | Controller bring-up with the DUT disconnected. No auto-start. |

J14 has separate 5.1 kΩ Rd resistors. Data and SBU are open. Use the defined [15 W Raspberry Pi PSU](https://www.raspberrypi.com/products/type-c-power-supply/) only for the initial external profile. No PD or CC current measurement. A 5 V reading cannot establish a 3 A source. The PSU rating must cover the entire load on that input including inrush, rail losses, the hub, the controller and P3 if supplied from J14. Do not assign 3 A to J4, J8 or K2. The connectors carry common ground. No galvanic isolation or isolated debug is provided.

U27 [TPS2116](https://www.ti.com/lit/ds/symlink/tps2116.pdf) selects **system** power. PI_5V goes to VIN1 and MODE. R70/R71 set a nominal 4.16 V PR1 crossover. Using the 0.92–1.08 V reference and 1% resistors gives roughly 3.77–4.56 V before other errors. TP17 is the selection indication, independent of actual regulation. This mux cannot guarantee a valid 5 V rail throughout a switchover. Check U7, hub, relay and P3 during both slow ramps and abrupt removal. Reserve hold-up or add undervoltage supervision if measured behaviour requires it. In particular, the Pi data pins remain connected when stacked. Until powered-off leakage is qualified, never leave an unpowered Pi attached to a live J14. Remove J3 before removing SYS5 to avoid injection through detection paths.

**DUT selection is physical.** Use one factory-supplied, ≥3 A-rated removable cap, with all sources absent. J16 pin 2 goes to K2 COM. Pin 1 is U15 OUT, pin 3 U28 OUT. No permanent short and no dual-source connection. J16 position is declared by the operator. No position sensor exists. A mismatched declaration should fail the rail ramp test. Do not retry on the other feed. A pulled J14 must never transfer the DUT onto J3. J3 VBUS is still required for host detection in external mode. The optional shunt is a bench accessory outside the PCBA joint count.

| Path | Hardware estimate | D policy and measurement |
|---|---|---|
| U15 / R20 150 kΩ | ≈366 mA typical current limit | Keep the lower of host authorisation and 300 mA including local indicators. Do not assume 300 mA before configuration. |
| U28 / R66 33.2 kΩ | ≈1.66 A typical current limit | **300 mA in the model.** Evaluate 1.5 A only on J8, J4 empty, with the specified supply. Verify minimum trip vs load and maximum trip vs relay, connector and PCB. |
| U30 / R79 110 kΩ | 438–556 mA per TI example, 499 mA typical | Off by default. Separate SYS5 budget and GP29 fault. U13 does not measure this port. Start below the minimum guaranteed trip and measure inrush. |

See [TPS25221 electrical limits and table 3](https://www.ti.com/lit/ds/symlink/tps25221.pdf). These are protective trip estimates. **J4 and J8 are in parallel** after K2. Do not connect both as sources or feed voltage into either port. Extending current support requires a suitably rated J8 harness, controlled load test, voltage drop, temperature, short-circuit and fuse review. RS2 is 20 mΩ. At 1.5 A the nominal drop is 30 mV and dissipation 45 mW. Use Kelvin pickup and validate signed current, alert threshold and calibration. A short transient can exceed a software limit. U15 and U28 share open-drain FAULT_N. Confirm behaviour of the unpowered branch. No full-size downstream USB bulk capacitor is assumed. Check hot-plug droop and hub power descriptors before claiming compliance.

## 2  Probe and signals

| Control | Function | Reset and isolation |
|---|---|---|
| GP15, GP11 | U21 SEL and active-low enable | Common 3/4 goes to DUT RX/TX. Low selects Pi TX/RX on 7/6. High selects CDC TX/RX on 9/8. R34 keeps both open at reset. |
| GP16, GP17 | PIO SWCLK and bidirectional SWDIO | 33 Ω series resistors, short paired return. Start slow and verify SWD turnaround, ringing and cable length. |
| GP19, GP18 | U29 SEL and active-low enable | Low selects J11, high selects J13. R75 disables both at reset. Disable before changing SEL. |
| GP20/21 | UART1 TX/RX | CDC ACM to the selected DUT UART. GP0/1 keep Pi UART3 diagnostics available. |
| GP22, GP28 | External enable and 1:2 ADC measurement | R67 holds EN low. Check J14 range before and during use. GP26 still senses J3. |
| GP23, GP24, GP29 | P3 VBUS, data OE_N and fault | Default off, isolated. Power before data, disconnect in reverse. |
| GP12/13, GP25 | RUN, original boot sink, auxiliary boot sink | All released on reset. GP25 drives Q6 through R76. TP18 is sink only, TP19 is ground. |
| GP27 | Target reference from J7.3 or J13.3 | Shared 10 kΩ / 10 kΩ divider. It observes the rail and does not translate voltage. |

J12 is now a shared bare test row. No signal on it is a free expansion pin. Leave it open. Avoid long stubs on the PIO paths. U7's own SWCLK/SWDIO remain at J10.22/.18 and TP10/TP9 for rescue. Do not connect a second driver.

[FSUSB42 MSOP truth table](https://www.onsemi.com/pdf/datasheet/fsusb42-d.pdf) · [RP2350 family](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf) · [Raspberry Pi debug connector](https://datasheets.raspberrypi.com/debug/debug-connector-specification.pdf) · [ST UM2910 table 4](https://www.st.com/resource/en/user_manual/dm00813040-.pdf)

### J13 alternative assembly

Use **one** unshrouded SMT footprint and one reference. Fit FTSH-107-01-L-DV on all five. Pitch 1.27 mm, pads 0.74 × 2.79, row spacing 4.07. The outer marker identifies pin 1. The second tick denotes pad 3. A centred FTSH-105-01-L-DV alternative would use 3–12, with Cortex pin 1 on pad 3. No alignment pegs. It needs a separate assembly drawing, polarity check, variant BOM and paste omission on 1, 2, 13, 14. There is no approved 10-way manufacturing variant in this commit. Do not rely on a BOM swap alone. [Recommended land pattern](https://suddendocs.samtec.com/prints/ftsh-1xx-xx-xxx-dv-xxx-footprint.pdf)

| J13 | Cortex-10 | RePlug probe side |
|---|---|---|
| 1, 2 | — | Reserved NC |
| 3 | 1 | VTREF input only, from the target 3.3 V rail |
| 4, 6 | 2, 4 | SWDIO and SWCLK |
| 5, 7 | 3, 5 | Ground |
| 8 | 6 | SWO to TP16, no trace receiver |
| 9, 10 | 7, 8 | Reserved / TDI left open electrically |
| 11 | 9 | GNDDETECT tied to probe ground |
| 12 | 10 | Active-low nRESET via U22 |
| 13, 14 | — | Probe TX to target RX and probe RX from target TX |

A 10-way IDC housing may foul the end columns. A blocked key cavity can also collide with an electrically open but physically present pin. Use a [mapped 14-to-10 cable](https://www.tag-connect.com/product/stdc14-cortex10-14-pin-stdc14-to-10-pin-cortex-ribbon-cable-50-mil-connectors), check pin-1 polarity, blocked contacts, strain relief and continuity. For a proprietary powered board use a dedicated adapter with J8 routed only to its documented power input. Keep standard J13 unchanged. Do not attach both J11 and J13, or connect J6 when J13 UART already drives the target.

## 3  Cold-cycle acceptance

1. Bring up J10 or J14 with no DUT. Confirm inactive enables, U20/U21/U29/U31 open, K2 released and no voltage appearing on an unpowered input. Verify hub topology P1 U7, P2 J4, P3 J15, P4 disabled. Check U24 CFG/NR straps, mode on reset, current through R48/R49, descriptor power and suspend current. U24 PRTPWR outputs are open. Hardware port policy stays with U7.
2. Verify single source, appropriate limits, operator-declared shunt, harness continuity, 3.3 V target and fault tail. Close K2 unloaded. After contact settling, enable exactly one feed. Verify measured VBUS and VTREF before attaching the probe. Require an independently verified DUT identity before erase or program.
3. Retain a pre-off high sample. Stop SWD transfers and release SWDIO. Disable SWD, UART, P2 and P3 data. Release reset and boot sinks. Cut J15 VBUS and both DUT feed enables. Wait for decay or the bounded fault delay, then release K2. On fault keep the cause latched. No automatic restart.
4. For Pico 2 use the [existing cold evidence procedure](../../design/sequence.md) with calibrated GP27 continuity check. Both DUT_5V and target 3V3 must be below the validated low thresholds for at least 500 ms after settling. Confirm absence of supply from UART, debug lines, another USB, battery, RTC and onboard probe. A missing VTREF wire, unexplained discharge or unqualified target profile means **unknown**. A power-off command or USB disconnect alone never counts.
5. Re-arm explicitly. Record timing, minima, peak and steady current, identity and boot evidence. Repeat with external source pulled during load, stuck SDA, hub reset, both host transports contending, host sleep and U7 watchdog. Verify PI ID bus recovery and detached-host limitations separately.

Pico 2 uses J4, J11, J6 and J7. Keep J7.4 insulated. SWD can reprogram a normal unlocked part without BOOTSEL. Proving hardware BOOTSEL entry is outside this harness. For Nucleo-H743ZI confirm the exact board revision and disconnect every onboard ST-LINK power, UART and debug driver that would contend. For a later [SparkFun ATP](https://learn.sparkfun.com/tutorials/micromod-all-the-pins-atp-carrier-board/hardware-overview) trial start with [STM32F405](https://learn.sparkfun.com/tutorials/micromod-stm32-processor-hookup-guide). Require a supplier-fitted SWD header or compatible preassembled adapter. Use the Cortex cable plus J6 for UART. Confirm processor mapping and reset, remove alternate supplies, check RTC retention and do not assume BOOT is accessible. Additional targets need their own supply, flash algorithm, recovery and cold-evidence tests.

## 4  Placement and assembly

Use the [fit sheet](fit-1to1.pdf) at actual size and [placement map](../../assembly/revD/placement.svg). In millimetres from the upper left, J3 / J4 / J14 mating centres lie at Y 12.150 / 28.3802 / 43.850. With 11.8 / 16 / 11.8 mm plug widths, nominal gaps are 2.33 and 1.57 mm. Test simultaneous insertion in both USB-C orientations, shell shoulders, cable bends and J14 near H4. J15 points upward. Confirm the shunt can be removed between J4 and K2 with power off. Check J13 cable clearance to J12, J7, J11 and the CSI ribbon before freezing coordinates.

Keep C's outline, 58 × 49 mounting centres and [Pi fit assumptions](../../design/mechanical.md). The cutout is X 44–49, Y 35–55. Verify an actual 12 mm gap, PoE, Ethernet, the USB stack, flex latch and Pi heat sink. J10 plus 73 low-profile parts are on the rear. Use round spacers. The nominal STEP screen excludes the Pi and mating hardware. Standard-library models in the review pictures are simplified, including J15. Do not derive height tolerances from a screenshot.

Before routing, resolve stack-up and 90 Ω differential geometry for UP, P1, MCU, P2, DN, P3 and AUX. Verify CC and ESD breakout, P3 vias at the rear gate, D3 on the rear, short USB paths and uninterrupted return. Keep R45/R46 by U7, review L1 dot, buck loop, the In1 void, crystal loading, ADC coupling, resistance and thermal rise on the power path. The test of pad-centre separation cannot prove routability. Do not create manufacturing outputs from this folder.

## 5  Cost for five fully assembled boards

Use [C's historical assumptions](../../analysis/cost.md) for comparison. No supplier quote, stock reservation, purchase or approval. Request complete double-sided JLCPCB assembly including through-hole and rear socket work. No hand soldering at home.

| Term for five | Calculation | USD |
|---|---|---:|
| Setup, stencils and feeder allowance | 67.54 + 50 × 1.53 | 144.040 |
| SMT and through-hole | 599 × 5 × 0.0016 + 73 × 5 × 0.0164 + 3.58 | 14.358 |
| Placement, packing, tooling | 0.96 + 16.42 | 17.380 |
| X-ray scenario | Same three packages as C, verify U27 and rear process | 12.300–24.600 |
| Material with historical price | 40 fitted placements per board | 70.0385 |
| J3, J14, U26, F1 | 5 × (2 × 0.84 + 2.00 + 0.06) | 18.700 |
| Other inherited parts | 120 placements scaled from 95 in C | 15.158 |
| PCB allowance | Four layers | 18.000 |

At NT$34/USD plus NT$800 logistics this gives a **partial planning subtotal of NT$11,339–11,757** before eight RFQ lines and any changed process charges. One additional US dollar of parts per board adds NT$170 for five. This exceeds the original NT$9,000 goal even before RFQs. Request prices on J11, J13, J15, J16, U27, R66, R70 and R79. The separate cap, leads, STDC adapter, PSU, target and Pi are outside PCBA. Verify actual 50-line sourcing, crystal spec, connector availability, J14 1.20 mm stakes, selective solder access, X-ray and component clearances. Preserve the owner review before any spend.

