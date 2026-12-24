# Stack and cable views

## Pi 4B port order

![Right side of Pi 4B with USB 2.0 at left, USB 3.0 in the middle and RJ45 at right under the 40-pin end](pi4b-ports.jpg)

**Looking into the sockets from the Pi's right edge**, the black USB 2.0 pair is on the left, the blue USB 3.0 pair is in the middle and RJ45 is on the right, next to the end of the 40-pin header. This close-up omits the data leads to show the openings.

**Looking down with the 40-pin row at the top**, the order down the right edge is RJ45, USB 3.0, then USB 2.0. See the [official top-view photograph](https://pip-assets.raspberrypi.com/categories/545-raspberry-pi-4-model-b/documents/RP-008344-DS-7-raspberry-pi-4-product-brief.pdf#page=2) and the [mechanical drawing](https://datasheets.raspberrypi.com/rpi4/raspberry-pi-4-mechanical-drawing.pdf). The [dimension sheet](placement.svg) uses the same top view.

## Pi 4B with the RePlug fitted

![Front-left view of the 12 mm stack](stack.jpg)

In this front-left view, the Pi supply remains below J5. RJ45 sits behind the two USB stacks along the right edge, beside the rear mounting post. J8, J6 and J7 open upward, with the two 4-pin connectors to the right. The left edge carries USB-C upstream and USB-A downstream. J11 is beside U7. J10 occupies the underside.

## Example with a Pico 2

![Cabled Pico 2 mounted in a conceptual contact cradle](pico2-wiring.jpg)

The **cyan** A-to-C data cable starts in the upper socket of the black USB 2.0 pair nearest the Pi power edge, loops outside the rear of the stack and ends at RePlug J3. This choice leaves RJ45 and the blue USB ports available. Test with an Ethernet cable installed and dress the USB loop clear of the latch. The **amber** cable goes from J4 to the Pico 2 Micro-B port. **Violet** carries J6 UART and **red** carries J7 RUN and BOOTSEL to the contact cradle. The two bundles pass at different heights in the sketch. Route them away from the Pi supply cable, confirm strain relief and verify the TP6 waveform at the final length. The dark lead is the Pi supply. J5, J8 and J11 are open in this example.

## Dimensions

![Top view, connector coordinates and projected side view](placement.svg)

The drawing overlays the 65 × 55 mm RePlug on the 85 × 56 mm Pi. The port centre positions and heights come from the Pi drawing. The shell depths are approximate. [Mechanical checks](../design/mechanical.md#pi-4b-right-edge) explain the coordinate conversion and limits. Dashed boxes indicate courtyards. The lower section projects features from different depths onto one plane. The short cyan mark at USB 2.0 shows the chosen cable exit. These are CAD illustrations with simplified component bodies, Pi ports, target cradle, cable paths and plug envelopes. Only the board layout and the explicitly dimensioned features are design inputs. The renders do not establish interference clearance, contact location, minimum bend radius or manufacturing tolerance. The actual mating connectors and target probe need a physical fit test.

[Bench cable schedule](../../assembly/README.md) · [Mechanical decisions](../design/mechanical.md) · [繁體中文](../design/mechanical.zh-TW.md)
