# CivicWatch Smart Garbage Management (robot and reporting)

An indoor cleaning robot controlled from a web server, plus a public garbage reporting form.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Arduino Uno, ESP32
- L298N, 4 DC motors (paralleled per side), ultrasonic sensor, servo
- Relay and 12V fan with bottle dust collector
- Voltage divider 30k / 7.5k
- Separate batteries for drive and vacuum

## How it works
- The ESP32 polls the server every 500 ms and forwards START, STOP, VAC1 or VAC0 to the Uno.
- The Uno stops if no command arrives for 2 s (failsafe) and does not resume by itself.
- Obstacles under 20 cm: stop, look left and right with the servo, turn to the clearer side.
- Citizens submit a garbage report with photo, area and email.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/uno_robot/uno_robot.ino`](firmware/uno_robot/uno_robot.ino)
- [`firmware/esp32_link/esp32_link.ino`](firmware/esp32_link/esp32_link.ino)
- [`server/app.py`](server/app.py)
- [`server/requirements.txt`](server/requirements.txt)
- [`.gitignore`](.gitignore)
- [`firmware/esp32_link/arduino_secrets.example.h`](firmware/esp32_link/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. In the `server` folder, run `pip install -r requirements.txt`.
2. Set the ADMIN_KEY environment variable, then run `python server/app.py`.
3. In `firmware/esp32_link`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values.
4. Upload both sketches and test with wheels lifted.
5. Open `/admin` (any username, password = ADMIN_KEY).

## Notes, safety and limits
- The camera fine system with face recognition, email alerts, ward officer roles and location tracking are not in this reference code.
- Do not commit face images, personal details or credentials to GitHub. Face-based fines need consent, legal authority and human review, since misidentification can happen.
- Use on a trusted local network only; add proper login and CSRF protection before any public use.
- All grounds must be common. Never power motors or servos from a board's 5V pin.
