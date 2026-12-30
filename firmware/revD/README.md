# RePlug D · USB and Pi control

[Hardware](../../docs/pcb/draft/revD/README.md) · [接線與限制](../../docs/pcb/draft/revD/README.zh-TW.md) · [Grant model](policy.c) · [Host tests](test_policy.c)

The C11 model implements the **command admission** decision for two transports. It has no access to USB, the Pi, GPIO, ADC or flash. The existing [C sequencer](../src/replug_sm.c) remains a separate reference for a Pico 2 on the host feed. Its single U15 output, J3 check and session matching are insufficient on D. These two programs have separate tests. Neither is a release image.

## P1 USB device and independent recovery

U7 uses one Full Speed device on U24 port 1. Keep this port alive during DUT cycling. Allocate a stable serial number per assembly. The following interface layout is proposed. USB endpoint numbers are per direction.

| Host function | Descriptor proposal | Boundary |
|---|---|---|
| WebUSB and native probe clients | IF0 CMSIS-DAP v2, vendor class, bulk OUT 1 / IN 1, 64 bytes, interface string containing CMSIS-DAP | PIO on GP16/17. Gate requests and resets by the arbiter, target identity, current owner and valid 3.3 V. SWD only. |
| Web Serial / normal VCP | IF1–2 CDC ACM with IAD, notification IN 2, bulk OUT 3 / IN 3 | UART1 GP20/21. CDC line coding sets the baud rate. Closing the port or toggling DTR must not toggle power or reset. |
| WebHID management | IF3 vendor usage page 0xFF31, usage 1, interrupt OUT 4 / IN 4, 64 bytes, no report ID | One control task also handles Pi I²C1 target 0x2A. Do not tunnel power commands through DAP, keyboards or a serial escape. |

Use the composite parent on Windows. Bind **only IF0** to WinUSB using a Microsoft OS 2.0 function subset. Verify HID and CDC class drivers stay bound after reconnect. Test on clean Windows and macOS profiles using Chrome over HTTPS with an explicit device picker per API. Keep the data on-device and the browser client local to the session. No VID/PID allocation, descriptors, Web app, driver installation claim or Windows/macOS test is part of this draft.

Use [debugprobe](https://github.com/raspberrypi/debugprobe) as the PIO / CMSIS-DAP / CDC reference. Port to the custom RP2354A and preserve the supervision loop. Review [probe-web](https://github.com/beriberikix/probe-web) direct WebUSB mode with the needed target definitions compiled into WASM. Verify the selected target, flash algorithm, dual-core attach and image verification. For SWD logs use a target RTT buffer and attach without reset. A generic printf, USB CDC or SWO stream does not create an RTT buffer. P1 and P2 may both enumerate as ROM boot devices. Match port path, identity and session before writing. No ST-LINK identity, SWO decoder or vendor-specific tool support is assumed.

## Command proposal v1

Use one 16-byte little-endian command per I²C write. For HID pad the same command to 64 bytes with zeroes. Bytes are offsets in the payload. WebHID reportId is 0. A device task should serialize requests, timestamp sensor snapshots and advance the independent watchdog. Never wait for SWD transfers, CDC backpressure or browser timers before checking faults.

| Offset | Request | Meaning |
|---|---|---|
| 0, 1 | Version, opcode | 1. Opcodes 0 STATUS, 1 CLAIM, 2 RENEW, 3 ARM, 4 ATTACH, 5 OFF, 6 CLEAR |
| 2, 3 | Argument, reserved | ARM 1 for J3 or 2 for J14. ATTACH route mask. Otherwise zero. Byte 3 always zero. |
| 4–7, 8–11 | Generation, sequence | Read generation before claiming. Use strictly increasing nonzero sequence numbers within a claim. |
| 12–13, 14–15 | Requested mA, reserved | Only ARM accepts a nonzero current. Bytes 14–15 zero. |

The proposed 16-byte response carries version, result, owner, route mask, generation, echoed sequence, selected source, fault bit and the granted mA as two bytes. STATUS telemetry for raw ADC, both rails, signed current, first fault, cold evidence and counters needs a separate versioned read page. The current test model returns enums and internal state. Wire responses, a boot-unique generation seed and transport drivers are pending. A lease identifies a transport within a boot. It cannot authenticate a process or prevent an old command from a prior boot without that seed.

* Both transports may read STATUS or request OFF. OFF never clears a fault. A single owner may change state. Start with outputs inactive and the sequencer in a confirmed off state. Renew every 500 ms against a 2,000 ms deadline. Treat missed renewals as loss of control, including a sleeping browser tab.
* ARM grants at most the locally authorised current and 300 mA. The physical J16 position must be declared with power off. GP28 senses J14 voltage only. A higher ceiling requires measured hardware limits, a new policy and a sequencer review. The comparator and K2 do not enforce the software limit.
* ATTACH mask bits 0, 1, 2, 3, 4 select J11 SWD, J13 SWD, CDC, Pi UART5, external service mode. Mask 0 isolates. Choose one SWD leg and one UART owner at most. Service mode excludes all internal debug and UART routes. Require SYS5 budget before granting service. With the Pi absent block UART5. For J13 plus UART, use the J13 pair or a mapped 10-way adapter plus J6, never two UART drivers.
* A grant is permission only. The sequencer must check real power, VTREF and confirmed isolation. Open OE before changing selects. If service is granted, switch GP23 first then close U31 after settling. Disable P3 before cold proof. A power-cycle macro uses OFF, recorded discharge proof, fresh CLAIM, ARM and ATTACH. An OFF acknowledgement alone cannot prove discharge. See the [power acceptance procedure](../../docs/pcb/draft/revD/engineering.md).
* On lost control revoke all grants. First open data paths, release sinks, inhibit both feeds and service power, then open K2 after decay or a bounded fault delay. Preserve first cause across resets and refuse to restart automatically. The device must enforce these rules for native DAP clients too. Pi I²C6 can reset U24 or U7 independently. A detached PC cannot recover a hung controller through its own HID interface.

## Reproduce on a host

Run from the repository root with a C11 compiler and UBSan. Assertions must be enabled.

~~~sh
cc -std=c11 -Wall -Wextra -Werror -Wconversion -Wshadow -fsanitize=undefined -fno-sanitize-recover=all \
  firmware/revD/policy.c firmware/revD/test_policy.c -o /tmp/d-policy
/tmp/d-policy
~~~

[Recorded tests](../../docs/pcb/draft/revD/checks/policy.txt) cover both owners, replay in-session, expiry over timer wrap, loss of reference or supply, power budget changes, fault handling, framing and all 256 masks. They do not exercise an RP2354A or any real USB stack.

