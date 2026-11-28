# Weather Station

Shows temperature, humidity and rain status with a buzzer alert.

> **Status:** Reference code and wiring. Not yet tested on hardware.

## Components
- Arduino Uno
- DHT11
- Rain sensor module
- 16x2 I2C LCD
- Buzzer

## How it works
- Readings update every 2 s.
- Buzzer sounds when rain is detected.

## Circuit diagram
See [docs/wiring.md](docs/wiring.md).

## Files
- [`firmware/weather_station/weather_station.ino`](firmware/weather_station/weather_station.ino)
- [`docs/wiring.md`](docs/wiring.md)

## Setup
1. Install "DHT sensor library" and "LiquidCrystal I2C".
2. Adjust the rain module potentiometer.

## Notes, safety and limits
- Try LCD address 0x3F if 0x27 shows nothing.
