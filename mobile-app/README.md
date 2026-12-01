[English](README.md) | [Русский](README_RU.md)

# Mobile application for pump control

The Android application communicates with the ESP32 controller over Bluetooth. It displays water and air temperatures, the last pump start time, operating mode, pump state and schedule. The operator can enter and exit emergency mode from the phone.

## 1. Application project

| File | Purpose |
| --- | --- |
| [Automatic_Pump.aia](Automatic_Pump.aia) | Source project. Open it in MIT App Inventor to edit the interface and application blocks. |
| [Automatic_Pump2.apk](Automatic_Pump2.apk) | Android installation package. Download the file to your phone and open it to install the app. |

## 2. How the blocks work

**Bluetooth connection.** Opening the device list displays paired devices. Select `ESP32_Automatic_Pump`. Once connected, the app displays “Соединено с ESP32” (“Connected to ESP32”) and starts the receive timer.

![Blocks for selecting a device, connecting and starting the timer, figure 5.12](blocks/connect.png)

**Mode selection.** Pressing the emergency-mode button sends the character `*` to the controller. In the waiting state, this enables float-switch control independently of the schedule and temperatures. Press the button again in emergency mode to exit.

![Blocks for initializing the list and sending the mode command, figure 5.13](blocks/mode-command.png)

**Receiving measurements.** On each timer event, the app checks the connection and the number of available bytes. It splits the received text at commas. The first five fields supply the water temperature, air temperature, last start time, operating mode and pump state. The sixth field contains the schedule, with periods separating its entries.

![Blocks for parsing the message and updating the display, figure 5.14](blocks/receive-data.png)

## 3. Application interface

**Before connection.** The button at the top connects to the server. Below it are the reading fields, schedule area and yellow emergency-mode button.

<img src="screenshots/android-screen.jpg" alt="Android application before connection, figure 5.15" width="260">

**During operation.** The photograph shows the phone beside the prototype display. After connection, the phone shows the readings received from the ESP32 and the schedule entered on the controller.

![Phone and controller display during operation, figure 5.17](screenshots/bluetooth-bench.jpg)
