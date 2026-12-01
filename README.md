[English](README.md) | [Русский](README_RU.md)

# ESP32 Pump Controller

## Project Overview

A breadboard controller for a submersible drainage pump. At a scheduled time, the ESP32 reads two float switches and checks the temperature of both the water and the surrounding air. A relay switches the pump, a local display shows the readings, and an Android phone can monitor the controller over Bluetooth.

![Prototype with the ESP32 breadboard, LCD and matrix keypad](images/controller-bench.jpg)

## Master's Thesis

*Automatic Control System for Submersible Pumps in Drainage Wells* (2024). The study covers the drainage-well model, controller design, prototype assembly and bench tests. The temperature check addresses a practical problem in seasonal drainage: the water can be above freezing while the surrounding air is already cold.

## System Architecture

```mermaid
flowchart LR
    F[Upper and lower floats] -->|Digital inputs| E[ESP32]
    T[Water and air probes] -->|1-Wire| E
    K[4 × 4 keypad] --> E
    R[DS3231 clock] -->|I²C| E
    E -->|I²C| L[20 × 4 LCD]
    E -->|GPIO 26| S[Relay module]
    S --> P[12 V pump]
    E <-->|Bluetooth Classic serial| A[Android app]
```

![Electrical schematic showing the controller, sensor inputs, switching circuit and supply](hardware/controller-schematic.jpg)

## Hardware Components

The ESP32-WROOM-32 reads two DS18B20 probes on one bus and two horizontal magnetic floats on separate digital inputs. The DS3231 supplies calendar time. The prototype uses a JQC-3FF-S-Z relay module and an LM2596 converter. Reference designators, component values and GPIO assignments are in the [hardware notes](hardware/README.md).

## Operating Modes

| Mode | Start condition | Stop condition |
| --- | --- | --- |
| Scheduled | A stored date and minute match the clock, the upper float signals high water, the lower input is inactive and both temperature readings exceed 0 °C. | The lower float signals the low-water level during a normal pumping cycle. |
| Emergency response | The operator selects the mode. The floats control pumping independently of the clock and temperatures. | The lower float signals low water. The operator can exit the mode with `*`. |

The thesis reports postponing a cold start by one hour. The order of checks in the archived sketch affects which input combinations actually trigger that postponement. See the [control sequence and implementation limits](docs/control.md).

## Firmware

The [Arduino sketch](firmware/APP/APP.ino) is an original standalone source file. This archive version includes Bluetooth telemetry, an invalid-float-state message and RTC initialization. The exact revision flashed during the thesis tests is unknown. See the [firmware notes](firmware/README.md) for board requirements and libraries.

## Mobile Application

The Android interface was built in MIT App Inventor. It displays temperatures, last pump start, mode, pump state and schedule. The operator can request emergency mode over Bluetooth. The [App Inventor source project](mobile-app/Automatic_Pump.aia) is included. The [application notes](mobile-app/README.md) show the original connection, command and receive blocks.

## Prototype Photos

| Sensors on the bench | Phone and controller during operation |
| --- | --- |
| ![Two float switches and two temperature probes connected to the breadboard](images/level-and-temperature-sensors.jpg) | ![Android telemetry beside the controller LCD](mobile-app/screenshots/bluetooth-bench.jpg) |

## Testing and Results

The thesis reports a scheduled pump cycle that ended when the lower float closed, a cold-start test that moved a 14:05 entry to 15:05, and a level-only emergency-mode test. The Simulink study used a 3.5 m upper threshold and a 1.0 m lower threshold. Those values belong to the model. See the [test evidence and its limits](docs/testing.md).

## Repository Structure

| Directory | Contents |
| --- | --- |
| [firmware](firmware/README.md) | Original Arduino sketch and environment notes |
| [hardware](hardware/README.md) | Schematic, component list and connection table |
| [mobile-app](mobile-app/README.md) | App Inventor project, block diagrams and interface photos |
| [images](images/) | Controller and sensor photographs |
| [docs](docs/) | Control logic, test observations and simulation results |
