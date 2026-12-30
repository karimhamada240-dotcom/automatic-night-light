// Project 16 - Automatic Night Light
// The LED turns on when the room gets dark and fades out slowly
// when the light comes back. The potentiometer sets the sensitivity.

#define LDR_PIN A0
#define POT_PIN A1
#define LED_PIN 9          // PWM pin (~), needed for analogWrite

#define HYSTERESIS 50      // gap between the ON and OFF levels, stops flickering
#define FADE_STEP  1       // how much brightness drops every loop
#define LOOP_DELAY 20      // ms -> 255 steps * 20 ms = about 5 s fade

int brightness = 0;        // current PWM value (0..255)
bool isDark = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // the LDR module reads HIGH in the dark, so we flip it -> 0 = dark, 1023 = bright
  int lightLevel = 1023 - analogRead(LDR_PIN);
  int threshold = analogRead(POT_PIN);
  // Leave enough range for the OFF threshold at both ends of the dial.
  if (threshold < 1) threshold = 1;
  if (threshold > 1022 - HYSTERESIS) threshold = 1022 - HYSTERESIS;

  // ON below the threshold, OFF only above threshold + HYSTERESIS
  if (!isDark && lightLevel < threshold) {
    isDark = true;
    printState("Dark -> LED ON", lightLevel, threshold);
  }
  else if (isDark && lightLevel > threshold + HYSTERESIS) {
    isDark = false;
    printState("Light -> fading out", lightLevel, threshold);
  }

  if (isDark) {
    brightness = 255;
  }
  else if (brightness > 0) {
    brightness -= FADE_STEP;    // one small step per loop, so the sensor is still read during the fade
    if (brightness < 0) brightness = 0;
  }

  analogWrite(LED_PIN, brightness);
  delay(LOOP_DELAY);
}

void printState(const char *msg, int lightLevel, int threshold) {
  Serial.print(msg);
  Serial.print("  (light = ");
  Serial.print(lightLevel);
  Serial.print(", threshold = ");
  Serial.print(threshold);
  Serial.println(")");
}
