[English](README.md) | [Русский](README_RU.md)

# Firmware

[APP.ino](APP/APP.ino) is the original Arduino C++ sketch, copied byte for byte. Its archive name refers to the firmware variant that communicates with the phone. The Android block program is documented [separately](../mobile-app/README.md).

Open `APP/APP.ino` in Arduino IDE. The target is a classic ESP32 with Bluetooth serial support. The sketch includes the Arduino ESP32 core interfaces Wire, Preferences and BluetoothSerial, plus OneWire, DallasTemperature, LiquidCrystal_I2C, RTClib and Keypad. The archive does not specify a board profile, core version or library versions sufficient to reproduce a particular binary. Build and hardware verification are pending.

In `setup()`, the sketch starts the serial console at 115200 baud, initializes the probes, Bluetooth, clock and LCD, and displays the year-entry prompt. An RTC initialization failure stops execution. On first initialization with a clear NVS flag, it sets the RTC from the sketch compilation timestamp. The Preferences flag records that initialization. Schedule entries and the last start timestamp are kept in RAM.

The archive also contains a Bluetooth variant named `Pump_Automatic`, several `Final` variants and peripheral experiments. This selection uses `APP` because it includes the phone interface, RTC setup and explicit error reporting. No build record ties a particular sketch to the photographed demonstration.
