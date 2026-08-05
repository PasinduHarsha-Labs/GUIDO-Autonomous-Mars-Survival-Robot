// GUIDO - Servo Motor Test
// Connect ONE servo signal to pin 7 for this standalone test.

#include <Servo.h>

Servo testServo;
const int SERVO_PIN = 7;

void setup() {
  testServo.attach(SERVO_PIN);
  testServo.write(90);
  delay(1000);
}

void loop() {
  testServo.write(0);
  delay(1000);

  testServo.write(90);
  delay(1000);

  testServo.write(180);
  delay(1000);

  testServo.write(90);
  delay(1000);
}
