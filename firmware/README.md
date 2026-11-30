# TOKADI firmware

| Folder or file | Content |
|---|---|
| `TOKADI_Firmware_V1_9/` | Current version V1.9: Arduino sketch and `pitches.h` |
| `history/TOKADI_Firmware_V1_6.ino` to `V1_8.ino` | Earlier versions, kept for documentation |

Board: Arduino Nano (ATmega328P). Required libraries, installed via the Arduino Library Manager:
**LedControl** (Eberhard Fahle) and **MX1508** (Cheng Saetern). `EEPROM.h` is part of the Arduino core.
The comments in the sketches are in German.

## Behaviour

* Forward, left and right drive one step immediately, with an arrow on the LED matrix and one, two or three beeps.
* Record/Play starts recording; up to ten steps are stored; a second press plays the sequence.
* Delete clears the sequence. Random card shows a random symbol for three seconds.

## Calibration

Each robot is calibrated in `moveForward()`, `turnLeft()` and `turnRight()`:
the values in `motorA.motorGo()` / `motorB.motorGo()` set direction (sign) and speed (0 to 255),
the `delay()` after them sets the length of a step or the angle of a turn. The robots of the
project partners were each flashed with their own calibrated copy of this sketch.

## Licence

Firmware by Mustafa Bilgin: CC BY-NC-SA 4.0. `pitches.h` is the note table from the Arduino
*toneMelody* example (public domain). The libraries keep their own licences.
