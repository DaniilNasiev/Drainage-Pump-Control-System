[English](README.md) | [Русский](README_RU.md)

# ESP32 Pump Controller

## Project Overview

The ESP32-based controller operates a submersible pump in two modes. Scheduled operation is designed to account for the risk of freezing and reduce energy consumption. At the scheduled time, the controller checks the water level and the temperatures of both the water and the surrounding air. It starts the pump when the start conditions are met. In emergency mode, the float switches control the pump.

The mobile app connects to the ESP32 over Bluetooth and displays the system status.

## Circuit Schematic

![Controller circuit schematic](hardware/controller-schematic.jpg)

## Bill of materials

| Designator | Component | Quantity / value |
| --- | --- | --- |
| DD1 | DS3231 real-time clock | 1 |
| DD2–DD3 | DS18B20 digital temperature probe | 2 |
| DD4 | ESP32-WROOM-32 development board | 1 |
| DD5 | LCD2004 character display, I²C interface | 1 / 20 × 4 |
| DD6 | LM2596 step-down module | 1 |
| HL1 | F5 SL3 indicator LED | 1 |
| K1 | JQC-3FF-S-Z relay module | 1 |
| M1 | Submersible pump | 1 / 12 V |
| R1–R4 | CF-25 resistors | 4 / 4.7 kΩ, 0.25 W |
| SB1–SB16 | Matrix keypad | 1 / 4 × 4 |
| SF1–SF2 | FCH21PDD05X horizontal magnetic float switches | 2 |
| Supply | B2L080ESB | 1 / 12 V |

## Operating Modes

The controller starts the pump when the start conditions are met. Table 1 gives an example schedule for checking these conditions in a sharply continental climate.

**Table 1 — Schedule for checking pump start conditions in a sharply continental climate**

| Month | Days of the month | Check times |
| --- | --- | --- |
| March | 1–10 | 12:00 |
| March | 11–20 | 12:00, 18:00 |
| March | 21–31 | 10:00, 15:00, 20:00 |
| April | 1–15 | 10:00, 15:00, 20:00 |
| April | 16–30 | 10:00, 16:00, 22:00 |
| May–September | Every day | 10:00, 16:00, 22:00 |
| October | 1–10 | 10:00, 15:00, 20:00 |
| October | 11–20 | 12:00, 18:00 |
| October | 21–31 | 12:00 |

Adjust the schedule for the local climate. When a scheduled start time matches the real-time clock, the controller checks the water level in the well and the temperatures of the water and surrounding air. Table 2 shows the start logic described in the thesis.

**Table 2 — Pump start conditions**

| Water level in the drainage well | Water and ambient air temperature | Controller action | Pump state |
| --- | --- | --- | --- |
| At the lower float switch | Any | Monitors water and air temperatures and tracks the water level until it reaches the upper switch. | Off |
| At the upper float switch | < 0 °C | Records the time of the last start attempt and the reason for cancellation. Defers the next attempt by one hour. | Off |
| At the upper float switch | > 0 °C | Records the pump start time. | Running |

## Firmware

The [Arduino sketch](firmware/APP.ino) is an original standalone source file. This archive version includes Bluetooth telemetry, an invalid-float-state message and RTC initialization. The exact revision flashed during the thesis tests is unknown. See the [firmware notes](firmware/README.md) for libraries and the Bluetooth connection.

## Mobile Application

The Android interface was built in MIT App Inventor. It displays temperatures, last pump start, mode, pump state and schedule. The operator can request emergency mode over Bluetooth. Download the [source project](mobile-app/Automatic_Pump.aia) to edit the app in MIT App Inventor or the [APK](mobile-app/Automatic_Pump2.apk) to install it on Android. The [application notes](mobile-app/README.md) show the original connection, command and receive blocks. [Phone and controller during operation](mobile-app/screenshots/bluetooth-bench.jpg).

## Prototype Photos

| Control unit prototype | Temperature and level sensors | Power supply |
| --- | --- | --- |
| ![Control unit prototype](prototype-photos/control-unit-prototype.jpg) | ![Temperature and level sensors](prototype-photos/level-and-temperature-sensors.jpg) | ![Power supply](prototype-photos/power-supply-lm2596.jpg) |
| Matrix keypad and LCD (Fig. 5.2b). | Sensors connected to the ESP32 on the breadboard (Fig. 5.2a). | Power supply and LM2596 step-down converter (Fig. 5.5). |

## Testing and Results

The thesis reports a scheduled pump cycle that ended when the lower float closed, a cold-start test that moved a 14:05 entry to 15:05, and a level-only emergency-mode test. The Simulink study used a 3.5 m upper threshold and a 1.0 m lower threshold. Those values belong to the model.

## Repository Structure

| Directory | Contents |
| --- | --- |
| [firmware](firmware/README.md) | Original Arduino sketch and environment notes |
| [hardware](hardware/README.md) | Circuit schematic and bill of materials |
| [mobile-app](mobile-app/README.md) | App Inventor project, block diagrams and interface photos |
| [prototype-photos](prototype-photos/) | Photographs of the control unit, sensors and power supply |
