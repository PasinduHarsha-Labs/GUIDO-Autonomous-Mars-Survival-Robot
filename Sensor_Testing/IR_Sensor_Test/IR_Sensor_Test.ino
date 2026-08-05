// GUIDO - 5-Channel IR Sensor Test

const int irPins[5] = {A0, A1, A2, A6, A7};

void setup() {
  Serial.begin(9600);
  Serial.println("IR SENSOR TEST");
}

void loop() {
  for (int i = 0; i < 5; i++) {
    int value = analogRead(irPins[i]);

    Serial.print("IR");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(value);

    if (i < 4) {
      Serial.print(" | ");
    }
  }

  Serial.println();
  delay(200);
}
