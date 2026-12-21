<img width="2000" height="900" alt="image" src="https://github.com/user-attachments/assets/c7e5f6fb-62e4-4923-a764-59f9e7f16771" />


# flipper

Hello, a fellow student, like myself, you are probably having a hard time focusing to your work while using your phone to track the time you work and breaks. To fix this we created Flipper! (a seconds version of [flopper](https://github.com/FECstudios/flopper/blob/main/README.md)) a timer with a small watch like screen where you can:

 - View a summary of your important notifications
 - Track the time you study and have breaks
 - Have a satisfying gadget to look at
 - Focus harder with pomodoro and custom exam modes

## Gallery

<table align="center">
  <tr>
    <td align="center" width="33%">
      <img width="280" height="260" src="https://github.com/user-attachments/assets/352c4195-b00f-4f70-8a81-7e12422bfd40" />
    </td>
    <td align="center" width="33%">
      <img width="280" height="260" src="https://github.com/user-attachments/assets/6fac34a7-92dc-4271-ba37-7919363e15e1" />
    </td>
    <td align="center" width="33%">
      <img width="280" height="260" src="https://github.com/user-attachments/assets/dc3be931-5223-4dbc-87b9-14a4dbd594c6" />
    </td>
  </tr>
</table>


## Hardware

- Esp32 s3 super mini for compact design
- LED circular color screen
- Rotary encoder
- 4 buttons for satisfying clicking motion
- Rechargable 600 mah li-po battery
- TODO: offline and *online* modes
- vibration motor to really feel those alarms
- a custom pcb 👀

## STEPS TO REPLICATE

 1. Order the pcb from pcbway or any other supplier with the [gerber file](pcb/Gerber_flopperv2-pcb_PCB_flopperv2-pcb_2026-12-21.zip)
    (order in black.)
    
 2. Order all of the components in the [BOM](#bill-of-materials)
 3. [Solder all of the components](pcb/info.md)
 4. [Assemble the 3d printed parts](docs/assembly.md) of the design (good luck)
 5. flash the firmware (coming soon)

## Bill of materials

Quantities are for one Flipper. The PCB files use the name **Flopper V2**.

### PCB and electronics

| Qty | Component | Specification | Reference |
| ---: | --- | --- | --- |
| 1 | Custom PCB | Flopper V2 | PCB |
| 1 | Microcontroller | ESP32-S3 SuperMini | ESP |
| 1 | Round color display | GC9A01, 1.28″, 240 × 240 px, 7-pin (verify pin order) | LCD |
| 1 | Rotary encoder with push switch | EC11E15244G1 | SW1 |
| 2 | Momentary push buttons | Provisional count, see below | H2, H5 |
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

**Button count:** 5
