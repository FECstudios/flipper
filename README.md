<img width="2000" height="900" alt="image" src="https://github.com/user-attachments/assets/c7e5f6fb-62e4-4923-a764-59f9e7f16771" />


# flipper

Hello, a fellow student, like myself, you are probably having a hard time focusing to your work while using your phone to track the time you work and breaks. To fix this we created Flipper! (a seconds version of [flopper](https://github.com/FECstudios/flopper/blob/main/README.md)) a timer with a small watch like screen where you can:

 - View a summary of your important notifications
 - Track the time you study and have breaks
 - Have a satisfying gadget to look at
 - Focus harder with pomodoro and custom exam modes

## How to use it

- **Click** to start a 25-minute countdown on first boot. Later, a click from home repeats your last mode.
- **Twist** to browse Exam, Pomodoro, Break, Countdown and Stopwatch. Hold for 3 seconds to start the selected mode. A short click in the menu takes you back.
- **Hold and twist** to change a duration in 5-minute steps (5–95 minutes). From home this sets a quick countdown. Release, then hold again to start.
- **Click during a session** to pause or resume. Hold for 3 seconds to stop. The display counts the hold for you.

Pomodoro alternates focus sessions with 5-minute breaks. Exam, Break and Countdown count up after zero so you can see how far you went over. Stopwatch starts at zero.

**Prototype status.** The sketch compiles for ESP32-S3. The assembled hardware still needs testing. This version runs offline over USB. Vibration is disabled by default. Notification filtering, saved session history and daily goals on the poster are plans.

## Gallery

<table align="center">
  <tr>
    <td align="center" width="33%">
      <img width="280" src="https://github.com/user-attachments/assets/352c4195-b00f-4f70-8a81-7e12422bfd40" />
    </td>
    <td align="center" width="33%">
      <img width="280" src="https://github.com/user-attachments/assets/6fac34a7-92dc-4271-ba37-7919363e15e1" />
    </td>
    <td align="center" width="33%">
      <img width="280" src="https://github.com/user-attachments/assets/dc3be931-5223-4dbc-87b9-14a4dbd594c6" />
    </td>
  </tr>
</table>


| Assembled CAD render | Inside the dial |
| --- | --- |
| ![Lavender Flipper with a recessed round display](docs/assembled.png) | ![Encoder gear and rotating shell](docs/cutaway.png) |

| Populated board in CAD | PCB placement map |
| --- | --- |
| ![Encoder, regulator and components on the board](docs/pcb-model.png) | ![PCB component references](docs/board.png) |

**Before ordering the display:** H1 expects VCC, GND, RST, DC, MOSI, CLK and LED. The sketch uses no CS. The linked screen listing describes a typical CS pin instead of LED, so its price is a budget reference. Check the actual module labels before buying or wiring it. The encoder footprint takes a bare EC11, not a breakout board.

## Hardware

- Esp32 s3 super mini for compact design
- LED circular color screen
- Rotary encoder
- 4 buttons for satisfying clicking motion
- Rechargable 600 mah li-po battery
- TODO: offline and *online* modes
- vibration motor to really feel those alarms
- a custom pcb 👀

## Assembly instructions

[Open the illustrated guide](docs/assembly.md) · [Case parts](CAD/cad.md) · [Wiring](docs/assembly.md#4-wire-the-controls-and-display) · [Final checks](docs/assembly.md#7-final-checks-and-troubleshooting)

![Six printed parts with Fusion body names](docs/parts.png)

## Steps to replicate

1. **Check the parts first.** Compare the [BOM](#bill-of-materials) and [schematic](pcb/Schematic_flopperv2-pcb_2026-12-21.pdf) with your actual SuperMini, screen and switches. Check the header orientation before you order.
2. **Order the PCB.** Upload the [Gerber ZIP](pcb/Gerber_flopperv2-pcb_PCB_flopperv2-pcb_2026-12-21.zip) to PCBWay or another fab. Check both large holes and the round outline in the preview. I’d go with black 👀. The [PCB source](pcb/PCB_PCB_flopperv2-pcb_2026-12-21.json) and [schematic source](pcb/SCH_flopperv2-pcb_2026-12-21.json) open in EasyEDA.
3. **Print the [six case parts](CAD/cad.md).** Start with PLA, a 0.4 mm nozzle, 0.2 mm layers, three walls and 20% infill. Use the [STEP assembly](CAD/flopper%20V2.step) or [Fusion archive](CAD/flopper%20V2.f3z) to check fit. Try the USB plug and turn the gears before soldering.
4. **[Solder and wire the board](docs/assembly.md).** Start with the resistors and diode. Check for shorts and verify the display pin order before powering up. Leave the battery, H3 motor and H4 jumper disconnected for the first test.
5. **[Flash the sketch](firmware/Flipper/Flipper.ino).** In Arduino IDE select ESP32S3 Dev Module (Espressif 3.3.10). Install Adafruit GC9A01A 1.1.1, Adafruit GFX Library, Adafruit BusIO and RotaryEncoder 1.6.0 by Matthias Hertel. Connect USB, select your port, then Verify and Upload.
6. **Test before closing.** Check the backlight requirements in the guide. Try a start, pause and long hold. Fit the fixed switch bridge and moving screen carrier, keep wires clear of the ring gear and close from underneath. Press around the rim and check that each press registers once.

## Bill of materials

[Download the CSV](BOM.csv) for one Flipper. Estimated USB build cost is **825.21 TRY + 20.41 USD**. With the optional battery and foot the total is **962.37 TRY + 20.41 USD**. Prices mix supplier currencies and include a five-board PCB order. Shipping and additional taxes are excluded. Filament use is estimated. Verify stock, dimensions and pinouts before ordering. The PCB files use the name **Flopper V2**.

### PCB and electronics

| Qty | Component | Specification | Reference |
| ---: | --- | --- | --- |
| 1 | Custom PCB | Flopper V2 | PCB |
| 1 | Microcontroller | ESP32-S3 SuperMini | ESP |
| 1 | Round color display | GC9A01, 1.28″, 240 × 240 px, 7-pin (verify pin order) | LCD |
| 1 | Rotary encoder with push switch | EC11E15244G1 | SW1 |
| 2 | Momentary push buttons | 6 × 6 × 5 mm candidates, check bridge fit | H2, H5 |
| 1 | Vibration motor | Model and current rating to be confirmed | H3 |
| 2 | Female headers | ZL262-9SG, 1 × 9 | S1, S2 |
| 1 | Display header | YXY-PZ2.54-1X7PIN-DIPWZ, 1 × 7 | H1 |
| 4 | Pin headers | 1 × 2, 2.54 mm pitch | H2–H5 |
| 1 | Axial resistor | 330 Ω | R1 |
| 1 | Axial resistor | 10 kΩ | R3 |
| 2 | Ceramic capacitors | 100 nF | C1, C2 |
| 2 | Capacitors | 1 µF (verify lead spacing) | C3, C4 |
| 1 | NPN transistor | 2N2222A (verify pinout) | Q1 |
| 1 | Diode | 1N4148-35, DO-35 | D1 |
| 1 | Voltage regulator | MCP1700-3002E/TO, 3.0 V | U1 |

If your SuperMini comes without soldered pins, add two 1 × 9 male headers to fit S1 and S2.

### Enclosure and optional battery

| Qty | Part | Specification |
| ---: | --- | --- |
| 1 set | Printed enclosure and moving parts | PLA |
| 1 | Non-slip base ring | TPU, printed in one piece |
| 3 | Screws | M3 × 6 mm proposed. Check hole depth before ordering. |
| 1 | Optional LiPo battery | 603035, 600 mAh, CAD reference only. Power and charging circuit unverified. |

**Switches:** H2 and H5 are external inputs. The encoder also clicks. The sketch treats them as one control. Confirm the physical switch count against the bridge before buying. The optional TPU foot file and a verified battery circuit are still missing.

## Zine

[Open the A5 PDF](docs/zine.pdf) · [Original poster](docs/poster.png)

<img src="docs/poster.png" width="460" alt="Flipper poster by Kuzey. Less scrolling, more twisting." />

## Credits

Designed by Kuzey (@craftfec). AI assistance was used for firmware, CAD adjustments, documentation and scripts that rendered the CAD model and poster elements. The timer face in the render is a mockup.
