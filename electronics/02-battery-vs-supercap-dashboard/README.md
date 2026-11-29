# Battery vs Supercapacitor Monitor

Compares the charging voltage of a Li-ion pack and a supercapacitor bank using two Arduinos and an ESP32.

> **Status:** Built and tested on hardware.

## Components
- 2 Arduino boards, 1 ESP32
- 2 voltage dividers (30k / 7.5k)
- 1k and 2k resistors for UART level shifting
- Li-ion pack, supercapacitor bank

## How it works
- Each Arduino reads one voltage and sends it to the ESP32 over serial.
- The ESP32 posts each reading as JSON over Wi-Fi to a laptop every 2 s. The receiving server code is not included.
- If the connection drops, readings are buffered and sent later.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/arduino_sensor/arduino_sensor.ino`](firmware/arduino_sensor/arduino_sensor.ino)
- [`firmware/esp32_relay/esp32_relay.ino`](firmware/esp32_relay/esp32_relay.ino)
- [`firmware/esp32_relay/arduino_secrets.example.h`](firmware/esp32_relay/arduino_secrets.example.h)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Upload the sensor sketch to both Arduinos and calibrate each with a multimeter.
2. Install the ArduinoJson library (version 7).
3. In `firmware/esp32_relay`, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your values.
4. Set SERVER_HOST to your laptop's hotspot IP address, then upload the ESP32 sketch.

## Notes, safety and limits
- Voltage is not true state of charge for Li-ion.
- Common ground for all boards.
- Li-ion cells can catch fire if shorted, overcharged or reversed. Use matched cells, a fuse, a proper BMS board, and never charge unattended.
