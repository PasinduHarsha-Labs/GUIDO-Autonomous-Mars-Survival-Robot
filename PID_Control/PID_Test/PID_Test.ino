// GUIDO - Basic PID Line Following Test
// Tune KP, KI and KD on the real robot before final use.

const int irPins[5] = {A0, A1, A2, A6, A7};

const int ENA = 9;
const int ENB = 3;
const int IN1 = 6;
const int IN2 = 5;
const int IN3 = 4;
const int IN4 = 2;

float KP = 20.0;
float KI = 0.0;
float KD = 8.0;

float error = 0;
float previousError = 0;
float integral = 0;

const int BASE_SPEED = 160;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void loop() {
  error = calculateLineError();

  integral += error;
  float derivative = error - previousError;

  float correction = (KP * error) + (KI * integral) + (KD * derivative);

  int leftSpeed  = constrain(BASE_SPEED + correction, 0, 255);
  int rightSpeed = constrain(BASE_SPEED - correction, 0, 255);

  driveForward(rightSpeed, leftSpeed);

  previousError = error;

  Serial.print("Error: ");
  Serial.print(error);
  Serial.print("  Left: ");
  Serial.print(leftSpeed);
  Serial.print("  Right: ");
  Serial.println(rightSpeed);

  delay(10);
}

float calculateLineError() {
  long weightedSum = 0;
  long total = 0;

  const int weights[5] = {-2, -1, 0, 1, 2};

  for (int i = 0; i < 5; i++) {
    int value = analogRead(irPins[i]);

    weightedSum += (long)value * weights[i];
    total += value;
  }

  if (total == 0) {
    return previousError;
  }

  return (float)weightedSum / (float)total;
}

void driveForward(int rightSpeed, int leftSpeed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, rightSpeed);
  analogWrite(ENB, leftSpeed);
}
