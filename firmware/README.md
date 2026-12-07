[English](README.md) | [Русский](README_RU.md)

# Firmware

[Drainage-Pump-Control-System.ino](Drainage-Pump-Control-System/Drainage-Pump-Control-System.ino) is a copy of the original Arduino IDE sketch for flashing the ESP32. To open the sketch in Arduino IDE, keep the entire `Drainage-Pump-Control-System` folder and open the matching `.ino` file inside it.

## Libraries

| Library | Role in the sketch |
| --- | --- |
| `OneWire`, `DallasTemperature` | Communicate over the 1-Wire bus and read the two DS18B20 temperature probes. |
| `Wire`, `LiquidCrystal_I2C`, `RTClib` | Communicate with the LCD2004 display and DS3231 real-time clock over I²C. |
| `Keypad` | Read schedule entries and commands from the matrix keypad. |
| `Preferences` | Store the clock initialization flag in nonvolatile memory. |
| `BluetoothSerial` | Send readings to the phone and receive commands over Bluetooth Classic. |

## Connecting to the app

In the [Android app](../mobile-app/README.md), select the paired device `ESP32_Automatic_Pump`. The controller sends water and air temperatures, the last pump start time, operating mode, pump state and schedule. The emergency-mode button sends `*` to enter emergency mode from the waiting state or to exit it.
