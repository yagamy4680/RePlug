# Flash and debug over SWD from the Raspberry Pi's GPIO

A Raspberry Pi 4 can flash and debug the RP2354A on RePlug, or a Pico 2, with OpenOCD and two GPIO pins. No debug probe is needed.

**Status, 2026-12-26:** this method has not been tried on RePlug, which has not been built. The [Draft B schematic](pcb/draft/revB/schematic.pdf) connects the GPIOs directly to U7 and J11. Rev A lacks these connections. Disconnect J11 before Pi-driven SWD. Turn the DUT off before halting U7 because a halted CPU can leave an output asserted. A standalone Pico 2 trial uses a separate Pi setup with RePlug removed. The controller firmware is only a tested state machine so far, so it needs a Pico SDK project before there is a `replug.elf` to flash.

## Wiring

These are the default pins in Raspberry Pi's OpenOCD configuration.

| Signal | Pi GPIO | Pi header pin | RP2354A on RePlug | Pico 2 |
|---|---|---|---|---|
| SWDIO | GPIO24 | 18 | U7 pin 25, also J11.3 | SWDIO debug pin |
| SWCLK | GPIO25 | 22 | U7 pin 24, also J11.1 | SWCLK debug pin |
| GND | | 20 | GND, also J11.2 | GND debug pin |

- The target needs its own power. RePlug takes it from the Pi's 5 V, and a Pico 2 takes it from USB.
- Keep GPIO24 and GPIO25 free of other overlays and programs while OpenOCD runs.
- Never connect a debug probe to J11 while the Pi is driving these pins.

## OpenOCD

Use [Raspberry Pi's OpenOCD](https://github.com/raspberrypi/openocd/tree/sdk-2.2.0), which includes `interface/raspberrypi-swd.cfg` and `target/rp2350.cfg`. This guide was checked against its `sdk-2.2.0` branch.

If you build it yourself, pass `--enable-bcm2835gpio` to `configure`. The driver these pins need is off by default.

## Flash

Start at 1 MHz on a new board. The configuration file's default is 5 MHz.

```
openocd -f interface/raspberrypi-swd.cfg -f target/rp2350.cfg \
  -c "adapter speed 1000" -c "program replug.elf verify reset exit"
```

Only the target file changes for other chips:

| Chip | Target file |
|---|---|
| RP2354A, Pico 2 (RP2350) | `target/rp2350.cfg` |
| Pico (RP2040) | `target/rp2040.cfg` |
| STM32F0 | `target/stm32f0x.cfg` |

## Debug

Start OpenOCD without the `program` command, and leave it running:

```
openocd -f interface/raspberrypi-swd.cfg -f target/rp2350.cfg -c "adapter speed 1000"
```

In another terminal:

```
gdb-multiarch replug.elf
(gdb) target remote localhost:3333
(gdb) load
(gdb) monitor reset init
(gdb) break main
(gdb) continue
```

**Pausing the controller does not make its outputs safe.** At a breakpoint its pins hold their last state, so the Pico 2 may stay powered. Resetting the controller releases them.

## With a debug probe

This works on Rev A as drawn. Plug a Raspberry Pi Debug Probe into a Pi USB port and its 3-pin debug cable into J11, with RePlug powered:

```
openocd -f interface/cmsis-dap.cfg -f target/rp2350.cfg \
  -c "adapter speed 5000" -c "program replug.elf verify reset exit"
```

## How it works

OpenOCD creates the SWD signals itself from an ordinary program, which is called bit-banging. No extra kernel module or overlay is needed.

- **Pin access:** it maps the GPIO registers through `/dev/gpiomem`, which Raspberry Pi OS provides. Your user normally only needs to be in the `gpio` group.
- **Each bit:** it sets SWDIO and toggles SWCLK, with a short delay loop to set the speed. SWDIO becomes an input when the chip replies.
- **Timing:** the Pi generates the clock and the chip follows its edges. If Linux pauses OpenOCD, the clock stretches and the transfer resumes.

Flashing has four steps:

1. OpenOCD connects over SWD and halts the chip's cores.
2. It copies firmware data into the chip's RAM in blocks.
3. Code running on the chip erases the flash and writes each block.
4. OpenOCD verifies the result and resets the chip.

The chip does not need working firmware, so this can recover one that has crashed.

**Pi 5:** `raspberrypi-swd.cfg` works up to the Pi 4. A Pi 5 needs `interface/raspberrypi5-gpiod.cfg`, which is slower, at roughly 800 kHz for writes and 360 kHz for reads.

## Try it before RePlug exists

Wire a Pi 4 to a Pico 2's three debug pins as in the table above, power the Pico 2 over USB, and run the flash command with any Pico 2 `.elf` file. The Pico 2 uses the same chip family as the RP2354A, so this tests the same method.

## Further reading

- [Arm: debugging a Pico from a Raspberry Pi](https://learn.arm.com/learning-paths/embedded-and-microcontrollers/rpi_pico/debug/) uses the same pins on a Pi 3, 4 or 400.
- [Electronics Hub: programming a Pico with SWD](https://www.electronicshub.org/programming-raspberry-pi-pico-with-swd/) covers the wiring and flashing step by step.
- [Bare-metal STM32F051 from a Pi Zero](https://catch22eu.github.io/website/baremetal/openocd_sysfs_stm32) covers wiring and debugging, but gives no flash command.

No tutorial was found that flashes an RP2350 this way.
