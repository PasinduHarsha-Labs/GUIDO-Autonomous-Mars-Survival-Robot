#include <Wire.h>
#include <Adafruit_TCS34725.h>
#include <Servo.h>

Servo base;
Servo shoulder;
Servo elbow;
Servo griper_left;
Servo armServo;
// ================= IR SENSOR PINS ==================
int irPins[] = {A0, A1, A2, A6, A7}; // 5 sensors

// ================= MOTOR DRIVER PINS ==================
int ENA = 9;  //Right PWM
int ENB = 3;  //Left PWM
int IN1 = 6;  //Motor Right Dir1
int IN2 = 5;  //Motor Right Dir2
int IN3 = 4;  //Motor Left Dir1
int IN4 = 2;  //Motor Left Dir2

int encodeleft = 54;
int encodeleft2 = 53;
int encoderight = 51;
int encoderight2 = 52;

bool intersectionPassed = false;
int intersectionCount = 0;

// ================ ULTRASONIC PINS ==================
#define TRIG_F 22
#define ECHO_F 23
#define TRIG_L 24
#define ECHO_L 25
#define TRIG_R 26
#define ECHO_R 27

// ============= COLOR SENSORS ==================
Adafruit_TCS34725 chassisColor(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
Adafruit_TCS34725 armColor(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

// ================ SERVO PINS ==================

// ================ SETUP ==================
void setup() {
  Serial.begin(9600);

  // Motor pins
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  // Ultrasonic pins
  pinMode(TRIG_F, OUTPUT); pinMode(ECHO_F, INPUT);
  pinMode(TRIG_L, OUTPUT); pinMode(ECHO_L, INPUT);
  pinMode(TRIG_R, OUTPUT); pinMode(ECHO_R, INPUT);

  // Servos
base.attach (9);
shoulder.attach(10);
elbow.attach(11);
griper_left.attach(5);
armServo.attach(7);//box seperating servo on the top

  // Color sensors
  if (!chassisColor.begin()) Serial.println("Chassis color sensor ERROR!");
  if (!armColor.begin()) Serial.println("Arm color sensor ERROR!");

  Serial.println("Robot Initialized...");
}

// =================== MAIN LOOP ===================
void loop() {
  lineFollow();     // Robot moves following line
if (intersectionCount == 1){
  delay(1500);
stopMotors();
delay(2000);
hardLeft();
delay(1000);
Serial.println("Starting ARM...");
handleBallLeft();
forward();
}
if (intersectionCount == 2){
hardLeft();
delay(1000);
forward();
}
if (intersectionCount == 3){
hardRight();
delay(1500);
stopMotors();
delay(2000);
handleBallLeft();
forward();
}
if (intersectionCount == 4){
hardLeft();
delay(1500);
forward();
}
if (intersectionCount == 5){
forward();
delay(1500);
stopMotors();
delay(2000);
handleBallRight();
forward();
}
if (intersectionCount == 6){
forward();
delay(1000);
}
if (intersectionCount == 7){
forward();
delay(1500);
stopMotors();
delay(2000);
handleBallRight();
forward();
}
if (intersectionCount == 8){
hardLeft();
delay(1500);
forward();
}
if (intersectionCount == 9){
hardLeft();
delay(1500);
forward();
}
if (intersectionCount == 10){
forward();
delay(1500);
stopMotors();
delay(2000);
handleBallRight();
forward();
}

  // if (detectGreen()) { // Green detected under chassis
  //   stopMotors();
  //   delay(1000);
  //   Serial.println("Green Detected! Starting ARM...");
  //   handleBall();   // Arm system executes

}

// =========================================================
// 🟢 LINE FOLLOWING CODE
// =========================================================
void lineFollow() {
  int ir[5];
  for (int i = 0; i < 5; i++) ir[i] = analogRead(irPins[i]);

  if ((ir[2] < 500 && ir[0] > 500 && ir[1] < 500 && ir[3] < 500 && ir[4] < 500) || (ir[2] < 500 && ir[0] > 500 && ir[1] > 500 && ir[3] < 500 && ir[4] < 500) || (ir[2] < 500 && ir[0] < 500 && ir[1] > 500 && ir[3] < 500 && ir[4] < 500)){ // center sensor
    intersectionPassed = false;
    forward(); 
    }          // center sensor ON

else if (ir[1] > 500) {
    // Slightly moved away — small correction
    slightLeft();
}
else if (ir[2] > 500) {
    // Center sees line — you drifted too much
    hardLeft();
}
else if (ir[3] > 500) {
    // Almost lost line
    hardLeft();
}
else if (ir[4] > 500) {
    // Completely off track
    hardLeft();  // or strong hardLeft
}
  else if (ir[0] > 500 && ir[1] > 500 && ir[2] > 500 && ir[3] > 500 && ir[4] > 500 && intersectionPassed == false){ // if all white then count the intersections with a flag because to not repeatedly count the same interection
 intersectionCount++;
            intersectionPassed = true;
            Serial.print("Intersection #");
            Serial.println(intersectionCount);
  }                   // lost line
}

// =========================================================
// 🛑 MOTOR CONTROL FUNCTIONS
// =========================================================
void forward() { setMotor(200, 200, HIGH, LOW, HIGH, LOW); }
void slightLeft() { setMotor(150, 200, LOW, HIGH, HIGH, LOW); }
void slightRight() { setMotor(200, 150, HIGH, LOW, LOW, HIGH); }
void hardLeft() { setMotor(0, 200, LOW, HIGH, HIGH, LOW); }
void hardRight() { setMotor(200, 0, HIGH, LOW, LOW, HIGH); }
void stopMotors() { setMotor(0, 0, LOW, LOW, LOW, LOW); }

void setMotor(int spdR, int spdL, int a, int b, int c, int d) {
  analogWrite(ENA, spdR);
  analogWrite(ENB, spdL);
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}

// =========================================================
// 🌿 CHASSIS GREEN COLOR DETECTION
// =========================================================
bool detectGreen() {
  uint16_t r, g, b, c;
  chassisColor.getRawData(&r, &g, &b, &c);
  if (g > r + 50 && g > b + 50 && g > 300) { //Strong green
    return true;
  }
  return false;
}

// =========================================================
// 🤖 ARM SYSTEM: BALL DETECTION, ROTATION & DROPPING
// =========================================================
void handleBallLeft() {
base.write(180);

  uint16_t r, g, b, c;
  armColor.getRawData(&r, &g, &b, &c);

  Serial.println("Arm Detecting Ball...");

  if (r > 200 && g > 200 && b < 100) { //Yellow
    Serial.println("Yellow Ball Detected!");
    pickBall();
    armServo.write(180); //Move to yellow box
    delay(1000);
    releaseBall();
    armServo.write(0);
  }
  else if (r > 200 && g > 200 && b > 200) { // White
    Serial.println("White Ball Detected!");
    pickBall();
    armServo.write(180); //Move to white box
    delay(1000);
    releaseBall();
    armServo.write(0);
  }
  else {
    Serial.println("No ball detected.");
  }

  delay(1000);
}

void handleBallRight() {
  base.write(90);
  uint16_t r, g, b, c;
  armColor.getRawData(&r, &g, &b, &c);

  Serial.println("Arm Detecting Ball...");

  if (r > 200 && g > 200 && b < 100) { //Yellow
    Serial.println("Yellow Ball Detected!");
    pickBall();
    armServo.write(180); //Move to yellow box
    delay(1000);
    releaseBall();
    armServo.write(0);
  }
  else if (r > 200 && g > 200 && b > 200) { // White
    Serial.println("White Ball Detected!");
    pickBall();
    armServo.write(180); //Move to white box
    delay(1000);
    releaseBall();
    armServo.write(0);
  }
  else {
    Serial.println("No ball detected.");
  }

  delay(1000);
}

// =========================================================
// 🏗 PICK & DROP FUNCTIONS
// =========================================================
void pickBall(){


shoulder.write(40);
elbow.write(40);
griper_left.write(180);
delay(2000);
griper_left.write(90);
delay(1000);
shoulder.write(90);
elbow.write(90);
base.write(0);
}

void releaseBall(){

base.write(0);
shoulder.write(40);
elbow.write(40);
griper_left.write(70);
}