# Automatic Night Light

An Arduino Uno samples a light sensor on A0 and a sensitivity dial on A1. It switches on the LED on PWM pin 9 in darkness and fades it over about five seconds.

## Getting started

Open the sketch in Arduino IDE and select Arduino Uno. Export a HEX file for simulation or upload the sketch to the Uno. The host test runs with `g++ -std=c++17 tests/sensors.cpp -o sensors.exe` and `.\sensors.exe`.

## Project files

- Start with `night_light/night_light.ino`.

## Notes

The sensitivity range now leaves room for the off threshold at both ends. The host test uses simulated readings and does not test hardware.
