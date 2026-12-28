[繁體中文](architecture.zh-TW.md)

# Draft C · Power, recovery and control

[B review](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8080668405) · [C1–C4](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134249733) · [A4 superseded](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134596129)

The two owner comments take precedence over the independent review. Direct wiring B supersedes the earlier cradle requirement. The two reset requests use the ID bus so that a stalled U7 holding HOST_SCL low cannot block its own reset.

~~~mermaid
flowchart TD
  P["Pi 4B"] -->|USB to J3| H["U24 hub"]
  H -->|P1| M["U7 RP2354A"]
  H -->|P2 via U20| D["J4 · Pico 2"]
  P -->|USB| T["Pico Probe"]
  T -->|SWD| D
  P <-->|I2C1 / UART3 / SWD| M
  P <-->|UART5 via U21| A["J6 · target UART"]
  M -->|GP6 / GP7| W["U15 + K2"]
  V["J3 VBUS"] --> W
  W -->|RS2| D
  M <-->|J7| S["RUN + SENSE"]
  P -->|I2C6 · GPIO0/1| I["ID_SD / ID_SC"]
  I --> X["U26 · 0x20"]
  I --> E["U9 · 0x50"]
  I --> J["J9 sensor"]
  X -->|Q4 + R63| H
  X -->|Q5| M
~~~

| Decision | Implementation |
|---|---|
| B1 | U7 alone commands U15 and K2. J4 and J8 share DUT_5V. The Pi resets components through U26. No PRTPWR or OCS control. |
| B2 | Keep the 65 × 55 mm outline, notch and edge connector positions. J6 and J7 stay separate. |
| B3 | Watchdog and brownout enter latched Fault. Off-window evidence requires two calibrated probe responses and at least 500 ms of low rails. |
| C1 | Remove J11. Pi GPIO24/25 drive U7 SWD. Backup TP9/TP10 near TP3. No series resistors from the withdrawn RB-14 proposal. |
| C2 | J9 shares GPIO0/1 with U9 and U26. R10/R11 are the sole board pull-ups. GPIO22/23 are NC. F1 protects only the supply. |
| C3 | U26 GP0 controls Q4 through its gate, GP1 controls Q5. R63 is in the hub drain path. Both gates default low. |
| C4 | One 13-hole J12 on the right edge with no supply or ground. Use TP5 as reference. |
| A4 | No cradle purchase or design in C. The Pico Probe recovers the DUT. Insulate J7.4 and disable forced BOOTSEL. |

The Pi ID pins are shared deliberately. This forfeits HAT compliance. A bad sensor can defeat both resets and EEPROM discovery. Keep boot configuration local and follow the [recovery procedure](../../assembly/README.md). The USB hub advertises controls it cannot enforce. Read actual DUT status through U7.

[Review coverage and handoff](handoff.md) · [Pin tables](signals.md) · [Power](power.md) · [State machine](sequence.md) · [Geometry](mechanical.md)
