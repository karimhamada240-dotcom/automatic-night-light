# Automatic Night Light

An Arduino Uno night light with adjustable sensitivity, hysteresis and a gradual PWM fade when the room brightens.

## Signal path

| Pin | Role |
| --- | --- |
| A0 | Light sensor. The sketch expects a higher raw reading in darkness. |
| A1 | Potentiometer controlling the switch threshold |
| D9 | PWM output for LED brightness |

[The sketch](night_light/night_light.ino) separates the on and off thresholds by 50 ADC counts to reduce flicker. The LED turns on at full brightness in the dark. When the room brightens, it fades by one step every 20 ms for about five seconds. The sensor is still sampled during the fade.

## Run the simulation

Use a C++17 compiler from PowerShell. No board is required for this test.

```powershell
g++ -std=c++17 tests/sensors.cpp -o sensors.exe
.\sensors.exe
```

[The host test](tests/sensors.cpp) checks the dark and bright extremes, the fade sequence and all 1,024 dial positions with simulated readings.

## Try the sketch

Open `night_light/night_light.ino` in Arduino IDE and select the Uno. Verify the sketch before uploading it to a board. The host test covers control logic only.
