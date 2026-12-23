# Flipper assembly and setup guide

Flipper is a USB-powered study timer prototype built around an ESP32-S3 SuperMini, a round display and a rotating shell. The PCB and Fusion files use the earlier name **Flopper V2**.

[Parts list](../README.md#bill-of-materials) · [Case parts](../CAD/cad.md) · [PCB files](../pcb/info.md)

> **Build status**
> This guide uses the December 21 PCB and the Fusion model. The assembly sequence still needs a physical test. Gerbers are in the PCB folder. The [six rigid parts](../CAD/cad.md) are available. See the [firmware](../firmware/Flipper/Flipper.ino). The optional TPU ring is not included. Keep the LiPo disconnected. Charging and protection are unverified.

## 1. Prepare the parts

Gather a soldering iron, solder, flush cutters, a multimeter, calipers, flexible insulated wire, a suitable screwdriver and a USB-C data cable. Check the [BOM](../README.md#bill-of-materials) before ordering.

| Fusion body | Function |
| --- | --- |
| F bottom | Removable bottom cover |
| F upperbottom | Stationary lower housing |
| F Button Bridge | Fixed support for the switches |
| F innergear | Small gear on the encoder shaft |
| F top | Moving display carrier |
| F turnpart | Rotating outer shell with internal gear teeth |

Print the rigid parts in PLA. A starting profile is a 0.4 mm nozzle, 0.2 mm layers, three walls and 20% infill. Print the continuous foot ring separately in TPU. Check the fit on your printer before committing to a full set.

**Count the switches first.** The BOM lists two external switches. The bridge draft has three positions, and the EC11 encoder has its own push switch. H2 and H5 provide two independent external inputs. Decide which switches should trigger the same action before wiring them.

![Six Fusion bodies, shown at different scales](parts.png)

## 2. Dry-fit the mechanism

![The lime encoder gear engages the teeth inside the purple shell](cutaway.png)

The left side shows the gears. The timer face on the right is a mockup.


1. Remove supports and trim any first-layer ridges from mating edges. Clear loose plastic from the gear teeth.
2. Place the PCB, sockets and ESP32 in the lower housing without soldering. Insert an unplugged USB-C cable to check that the plug seats fully.
3. Match the ESP32 pins marked 5V, GND and 3V3 to S2 pads 1, 2 and 3 respectively. Check the actual module markings, especially when viewing the PCB from below. Stop if the order differs.
4. Temporarily fit the encoder, small gear and rotating shell. Turn the shell through a full revolution. The gears should stay engaged without binding, including while the top is pressed.
5. Seat the bridge on the stationary housing. The switches should face the moving display carrier. Check that the carrier presses the switch plungers without concentrating force on the display glass.
6. Remove the electronics for soldering. Keep the parts unglued until the press and rotation tests pass.

## 3. Solder the PCB

![PCB component locations with H1 at the top and S1 and S2 at the bottom](board.png)

Square markers identify pad 1 where numbered. This map shows locations only. Check the [schematic](../pcb/Schematic_flopperv2-pcb_2026-12-21.pdf) for connections.

Disconnect all power. Work from the lowest components to the tallest. Check each part against its PCB reference before soldering.

| Order | Parts | Check before soldering |
| --- | --- | --- |
| 1 | R1 330 Ω, R3 10 kΩ | Measure each resistor and match its label. |
| 2 | D1 1N4148 | The striped cathode connects to the same net as H3 pin 1. |
| 3 | C1 and C2 100 nF, C3 and C4 1 µF | If polarized, C3 positive goes to 3V3 and C4 positive goes to H3 pin 1. |
| 4 | U1 MCP1700-3002E/TO | PCB pads 1 GND, 2 input, 3 output. Verify the package pinout. |
| 5 | Q1 2N2222A | PCB pads 1 collector, 2 base, 3 emitter. Check the exact transistor variant. |
| 6 | S1, S2 and H1–H5 | Tack one pin, check alignment, then solder the remaining pins. |
| 7 | SW1 EC11 | Seat the encoder flat and solder its mounting tabs. |

Inspect both sides for solder bridges. With power off and the ESP32 and display removed, verify continuity between S2 pin 2 and H1 pin 2. Check for a persistent short between 3V3 and GND. Resolve any short before connecting USB.

## 4. Wire the controls and display

Follow PCB pad numbers and module labels. S1 and S2 numbers below refer to physical header pads, not GPIO numbers.

| Connector | Pin assignments | Purpose |
| --- | --- | --- |
| H1 | 1 VCC (3V3), 2 GND, 3 RST, 4 DC, 5 MOSI, 6 CLK, 7 LED | Seven-pin round display |
| H2 | 1 S1 pad 9, 2 GND | First external button input |
| H5 | 1 S1 pad 5, 2 GND | Second external button input |
| H3 | 1 M+, 2 M− | Vibration motor |
| H4 | 1 S2 pad 4, 2 H1 pin 7 | Display backlight link |

- **Buttons.** Use continuity mode to find two terminals that connect only while pressed. Solder flexible leads before mounting the switches. Normally open switches can share an input in parallel if they should perform the same action. Firmware cannot distinguish switches on that shared input.
- **Backlight.** Leave H4 open initially. Check the display documentation to determine whether LED is a logic input or a power pin. Only fit a jumper if the module supports direct GPIO control within the pin’s electrical limits. The screen may appear dark with H4 open.
- **Motor.** Leave H3 disconnected until the motor voltage and startup current have been checked against the regulator and driver ratings. Q1 switches M−. Connecting it directly to ground bypasses that control.
- **Cable routing.** Leave enough slack for the display carrier to move down. Keep the cable away from the rotating shell and both gears.

## 5. Power up and load firmware

1. With USB disconnected, fit the ESP32 in the verified orientation. Keep the display and motor disconnected for the first voltage check.
2. Connect USB. Set the multimeter to DC volts and use S2 pad 2 as ground. Expect approximately 3.3 V at H1 pin 1 and 3.0 V at U1 pin 3. Disconnect power and inspect the board if either reading is unexpected.
3. Unplug USB before connecting the verified display and buttons.
4. Obtain the firmware for this PCB revision. Check its display, encoder, button and motor pin assignments against the board. Use the board target, library versions and upload instructions supplied with that release. See [Arduino setup](../README.md#steps-to-replicate).
5. Reconnect the USB data cable, select the device port in the firmware tool and upload. Keep the case open for the checks below.

| Test | Expected result |
| --- | --- |
| External buttons | With internal pull-ups enabled, each input reads HIGH at rest and LOW when pressed. |
| Encoder | Turning left and right produces opposite directions. The shaft switch and external buttons share one action in this sketch. |
| Display | The test screen appears with the expected orientation when the backlight is correctly configured. |
| Motor | After verifying compatibility, power down, connect H3, restart and run a brief vibration test. The ESP32 should stay running. |

## 6. Close the enclosure

1. Unplug USB. Seat the PCB in the stationary housing and check the USB-C opening again. Secure the motor in its fixed recess if fitted.
2. Fit the switches to the bridge. Support the switch bodies while leaving the plungers free to move.
3. Align the small gear with the encoder shaft. Seat the display in the moving carrier, support it around its perimeter and route the cable through the stationary side.
4. Engage the shell’s internal teeth with the small gear. Check that the retaining lip catches the mating shoulder and that rotation does not wind up the display cable.
5. Hold the bottom cover in place and test the action by hand. For the bottom-fastened version, start all screws from underneath and tighten them gradually in turn. Three M3 × 6 mm screws are a proposed size. Measure the cover thickness and available thread depth first. The tips must clear the PCB.
6. Run the final checks before pressing the removable TPU ring into its groove.

## 7. Final checks and troubleshooting

- [ ] Turn the shell fully in both directions. Check for rubbing, skipped teeth and cable tension.
- [ ] Press at eight evenly spaced points around the rim. Each press should produce one event and the top should return freely.
- [ ] Rotate the shell a quarter turn and repeat. If a dead spot stays in the same place, inspect bridge alignment and switch height. If it follows the shell, inspect the underside of the rotating part.
- [ ] If a press counts twice, log the encoder switch and external inputs separately. When several contacts represent one press, wait for all of them to release before accepting the next press.
- [ ] Check that the top moves freely with USB connected. A gentle upward pull should leave the shell captured.
- [ ] Fit the TPU ring and confirm that the base sits level.

**To reopen the case**, unplug USB, lift out the TPU ring and remove the bottom fasteners. Support the assembly while disconnecting cables. Release the retainer before lifting the outer shell.
