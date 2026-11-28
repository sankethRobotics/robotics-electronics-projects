# Autonomous Vacuum Cleaning Robot

Indoor 4-wheel robot with obstacle avoidance, a suction fan and wheel-encoder position estimate.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- ESP32
- L298N, 4 DC motors
- HC-SR04 ultrasonic sensor
- 2 wheel encoders (3.3V output)
- Relay and 12V suction fan, 12V battery, 5V buck
- 1k and 2k resistors

## How it works
- Drives forward and turns right at obstacles.
- Encoder counts give distance; commanded turns update the heading.
- Position is printed over Serial.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/vacuum_robot/vacuum_robot.ino`](firmware/vacuum_robot/vacuum_robot.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Measure wheel circumference and ticks per turn, then set CM_PER_TICK.
2. Tune the 500 ms turn until it is about 90 degrees.
3. Upload with wheels lifted and check directions.

## Notes, safety and limits
- Odometry drifts. IMU fusion, website upload and mapping are not included.
- IN4 uses GPIO13 to avoid the GPIO12 boot strapping pin.
- The relay is assumed active LOW and must accept 3.3V input.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
