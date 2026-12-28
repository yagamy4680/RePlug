[繁體中文](README.zh-TW.md)

# Direct bench wiring and recovery

[![B · Direct leads](../pcb/assembly/revC/wiring-b.svg)](../pcb/assembly/revC/wiring-b.svg)

## Cable schedule

Use headers installed at the factory, a keyed target DEBUG connector, pre-crimped leads and a matching SWD adapter. The probe here is a headered Pico running debugprobe on Pico, with the default pin mapping. Match signals if using a different CMSIS-DAP probe. ST-LINK-V3 is for STM32 targets only.

| From / 來源 | Pin or cable / 線材 | To / 目的 |
|---|---|---|
| Pi 4B | USB-C PSU | Pi power |
| Pi header | 1–40 ↔ 1–40 | J10 rear socket |
| Pi USB 2.0 A | A to C, USB 2.0 data | J3 |
| J4 | USB-A to Micro-B, 5 V + data | Pico 2 USB |
| J6.1 / J6.4 | GND / GND | Pico 3 / 8 |
| J6.2 | DUT_RX | Pico 2 (GP1 RX) |
| J6.3 | DUT_TX | Pico 1 (GP0 TX) |
| J7.1 | GND | Pico 13 |
| J7.2 | RUN_LOW | Pico 30 (RUN) |
| J7.3 | TARGET_3V3 | Pico 36 (3V3 OUT) |
| J7.4 | BOOT_LOW | B · NC, insulated / 懸空絕緣 · A · TP6 |
| Pi second USB-A | USB data | Pico Probe Micro-B |
| Probe 4 (GP2) / 3 / 5 (GP3) | SWCLK / GND / SWDIO | DUT DEBUG 1 / 2 / 3 |
| J5 optional | 1 NC, 2 RX, 3 TX, 4 GND, 5 NC | CP2102 TXD → 2, RXD ← 3, GND ↔ 4 |
| J9 optional | 1 GND, 2 SENS_3V3, 3 SDA, 4 SCL | 3.3 V sensor |
| J8 / J12 | AUX / GPIO | Leave open / 本版不用 |

Before power, verify continuity and label each SH cable. J6, J7 and J9 fit the same plug. Never infer power by wire colour. A red pin 2 can be RX or RUN. A former J7 ground lead on pin 3 would short Pico 3V3. Retire it. Fit the CSI ribbon first, install 12 mm spacers, lower J10 straight onto the header and check contact depth before tightening. Fit J3, J4, J6 and J7 before the optional dongle. Keep J7.4 individually insulated. Never connect the probe UART or supply. If SWD backfeeds the DUT, release it or unplug it. A floating J7.3 also reads low. Confirm continuity while off.

## Host setup and ownership

1. Store the required overlays in the active Pi boot `config.txt` even if U9 is programmed. Enable I²C1 on GPIO2/3 and `dtoverlay=i2c6,pins_0_1`. Do not enable `i2c_vc` or `i2c0`. Enable UART3 and UART5 without flow control. Preserve the Linux console on GPIO14/15. Verify the running pin mux, bus numbers and Bluetooth settings.
2. Claim U26 exclusively at 0x20. On **every** host start clear OLAT (0x0A ← 0x00), then write IODIR (0x00 ← 0xFC). Read back both before granting any session. Initial inputs float low through R61/R62. A Pi reboot can leave a reset asserted. On write or readback failure inhibit tests. GP0 high pulls hub reset low through Q4/R63. GP1 high pulls U7 RUN low through Q5. Preserve the other bit on any change. Deassert deliberately and verify rails and enumeration before proceeding.
3. U9 owns 0x50. No J9 sensor may use either address. R10 and R11 are 3.9 kΩ each. Check parallel sensor pull-ups, cable capacitance and rise time. A stuck sensor can prevent EEPROM boot discovery and both resets. Stop tests, attempt an I²C bus clear, then power down and unplug the sensor if it persists. While blocked, only Pi SWD remains for U7 recovery. The hub has no independent reset path. Verify repeated U26 transactions while streaming CSI video.
4. Keep J4 off until the hub enumerates. Port-off and `uhubctl` do not switch J4. Use U7, U13 and SENSE as the authority. Record any reset of the hub, invalidate the run, recover over the header, recheck identities and require explicit acknowledgement before a new session. Disable autosuspend for this hub or qualify overnight resume.
5. Use SWD to flash and recover a hung Pico. Forced BOOTSEL is disabled. UF2 needs cooperating firmware or manual button operation. A host acknowledgement clears a fault only after safe readings. It never grants a new start. See [state timing](../pcb/design/sequence.md).

## A · Concept only

[Alternative wiring](../pcb/assembly/revC/wiring-a.svg) would use two straight-through SH leads, sockets and a TP6 spring contact. Keep the debug and USB connectors clear. No fixture is included.

[Pi overlays](https://github.com/raspberrypi/firmware/blob/master/boot/overlays/README) · [Probe firmware pins](https://github.com/raspberrypi/debugprobe/blob/master/include/board_pico_config.h) · [Keyed debug connector](https://pip-assets.raspberrypi.com/categories/885-raspberry-pi-debug-probe/documents/RP-008189-DS-1-debug-connector-specification.pdf) · [Pico 2](https://datasheets.raspberrypi.com/pico/pico-2-datasheet.pdf)
