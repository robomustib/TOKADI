# TOKADI: an open, button-programmable floor robot for inclusive primary education

[![DOI](https://zenodo.org/badge/github/1475938142.svg)](https://doi.org/10.5281/zenodo.24676886)

<p align="center">
  <img src="docs/images/tokadi-side.jpg" alt="TOKADI floor robot: green turtle-shaped robot with orange tyres and grey tactile buttons on its shell" width="640">
</p>

TOKADI is a low-cost floor robot that children program with six large tactile buttons, without a screen. It was designed, modelled and programmed by Mustafa Bilgin at the University of Duisburg-Essen (UDE), Germany, in the Erasmus+ project **Robots4Inclusion** (2023-1-DE01-KA220-HED-000154146, 2023–2026) and was used in the pilot classrooms of the project partners.

This repository holds everything needed to rebuild TOKADI:

| Project result | What it is | Where |
|---|---|---|
| **R4.2 Build files** | 3D print files (STL), 3D model, firmware, wiring diagrams, bill of materials | [`hardware/`](hardware), [`firmware/`](firmware) |
| **R4.3 Simulator** | TOKADI Robot Simulator, the digital twin for the browser | [`simulator/`](simulator) (code in a separate repository) |
| **R4.4 Assembly suitcase** | Contents list for a suitcase with all parts for one robot | [`docs/`](docs) |

The step-by-step assembly and the safe handling of the battery are described in the **Training Handbook** (Robots4Inclusion, Result R4.1), Module 2, available at [www.robots4inclusion.eu](https://www.robots4inclusion.eu).

## How children use TOKADI

| Button | Function |
|---|---|
| Forward | Drives one step forward (one beep, arrow on the LED matrix) |
| Left / Right | Turns on the spot (two or three beeps) |
| Record / Play | Starts recording a sequence of up to ten steps, ends it and plays it back |
| Delete | Clears the recorded sequence |
| Random card | Shows a random symbol on the LED matrix, for example as a game task |

A green and a red LED show whether TOKADI is recording or ready.

## Repository structure

```
hardware/
  3d-print/parts/        20 STL files: housing, shell, head, six buttons, rims, screws
  3d-print/tyres/        two tyre variants (separate licence, see below)
  3d-print/accessories/  hat, sunglasses, pen holder
  3d-print/giveaways/    small and middle TOKADI figures
  3d-model/              complete model (Blender, FBX)
  wiring/                four wiring diagrams (PDF)
  BOM.csv                bill of materials with quantities
firmware/
  TOKADI_Firmware_V1_9/  current Arduino sketch
  history/               earlier versions V1.6 to V1.8
simulator/               link and citation for the TOKADI Robot Simulator
docs/                    information sheets (R4.2, R4.3, R4.4) and photos
```

## Building a TOKADI

### 1. Print the parts

All parts were printed on FDM printers. Housing, shell, head, buttons, rims and screws are printed in PLA, the tyres in TPU. The STL files are in millimetres. The tyre files are about 59 mm in diameter and were scaled to 50 × 50 mm in the slicer for the project robots. Quantities are listed in [`hardware/BOM.csv`](hardware/BOM.csv).

| Group | Files |
|---|---|
| Body | `Body-Case-Grey` (underside, 164 × 129 mm), `Body-Shield-Green` (shell), `Body-Support-Shield`, `Body-Tail-Green` |
| Head | `Head-Green`, `Head-Eye-A-Black`, `Head-Eye-B-Black`, `Head-Cheek-Red`, `Head-Smile-Black` |
| Buttons | `Button-Forward`, `Button-Left`, `Button-Right`, `Button-Play`, `Button-Delete`, `Button-Random` |
| Drive | `Rim-Bearing` (2×), `Rim-Plug-Connection` (2×), tyres `Tire-A` or `Tire-B` (4×) |
| Fasteners | `Screws-Short`, `Screws-Long`, `Screw-Element` (holds LED matrix and buttons) |

### 2. Electronics

| Part | Quantity |
|---|---|
| Arduino Nano (USB-C) with Nano expansion board | 1 |
| 8×8 LED matrix with MAX7219 | 1 |
| Passive piezo buzzer | 1 |
| Motor driver MX1508 (dual H-bridge) | 1 |
| TT gear motor (DC) | 2 |
| Charging module TP4056 (USB-C) | 1 |
| 18650 Li-ion cell, 3.7 V | 1 |
| Momentary tactile push buttons | 6 |
| LEDs, green and red | 2 |
| Plug-in jumper cables | 1 set |

Pin assignment (as in the firmware):

| Function | Arduino pin |
|---|---|
| LED matrix DIN / CS / CLK | D12 / D13 / D11 |
| Piezo buzzer | D2 |
| Motor A (MX1508 IN1/IN2) | D9 / D10 |
| Motor B (MX1508 IN3/IN4) | D5 / D6 |
| Button forward / left / right / record-play | A0 / A1 / A2 / A3 |
| Button delete / random card | D7 / D8 |
| LED green / red | A5 / A4 |

The buttons switch to GND and use the internal pull-up resistors. The wiring diagrams in [`hardware/wiring/`](hardware/wiring) show the complete circuit and its three sub-circuits (power and motors, LED matrix and buzzer, buttons and LEDs).

Three assembly levels were used in the project: easy (pre-assembled parts), medium (plug connectors) and demanding (soldering and 3D printing).

### 3. Upload the firmware

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the libraries via *Tools → Manage Libraries*: **LedControl** by Eberhard Fahle and **MX1508** by Cheng Saetern.
3. Open `firmware/TOKADI_Firmware_V1_9/TOKADI_Firmware_V1_9.ino`.
4. Choose *Tools → Board → Arduino Nano* and the port. If the upload fails, choose *Tools → Processor → ATmega328P (Old Bootloader)*.
5. Click *Upload*.

### 4. Calibrate the drive

Motors and gearboxes differ from robot to robot. Each robot used in the project was therefore calibrated individually in three functions of the sketch:

| Function | What to adjust |
|---|---|
| `moveForward()` | Sign and speed of `motorA.motorGo()` and `motorB.motorGo()` (range −255 to 255) and `delay()` for the length of one step |
| `turnLeft()`, `turnRight()` | Speeds with opposite signs and `delay()` so that one press gives a 90° turn |

If TOKADI drives backwards or turns the wrong way, invert the sign of the affected motor.

## Safety

* Only adults solder, wire and charge. Children never handle the electronics or the battery.
* Never leave the 18650 cell charging unattended, never use damaged cells and check the polarity at B+ and B−.
* Keep small parts away from young children.

## TOKADI Robot Simulator (R4.3)

The digital twin runs in the browser at [robots4inclusion.eu/tokadi/game](https://robots4inclusion.eu/tokadi/game/). Its source code is maintained in [robomustib/TOKADIrobotSimulator](https://github.com/robomustib/TOKADIrobotSimulator) and archived on Zenodo: https://doi.org/10.5281/zenodo.18074727. See [`simulator/`](simulator).

## Assembly suitcase (R4.4)

<p>
  <img src="docs/images/assembly-suitcase-1.jpg" alt="Open assembly suitcase with a TOKADI robot and sorted parts" width="300">
  <img src="docs/images/assembly-suitcase-2.jpg" alt="Assembly suitcase with tyres, shell, head and electronics in compartments" width="400">
</p>

One suitcase holds all parts for one robot: printed parts, fasteners, electronics, puzzle symbols for the plug connectors and the guides. The contents list is in [`docs/R4I_R4.4_Assembly-Suitcase_EN_v3.pdf`](docs/R4I_R4.4_Assembly-Suitcase_EN_v3.pdf).

## Licence

Unless stated otherwise, the 3D models, STL files, firmware, wiring diagrams, documents and photos in this repository by Mustafa Bilgin are licensed under the **Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International Licence (CC BY-NC-SA 4.0)**, see [`LICENSE`](LICENSE) and https://creativecommons.org/licenses/by-nc-sa/4.0/.

Exceptions:

* **Tyres** (`hardware/3d-print/tyres/`): adaptations of the "Set of wheels for OpenRC Truggy" by Palmiga ([Thingiverse 526969](https://www.thingiverse.com/thing:526969)), licensed CC BY-SA. The adapted tyres are therefore licensed under **CC BY-SA 4.0**, see [`hardware/3d-print/tyres/LICENSE`](hardware/3d-print/tyres/LICENSE).
* **Wiring diagrams** (`hardware/wiring/`): the component graphics come from the [Fritzing](https://fritzing.org) parts library, licensed CC BY-SA 3.0. These graphics remain under CC BY-SA 3.0.
* **`pitches.h`** in the firmware folder is the note table from the Arduino *toneMelody* example (public domain).
* The Arduino libraries **LedControl** and **MX1508** are not included and keep their own licences.
* The **TOKADI Robot Simulator** code is published separately under the MIT licence.
* The EU emblem, the Robots4Inclusion logo and partner logos are not covered by these licences.

## How to cite

Bilgin, M. (2026). *TOKADI: Open hardware, firmware and build files of an inclusive floor robot* (Robots4Inclusion, Results R4.2 and R4.4) (Version 1.0.0) [Computer software and 3D models]. University of Duisburg-Essen. Zenodo. https://doi.org/10.5281/zenodo.24676886

Related: Bilgin, M. (2025). *TOKADI Robot Simulator: The Digital Twin for Inclusive Learning* (Version 1.0). Zenodo. https://doi.org/10.5281/zenodo.18074727

Citation metadata are in [`CITATION.cff`](CITATION.cff).

## Funding

<img src="docs/images/eu-cofunded.png" alt="Co-funded by the European Union" width="300">

Co-funded by the European Union. Views and opinions expressed are however those of the author(s) only and do not necessarily reflect those of the European Union or the German Academic Exchange Service (DAAD). Neither the European Union nor the granting authority can be held responsible for them.

Erasmus+ Cooperation Partnership in Higher Education (KA220-HED), project number 2023-1-DE01-KA220-HED-000154146, coordinated by Dr. Mustafa Bilgin at the University of Duisburg-Essen.
