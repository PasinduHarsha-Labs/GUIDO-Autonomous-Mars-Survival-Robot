// GUIDO - TB6612FNG / Dual Motor Basic Test
// Uses the motor pin mapping from the GUIDO sketches.

const int ENA = 9;
const int ENB = 3;
const int IN1 = 6;
const int IN2 = 5;
const int IN3 = 4;
const int IN4 = 2;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {
  // Forward
  setMotor(180, 180, HIGH, LOW, HIGH, LOW);
  delay(2000);

  // Stop
  stopMotors();
  delay(1000);

  // Reverse
  setMotor(180, 180, LOW, HIGH, LOW, HIGH);
  delay(2000);

  // Stop
  stopMotors();
  delay(1000);

  // Turn left
  setMotor(180, 180, LOW, HIGH, HIGH, LOW);
  delay(1200);

  stopMotors();
  delay(1000);

  // Turn right
  setMotor(180, 180, HIGH, LOW, LOW, HIGH);
  delay(1200);

  stopMotors();
  delay(2000);
}

void stopMotors() {
  setMotor(0, 0, LOW, LOW, LOW, LOW);
}

void setMotor(int rightSpeed, int leftSpeed, int a, int b, int c, int d) {
  analogWrite(ENA, rightSpeed);
  analogWrite(ENB, leftSpeed);

  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}
