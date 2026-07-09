// ============================================================
//  Obstacle Avoiding Robot
//  Author: Your Name
//  Components: Arduino Uno, HC-SR04, L298N, 2x Li-ion 18650
//  Description: Robot scans left and right in steps to find
//               the most free space before deciding direction
// ============================================================

const int TRIG_PIN = 9;
const int ECHO_PIN = 8;

const int IN1 = 6;
const int IN2 = 7;
const int IN3 = 10;
const int IN4 = 11;
const int ENA = 5;
const int ENB = 3;

const int SAFE_DIST   = 35;   // cm — stop if obstacle closer than this
const int SPEED_LEFT  = 180;  // increase if left motor is slower
const int SPEED_RIGHT = 160;  // increase if right motor is slower
const int BACK_DELAY  = 600;  // ms to reverse before scanning
const int STEP_DELAY  = 100;  // ms per scan step (~30 degrees each)

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long dur = pulseIn(ECHO_PIN, HIGH, 30000);
  if (dur == 0) return 999;
  return dur * 0.034 / 2;
}

void stopMotors() {
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void moveForward(int ms) {
  analogWrite(ENA, SPEED_LEFT); analogWrite(ENB, SPEED_RIGHT);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  if (ms > 0) { delay(ms); stopMotors(); }
}

void moveBackward(int ms) {
  analogWrite(ENA, SPEED_LEFT); analogWrite(ENB, SPEED_RIGHT);
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  delay(ms); stopMotors();
}

void turnRight(int ms) {
  analogWrite(ENA, SPEED_LEFT); analogWrite(ENB, SPEED_RIGHT);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  delay(ms); stopMotors();
}

void turnLeft(int ms) {
  analogWrite(ENA, SPEED_LEFT); analogWrite(ENB, SPEED_RIGHT);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  delay(ms); stopMotors();
}

void stepRight() {
  turnRight(STEP_DELAY);
  delay(100);
}

void stepLeft() {
  turnLeft(STEP_DELAY);
  delay(100);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  stopMotors();
  delay(2000);
}

void loop() {
  int dist = getDistance();

  if (dist > SAFE_DIST) {
    moveForward(0);

  } else {
    stopMotors();
    delay(200);

    moveBackward(BACK_DELAY);
    delay(200);

    // Scan RIGHT — 5 steps
    int distR1, distR2, distR3, distR4, distR5;
    stepRight(); distR1 = getDistance();
    stepRight(); distR2 = getDistance();
    stepRight(); distR3 = getDistance();
    stepRight(); distR4 = getDistance();
    stepRight(); distR5 = getDistance();
    int bestRight = max(distR1, max(distR2, max(distR3, max(distR4, distR5))));

    // Return to center
    stepLeft(); stepLeft(); stepLeft(); stepLeft(); stepLeft();
    delay(200);

    // Scan LEFT — 5 steps
    int distL1, distL2, distL3, distL4, distL5;
    stepLeft(); distL1 = getDistance();
    stepLeft(); distL2 = getDistance();
    stepLeft(); distL3 = getDistance();
    stepLeft(); distL4 = getDistance();
    stepLeft(); distL5 = getDistance();
    int bestLeft = max(distL1, max(distL2, max(distL3, max(distL4, distL5))));

    // Return to center
    stepRight(); stepRight(); stepRight(); stepRight(); stepRight();
    delay(200);

    // Turn toward most free side
    if (bestRight > bestLeft) {
      turnRight(400);
    } else {
      turnLeft(400);
    }
    delay(200);

    // Burst forward to clear obstacle zone
    moveForward(600);
    delay(200);
  }
}
