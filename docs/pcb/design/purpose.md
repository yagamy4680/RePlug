[繁體中文](purpose.zh-TW.md)

# The remote test bench

A developer should be able to leave a Pico 2 connected once and ask a remote agent to reproduce a startup failure, change the firmware and prove the result on the same device. The Pi must remain reachable when the image hangs and the target disappears from USB.

For a successful run, identify the target, open a leased session, flash over the independent Pico Probe, record current and console output, remove power and prove discharge. Reapply power, identify the expected device on hub port 2 and rerun the test. Archive the image hash, board and session identifiers, timestamps, measured dwell, contact evidence, UART log and reset causes. No automatic restart after a fault.

Draft C specifies the hardware and tests the controller logic on a computer. The Pi service, firmware adapters, factory assembly, qualification and end-to-end recovery remain future work. [Direct wiring B](../../assembly/README.md) supports SWD by design. Hands-free forced BOOTSEL would need a separate TP6 fixture.
