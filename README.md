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

[APP.ino](firmware/APP.ino) is a copy of the original Arduino IDE sketch for flashing the ESP32.

### Libraries

| Library | Role in the sketch |
| --- | --- |
| `OneWire`, `DallasTemperature` | Communicate over the 1-Wire bus and read the two DS18B20 temperature probes. |
| `Wire`, `LiquidCrystal_I2C`, `RTClib` | Communicate with the LCD2004 display and DS3231 real-time clock over I²C. |
| `Keypad` | Read schedule entries and commands from the matrix keypad. |
| `Preferences` | Store the clock initialization flag in nonvolatile memory. |
| `BluetoothSerial` | Send readings to the phone and receive commands over Bluetooth Classic. |

### Connecting to the app

In the [Android app](mobile-app/README.md), select the paired device `ESP32_Automatic_Pump`. The controller sends water and air temperatures, the last pump start time, operating mode, pump state and schedule. The emergency-mode button sends `*` to enter emergency mode from the waiting state or to exit it.

## Mobile Application

The Android application communicates with the ESP32 controller over Bluetooth. It displays water and air temperatures, the last pump start time, operating mode, pump state and schedule. The operator can enter and exit emergency mode from the phone.

### Application project

| File | Purpose |
| --- | --- |
| [Automatic_Pump.aia](mobile-app/Automatic_Pump.aia) | Source project. Open it in MIT App Inventor to edit the interface and application blocks. |
| [Automatic_Pump2.apk](mobile-app/Automatic_Pump2.apk) | Android installation package. Download the file to your phone and open it to install the app. |

### How the blocks work

**Bluetooth connection.** Opening the device list displays paired devices. Select `ESP32_Automatic_Pump`. Once connected, the app displays “Соединено с ESP32” (“Connected to ESP32”) and starts the receive timer.

![Blocks for selecting a device, connecting and starting the timer, figure 5.12](mobile-app/blocks/connect.png)

**Mode selection.** Pressing the emergency-mode button sends the character `*` to the controller. In the waiting state, this enables float-switch control independently of the schedule and temperatures. Press the button again in emergency mode to exit.

![Blocks for initializing the list and sending the mode command, figure 5.13](mobile-app/blocks/mode-command.png)

**Receiving measurements.** On each timer event, the app checks the connection and the number of available bytes. It splits the received text at commas. The first five fields supply the water temperature, air temperature, last start time, operating mode and pump state. The sixth field contains the schedule, with periods separating its entries.

![Blocks for parsing the message and updating the display, figure 5.14](mobile-app/blocks/receive-data.png)

### Application interface

**Before connection.** The button at the top connects to the server. Below it are the reading fields, schedule area and yellow emergency-mode button.

<img src="mobile-app/screenshots/android-screen.jpg" alt="Android application before connection, figure 5.15" width="260">

**During operation.** The photograph shows the phone beside the prototype display. After connection, the phone shows the readings received from the ESP32 and the schedule entered on the controller.

![Phone and controller display during operation, figure 5.17](mobile-app/screenshots/bluetooth-bench.jpg)

## Prototype Photos

<table align="center">
  <tr>
    <td colspan="2" align="center" valign="top">
      <a href="prototype-photos/control-unit-prototype.jpg"><img src="prototype-photos/control-unit-prototype.jpg" width="560" alt="ESP32, matrix keypad and LCD"></a><br>
      <strong>Control unit prototype</strong><br>
      <sub>ESP32, matrix keypad and LCD</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="prototype-photos/level-and-temperature-sensors.jpg"><img src="prototype-photos/level-and-temperature-sensors.jpg" width="320" alt="Float switches and temperature probes connected to the breadboard"></a><br>
      <strong>Temperature and level sensors</strong><br>
      <sub>Float switches and temperature probes connected to the breadboard</sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="prototype-photos/power-supply-lm2596.jpg"><img src="prototype-photos/power-supply-lm2596.jpg" width="320" alt="Power supply and LM2596 step-down converter"></a><br>
      <strong>Power supply</strong><br>
      <sub>Power supply and LM2596 step-down converter</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center" valign="top">
      <a href="prototype-photos/rescheduled-start.jpg"><img src="prototype-photos/rescheduled-start.jpg" width="210" alt="Updated start time on the controller display"></a><br>
      <strong>Rescheduled automatic start</strong><br>
      <sub>Updated start time on the controller display</sub>
    </td>
    <td width="50%" align="center" valign="top">
      <a href="prototype-photos/emergency-mode-display.jpg"><img src="prototype-photos/emergency-mode-display.jpg" width="210" alt="Sensor readings and operating mode on the LCD"></a><br>
      <strong>Emergency mode</strong><br>
      <sub>Sensor readings and operating mode on the LCD</sub>
    </td>
  </tr>
</table>

## Repository Structure

| Directory | Contents |
| --- | --- |
| [firmware](firmware/README.md) | Original Arduino sketch and environment notes |
| [hardware](hardware/README.md) | Circuit schematic and bill of materials |
| [mobile-app](mobile-app/README.md) | App Inventor project, block diagrams and interface photos |
| [prototype-photos](prototype-photos/) | Photographs of the control unit, sensors and power supply |
