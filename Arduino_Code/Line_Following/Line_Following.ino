// GUIDO - Line Following
// Arduino Mega 2560

// ================= IR SENSOR PINS =====================
const int irPins[5] = {A0, A1, A2, A6, A7};
const int IR_THRESHOLD = 500;

// ================= MOTOR DRIVER PINS ==================
const int ENA = 9;   // Right PWM
const int ENB = 3;   // Left PWM
const int IN1 = 6;   // Right motor direction 1
const int IN2 = 5;   // Right motor direction 2
const int IN3 = 4;   // Left motor direction 1
const int IN4 = 2;   // Left motor direction 2

bool intersectionPassed = false;
int intersectionCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  Serial.println("GUIDO LINE FOLLOW ROBOT READY...");
}

void loop() {
  lineFollow();
}

// =====================================================
// LINE FOLLOWING
// =====================================================
void lineFollow() {
  int ir[5];

  for (int i = 0; i < 5; i++) {
    ir[i] = analogRead(irPins[i]);
  }

  bool allOnLine =
    ir[0] > IR_THRESHOLD &&
    ir[1] > IR_THRESHOLD &&
    ir[2] > IR_THRESHOLD &&
    ir[3] > IR_THRESHOLD &&
    ir[4] > IR_THRESHOLD;

  // Check intersection FIRST.
  if (allOnLine) {
    if (!intersectionPassed) {
      intersectionCount++;
      intersectionPassed = true;

      Serial.print("Intersection #");
      Serial.println(intersectionCount);
    }

    forward();
    return;
  }

  intersectionPassed = false;

  // Original left-edge-following behaviour
  if (ir[0] > IR_THRESHOLD) {
    forward();
  }
  else if (ir[1] > IR_THRESHOLD) {
    slightLeft();
  }
  else if (ir[2] > IR_THRESHOLD) {
    hardLeft();
  }
  else if (ir[3] > IR_THRESHOLD) {
    hardLeft();
  }
  else if (ir[4] > IR_THRESHOLD) {
    hardLeft();
  }
  else {
    stopMotors();
  }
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
  setMotor(0, 200, LOW, HIGH, HIGH, LOW);
}

void hardRight() {
  setMotor(200, 0, HIGH, LOW, LOW, HIGH);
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
