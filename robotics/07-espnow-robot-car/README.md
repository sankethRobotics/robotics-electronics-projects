# ESP-NOW Joystick Robot Car

One ESP32 reads a joystick and drives another ESP32 car without a router.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- 2 x ESP32
- Analog joystick
- L298N, 2 or 4 DC motors, battery

## How it works
- Joystick values are mixed into left and right speeds (tank drive).
- The car stops if no packet arrives for 300 ms.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/transmitter/transmitter.ino`](firmware/transmitter/transmitter.ino)
- [`firmware/receiver/receiver.ino`](firmware/receiver/receiver.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Use ESP32 Arduino core 3.x.
2. Upload the receiver and note its MAC address.
3. Put it in carMac (the default broadcasts to all) and upload the transmitter.
4. Remove the ENA and ENB jumpers.

## Notes, safety and limits
- Joystick centre and direction may need adjusting.
- IN4 uses GPIO13 to avoid the GPIO12 boot strapping pin.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
