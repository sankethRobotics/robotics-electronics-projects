# 5-DOF Robotic Arm

Servo arm driven by a PCA9685 and controlled over Bluetooth.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Arduino Uno
- PCA9685 servo driver
- 5 x RDS3135MG servos
- HC-05 module
- High-current buck converter and supply
- 1000 uF capacitor, 1k and 2k resistors

## How it works
- Send `joint,angle` such as `0,90` followed by newline.
- Servos move one degree at a time for smooth motion.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/arm/arm.ino`](firmware/arm/arm.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "Adafruit PWM Servo Driver".
2. Remove the arm linkages and test each servo for its safe range.
3. Adjust MIN_US, MAX_US and the angle limits.
4. Pair HC-05 and send commands from a Bluetooth terminal.

## Notes, safety and limits
- Angle numbers assume a 180-degree range; a 270-degree servo will move proportionally further.
- All joints jump to 90 at power-up, so support the arm.
- Size the supply for the combined servo stall current.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
