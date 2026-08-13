# MCU-Based Intelligent Eyesight Protection Device

This repository contains the open-source version of my undergraduate graduation project: an intelligent desk lamp system designed to help protect eyesight.

The project is based on a C52/8051 microcontroller. It uses ultrasonic distance measurement to detect whether the user is too close to the desk lamp, reads ambient light through an ADC module, displays status on an LCD1602 screen, and controls LED brightness with PWM.

## Project Overview

- Project type: Undergraduate graduation design
- Original title: MCU-based intelligent eyesight protection device
- MCU platform: C52 / 8051 series microcontroller
- Language: C
- IDE: Keil uVision
- Main functions:
  - Distance detection with ultrasonic sensor
  - Close-distance warning with buzzer
  - Ambient light sensing with ADC0832
  - Automatic and manual brightness adjustment
  - LCD1602 display
  - PWM control for LED output

## Repository Structure

```text
.
|-- src/
|   |-- main.c
|   |-- LCD1602.c
|   |-- LCD1602.h
|   |-- delay.c
|   `-- delay.h
|-- firmware/
|   `-- main.hex
|-- docs/
|   |-- thesis-zh.pdf
|   `-- thesis-ja.pdf
|-- hardware/
|   `-- README.md
|-- LICENSE
`-- README.md
```

## Hardware Modules

- C52 / 8051 microcontroller development board
- HC-SR04 or compatible ultrasonic distance sensor
- ADC0832 analog-to-digital converter
- Light sensor module
- LCD1602 display
- LED lamp board
- Buzzer
- Buttons for mode and brightness control

## Pin Mapping

| Module | Pin |
| --- | --- |
| ADC0832 CS | P1.0 |
| ADC0832 CLK | P1.1 |
| ADC0832 DIO | P1.2 |
| Ultrasonic Trig | P1.3 |
| Ultrasonic Echo | P1.4 |
| LED output | P2.2 |
| Buzzer | P2.3 |
| LCD1602 data bus | P0 |
| LCD1602 E | P2.5 |
| LCD1602 RW | P2.6 |
| LCD1602 RS | P2.7 |
| Auto mode button | P3.2 |
| Auto threshold + | P3.3 |
| Auto threshold - | P3.4 |
| Manual mode button | P3.5 |
| Manual brightness + | P3.6 |
| Manual brightness - | P3.7 |
| Light on button | P2.0 |
| Light off button | P2.1 |

## How to Build

1. Open Keil uVision.
2. Create or open an 8051/C52 project.
3. Add the files in `src/` to the project.
4. Select the target MCU model used by your board.
5. Build the project.
6. Flash the generated HEX file to the microcontroller.

You can also use the prebuilt file:

```text
firmware/main.hex
```

## Thesis Documents

- `docs/thesis-zh.pdf`: Chinese thesis
- `docs/thesis-ja.pdf`: Japanese translated version

## Notes

This repository is a cleaned open-source version of the undergraduate project. Temporary Keil build artifacts were removed from the public structure, while source code, firmware, and thesis documents were preserved.

## License

This project is released under the MIT License. See `LICENSE` for details.
