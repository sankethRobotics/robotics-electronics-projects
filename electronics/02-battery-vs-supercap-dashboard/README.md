# Battery vs Supercapacitor Dashboard

Live comparison of a Li-ion pack and a supercapacitor bank on a web dashboard.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- 2 Arduino boards, 1 ESP32
- 2 voltage dividers (30k / 7.5k)
- 1k and 2k resistors for UART level shifting
- Li-ion pack, supercapacitor bank
- Server with Python and PostgreSQL

## How it works
- Each Arduino reads one voltage and sends it over UART.
- The ESP32 posts both every 2 s.
- Flask stores readings; Chart.js plots them. 0V = 0% and 12V = 100%.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/arduino_sensor/arduino_sensor.ino`](firmware/arduino_sensor/arduino_sensor.ino)
- [`firmware/esp32_relay/esp32_relay.ino`](firmware/esp32_relay/esp32_relay.ino)
- [`server/app.py`](server/app.py)
- [`server/static/index.html`](server/static/index.html)
- [`server/requirements.txt`](server/requirements.txt)
- [`firmware/esp32_relay/arduino_secrets.example.h`](firmware/esp32_relay/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Upload the same sensor sketch to both Arduinos and compare readings with a multimeter.
2. Create a PostgreSQL database and set DATABASE_URL.
3. In the `server` folder, run `pip install -r requirements.txt`.
4. Run `python app.py` inside `server/`.
5. In `firmware/esp32_relay`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values.
6. Upload the ESP32 sketch.

## Notes, safety and limits
- Login, admin account and cycle detection are not included. The API is unauthenticated, so do not expose it publicly as is.
- Voltage percentage is not true state of charge for Li-ion.
- Common ground for all boards.
- Li-ion cells can catch fire if shorted, overcharged or reversed. Use matched cells, a fuse, a proper BMS board, and never charge unattended.
