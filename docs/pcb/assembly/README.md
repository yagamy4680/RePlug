# Stack and cable views

## Pi 4B with the RePlug fitted

![Front-left view of the 12 mm stack](stack.jpg)

Look along the front edge. The Pi supply remains below J5. J8, J6 and J7 open upward, with the two 4-pin connectors to the right. The left edge carries USB-C upstream and USB-A downstream. J11 is beside U7. J10 occupies the underside.

## Example with a Pico 2

![Cabled Pico 2 mounted in a conceptual contact cradle](pico2-wiring.jpg)

Follow the **cyan** cable from a Pi USB-A port around the rear to J3, then **amber** from J4 to the Pico 2 Micro-B port. **Violet** carries J6 UART and **red** carries J7 RUN and BOOTSEL to the contact cradle. The two bundles pass at different heights in the sketch. Route them away from the Pi supply cable, confirm strain relief and verify the TP6 waveform at the final length. The dark lead is the Pi supply. J5, J8 and J11 are open in this example.

## Dimensions

![Top view, connector coordinates and projected side view](placement.svg)

The drawing uses the Rev A board placements, nominal body outlines and actual header pad positions. Dashed boxes indicate courtyards. The lower section projects features from different depths onto one plane. These are CAD illustrations with simplified component bodies, Pi ports, target cradle, cable paths and plug envelopes. Only the board layout and the explicitly dimensioned features are design inputs. The renders do not establish interference clearance, contact location, minimum bend radius or manufacturing tolerance. The actual mating connectors and target probe need a physical fit test.

[Bench cable schedule](../../assembly/README.md) · [Mechanical decisions](../design/mechanical.md) · [繁體中文](../design/mechanical.zh-TW.md)
