# Rotary-Dial
The task was to connect a Rotary Dial to an Arduino Uno and check whether the correct pulse was sent when entering numbers.

## How It Works
- Pulses are read using a hardware interrupt
- Contact bounce protection is implemented
- A timeout is used to detect the end of a digit
- 10 pulses correspond to digit `0`
- The decoded digit is sent via the serial port

## Components Used
- Arduino board
- Pulse source (rotary telephone or push button)
- Connecting wires

## Wiring
The pulse signal is connected to digital pin 2.
The internal pull-up resistor is enabled (`INPUT_PULLUP`).

## Project Files
- `*.ino` — main Arduino sketch
- `photos/` — photos of the assembled project

## Links (YouTube) that i use to learn how works with rotary-dial
- https://youtu.be/x6QlOP-AZII?si=U1bHVkiV956FDmQc
- https://youtu.be/xdh8gP6rKfE?si=o3Imd-1CZIiCVZTe
- https://youtu.be/cZ2rHqBXO1s?si=Jc2XukaludNFMcMa
