// GUIDO - Task 2: Obstacle Avoidance
// Arduino Mega 2560

// ================= MOTOR DRIVER PINS ==================
const int ENA = 9;   // Right PWM
const int ENB = 3;   // Left PWM
const int IN1 = 6;   // Right motor direction 1
const int IN2 = 5;   // Right motor direction 2
const int IN3 = 4;   // Left motor direction 1
const int IN4 = 2;   // Left motor direction 2

// ================= ULTRASONIC PINS ====================
const int TRIG_PIN = 22;
const int ECHO_PIN = 23;

unsigned long duration = 0;
float distance = 0.0;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  stopMotors();
}

void loop() {
  distance = readDistanceCM();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < 20) {
    stopMotors();
    delay(1700);

    slightRight();
    delay(1500);

    stopMotors();
    delay(1500);

    float secondDistance = readDistanceCM();

    Serial.print("Second check: ");
    Serial.print(secondDistance);
    Serial.println(" cm");

    if (secondDistance > 0 && secondDistance < 20) {
      // Obstacle still detected: use left-side bypass path
      hardLeft();
      delay(2000);

      forward();
      delay(1500);

      hardRight();
      delay(2000);

      forward();
      delay(1500);
    } else {
      // Path is clear: use right-side bypass path
      hardRight();
      delay(2000);

      forward();
      delay(1500);

      hardLeft();
      delay(2000);

      forward();
      delay(1500);
    }
  } else {
    forward();
  }

  delay(50);
}

float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return (duration * 0.0343) / 2.0;
}

// ================= MOTOR CONTROL ======================
void forward() {
  setMotor(200, 200, HIGH, LOW, HIGH, LOW);
}

void slightLeft() {
  setMotor(150, 200, LOW, HIGH, HIGH, LOW);
}

void slightRight() {
  setMotor(200, 150, HIGH, LOW, LOW, HIGH);
}

void hardLeft() {
  setMotor(200, 200, LOW, HIGH, HIGH, LOW);
}

void hardRight() {
  setMotor(200, 200, HIGH, LOW, LOW, HIGH);
}

void stopMotors() {
  setMotor(0, 0, LOW, LOW, LOW, LOW);
}

void setMotor(int spdR, int spdL, int a, int b, int c, int d) {
  analogWrite(ENA, spdR);
  analogWrite(ENB, spdL);

  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}
