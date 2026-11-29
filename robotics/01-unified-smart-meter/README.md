# Unified Smart Meter (hardware core)

Measures DC electricity use per load and water volume, switches loads with relays and sends readings through an ESP32 to a local server.

> **Status:** Updated after testing; retest needed.

## Components
- Arduino Uno, ESP32 dev module
- 2 x INA226 (one per bulb), 1 x INA219 (main meter)
- 4-channel relay plus 1-channel master relay and 1 relay for exhaust fan
- 2 x 12V bulbs, 12V fan with speed pot, water valve, flow sensor, MQ-2, buzzer
- 15V 2A adapter and buck converter set to 12V
- 1k and 2k resistors

## How it works
- Uno reads the three INA meters and integrates energy per second.
- Flow pulses are converted to litres.
- Smoke above the threshold turns on the exhaust fan and buzzer.
- Uno sends one JSON line per second to the ESP32, which posts it to the server.
- Commands b1/b2 on/off typed in the Serial Monitor switch the bulbs.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/uno_meter/uno_meter.ino`](firmware/uno_meter/uno_meter.ino)
- [`firmware/esp32_gateway/esp32_gateway.ino`](firmware/esp32_gateway/esp32_gateway.ino)
- [`server/app.py`](server/app.py)
- [`server/requirements.txt`](server/requirements.txt)
- [`firmware/esp32_gateway/arduino_secrets.example.h`](firmware/esp32_gateway/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install libraries: "INA226" by Rob Tillaart and "Adafruit INA219".
2. Set the INA addresses with the solder pads.
3. Set the buck converter to 12.0V before connecting loads.
4. In `firmware/esp32_gateway`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values.
5. In the `server` folder, run `pip install -r requirements.txt`.
6. Run `python app.py` in the `server` folder, then upload both sketches.
7. Calibrate PULSES_PER_LITRE and SMOKE_LIMIT.

## Notes, safety and limits
- This is the measurement core only. It does not include the full web platform (login, billing, ML, assistant).
- Relay D7 (protection) is left released; add your fault logic. Pins D10 (fan) and A0 (smoke) are choices made here; match them to your build.
- Flow pulses are sampled by a timer interrupt; check accuracy against a measuring jug.
- Low-voltage DC only. Fuse the 12V rail and keep water away from electronics.
