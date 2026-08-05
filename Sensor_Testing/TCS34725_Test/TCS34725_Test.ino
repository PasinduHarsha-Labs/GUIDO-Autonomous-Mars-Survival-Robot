// GUIDO - TCS34725 Colour Sensor Test
// Required library: Adafruit TCS34725

#include <Wire.h>
#include <Adafruit_TCS34725.h>

Adafruit_TCS34725 tcs(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

void setup() {
  Serial.begin(9600);

  if (tcs.begin()) {
    Serial.println("TCS34725 detected.");
  } else {
    Serial.println("TCS34725 not found. Check wiring.");
    while (1);
  }
}

void loop() {
  uint16_t r, g, b, c;

  tcs.getRawData(&r, &g, &b, &c);

  Serial.print("R: ");
  Serial.print(r);
  Serial.print(" G: ");
  Serial.print(g);
  Serial.print(" B: ");
  Serial.print(b);
  Serial.print(" Clear: ");
  Serial.println(c);

  delay(300);
}
