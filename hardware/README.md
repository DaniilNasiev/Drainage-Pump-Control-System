[English](README.md) | [Русский](README_RU.md)

# Hardware

[Full-resolution circuit drawing](controller-schematic.jpg) · Thesis figure 3.8, archived revision 2.0 drawing. The design separates a 12 V pump circuit and a buck-fed controller board. The photograph and drawing describe a laboratory prototype.

## Components

Adapted from thesis table 3.9. The power supply is identified in sections 3.6 and 5.1.

| Designator | Component | Quantity / value |
| --- | --- | --- |
| DD1 | DS3231 real-time clock | 1 |
| DD2–DD3 | DS18B20 digital temperature probe | 2 |
| DD4 | ESP32-WROOM-32 development board | 1 |
| DD5 | LCD2004 character display, I²C interface | 1, 20 × 4 |
| DD6 | LM2596 step-down module | 1 |
| HL1 | F5 SL3 indicator LED | 1 |
| K1 | JQC-3FF-S-Z relay module | 1 |
| M1 | Submersible pump | 1, 12 V |
| R1–R4 | CF-25 resistors | 4 × 4.7 kΩ, 0.25 W, 5% |
| SB1–SB16 | Matrix keypad | 1, 4 × 4 |
| SF1–SF2 | FCH21PDD05X horizontal magnetic float switches | 2 |
| Supply | B2L080ESB | 1, 12 V supply |

The separate archive parts list gives two resistors and a 4 W pump. Table 3.9 and the complete schematic identify four resistors. Verify the population and the pump nameplate on the physical prototype before purchasing parts.

## Logic connections

GPIO numbers below follow the [sketch](../firmware/APP/APP.ino). Figure 3.8 supplies the I²C assignments. GPIO numbers and board header positions are separate numbering systems.

| Signal | ESP32 GPIO | Interpretation |
| --- | --- | --- |
| SF1, lower float | 16 | HIGH at low-water stop |
| SF2, upper float | 17 | HIGH at high-water start |
| DS18B20 data | 4 | Shared 1-Wire bus, water at software index 0 and air at index 1 |
| I²C SDA / SCL | 21 / 22 | Shared RTC and LCD bus, LCD address 0x27 |
| Keypad rows 1–4 | 13, 14, 25, 27 | In sketch row order |
| Keypad columns 1–4 | 33, 32, 18, 19 | In sketch column order |
| Relay command | 26 | Sketch drives HIGH to request pumping |

The float pins are configured as plain inputs and the drawing shows external bias resistors. Verify probe identity, keypad connector order, relay polarity and module-level wiring on the actual build. Section 3.2 describes a temperature-bus pull-up, while the overall drawing depicts R3 in series with the data line. The archived drawing should be read alongside this discrepancy.
