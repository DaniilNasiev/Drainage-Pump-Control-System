[English](control.md) | [Русский](control_RU.md)

# Control sequence

## Scheduled operation

1. Enter year, month, day, hour and minute on the keypad. During entry, A advances and B removes a digit. Once an entry is complete, A stores a schedule entry, B clears the schedule, C displays entries and D starts waiting for a match.
2. Compare the DS3231 date and minute against the stored entries. A match enters the pump-control loop. The nominal high-water start requires upper input HIGH, lower input LOW and both probe readings strictly above 0 °C.
3. Drive GPIO 26 HIGH and record the start timestamp. In the normal warm cycle the pump continues through the intermediate level until the lower float signals low water.
4. On the cold-deferral path, update the stored hour by one. On a completed cycle the sketch shifts the remaining schedule entries.

## Float states

The archive float worksheet gives this sequence as water rises and then falls. Values are digital levels read by the ESP32.

| Water position | Lower | Upper | Intended level action |
| --- | ---: | ---: | --- |
| At or below lower threshold | 1 | 0 | Stop an active cycle |
| Between thresholds | 0 | 0 | Retain the current pump state during the cycle |
| At upper threshold | 0 | 1 | Request a start subject to the selected mode |
| Contradictory inputs | 1 | 1 | Error condition in the sketch |

## Emergency response

In the waiting interface, a keypad or Bluetooth `*` enters the emergency loop. It samples the floats and bypasses the schedule and temperature gates. It continues to transmit temperatures and pump status. Another `*` exits that loop.

## Reading the archived implementation

- In `controlPump()` the low-temperature branch is attached to the outer float-state test. With the upper input active, the lower input inactive and the pump off, a cold reading can leave the loop waiting instead of reaching the one-hour deferral. When the pump is already running, the cold branch also precedes the lower-float stop branch. Pump shutoff under those combined conditions needs bench verification.
- The hour update uses modulo 24 without advancing the calendar date. A retry crossing midnight can leave a past entry.
- The both-active error branch switches the output LOW, sends an error and halts. Earlier branches can take precedence, including the lower-float stop when the pump is already running.
- Schedule arrays have 100 elements. Several loops include the index equal to the entry count. Operation at capacity needs verification.
- The code addresses probes by enumeration index. Confirm which physical probe is water and which is air after changing sensors.

The thesis provides an example seasonal timetable. Operators enter dated check times in the prototype. The sketch contains no preloaded seasonal calendar.
