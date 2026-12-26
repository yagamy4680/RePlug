[繁體中文](purpose.zh-TW.md)

# What RePlug should make possible

Connect a target once and let an engineer, a coding agent or a CI job repeat the firmware development cycle on real hardware. The operator should be able to leave the bench after setup and still obtain a trustworthy result when the target crashes, disappears from USB or fails to boot.

The first target is a Raspberry Pi Pico 2. The long-term goal is to reuse the same test process across MCU boards with different boot sequences and connector arrangements. Each new target would need its own validated electrical limits, adapter and recovery procedure.

## An ideal session

> Fix the intermittent startup failure. Reproduce it on the Pico 2, then show that the new build passes ten cold starts. Keep the first failure trace.

Ten runs illustrate a test request. The operator chooses the actual test and limits.

1. **Set up once.** An operator fits the fully assembled board, connects the Pico 2 and checks the cables and fixture. The Pi 4B has its own supply and remains reachable over the network.
2. **Reproduce.** The development host builds the original firmware. The Pi reserves the intended target, checks its identity and captures a baseline boot log, USB events and current. It preserves the first failure before trying recovery.
3. **Flash and exercise.** The Pi asks the RP2354A to isolate the target, control RUN and BOOTSEL and reconnect USB. The Pi verifies the selected boot device, transfers the candidate UF2 and checks that the expected firmware starts.
4. **Prove the result.** For each requested cold start, disconnect possible backfeed paths and verify power loss before restoring power. Check USB identity, the expected UART message and current against the test limits. If the required rail cannot be observed, report the cold start as unverified.
5. **Recover or stop.** A hung target should not remove the means to reset it. Preserve evidence, attempt only the authorised recovery and stop safely if the fault persists. Report a recovered failure separately from a clean pass.

The result should identify the source revision, image, target and test settings, followed by per-run timestamps, power readings, USB events, UART logs and recovery outcome. That evidence lets a developer or agent decide what to change next.

## Responsibility and current gaps

| Part | Intended role | Status in Draft B |
|---|---|---|
| Developer workstation, coding agent or CI | Build the image, choose the test, inspect results and decide on the next change. | Workflow goal. No runner or service is delivered. |
| Pi 4B | Stay online, identify the target, perform USB transfers, collect UART and request hardware actions. | Pin allocation proposed. Host control software is pending. |
| RP2354A on RePlug | Control one DUT power path, switch USB and UART, sink RUN and BOOTSEL and read the shunt independently of DUT firmware. | Six sheets and unrouted placement. Controller logic tested on a host model only. |
| Pico 2 and fixture | Make repeatable contact without manual soldering, including the TP6 boot contact. | GP27 senses Pico 3V3 in this draft. Sensor accuracy and fixture continuity are unverified. |

The acceptance test for a future revision is an observed hands-off run that includes a deliberately unresponsive target. A missing measurement, unsafe condition or failed recovery must be visible in the result. [A1–A4](../draft/revA/README.md#review-decisions) cover rail sensing, connector keying, cable access and the TP6 fixture. They have been [decided](../../review-revA.md) and incorporated in [Draft B](architecture.md). The fixture is a concept.

[Power design](power.md) · [Sequence](sequence.md) · [Cable plan](../../assembly/README.md)
