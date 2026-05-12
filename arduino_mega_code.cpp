#include <Servo.h>
#include <string.h>

Servo baseServo;
Servo hingeServo;

// Servo positions
int baseAngle = 90;
int hingeAngle = 90;

// Mode
String mode = "MANUAL";

// Motor pins
int IN1 = 22;
int IN2 = 23;
int IN3 = 24;
int IN4 = 25;

// Laser pins
int laserIN1 = 26;
int laserIN2 = 27;

// Servo movement flags
bool moveBL = false;
bool moveBR = false;
bool moveHU = false;
bool moveHD = false;

// SERIAL BUFFER
char cmdBuffer[30];
byte index = 0;

// ================= SETUP =================
void setup() {

  Serial.begin(9600);
  Serial1.begin(9600);

  baseServo.attach(9);
  hingeServo.attach(10);

  baseServo.write(baseAngle);
  hingeServo.write(hingeAngle);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(laserIN1, OUTPUT);
  pinMode(laserIN2, OUTPUT);

  stopAll();
}

// ================= LOOP =================
void loop() {

  // FAST SERIAL RECEIVE
  while (Serial1.available()) {

    char c = Serial1.read();

    if (c == '\n') {

      cmdBuffer[index] = '\0';

      handleCommand(cmdBuffer);

      index = 0;
    }
    else {

      if (index < 29) {
        cmdBuffer[index++] = c;
      }
    }
  }

  // MANUAL SERVO CONTROL
  if (mode == "MANUAL") {

    if (moveBL) baseAngle++;
    if (moveBR) baseAngle--;

    if (moveHU) hingeAngle++;
    if (moveHD) hingeAngle--;

    baseAngle = constrain(baseAngle, 30, 165);
    hingeAngle = constrain(hingeAngle, 60, 140);

    baseServo.write(baseAngle);
    hingeServo.write(hingeAngle);

    delay(5);
  }
}

// ================= COMMAND HANDLER =================
void handleCommand(char* c) {

  // ===== MODES =====
  if (strcmp(c, "AUTO") == 0) {

    mode = "AUTO";
    stopAll();
    return;
  }

  if (strcmp(c, "MANUAL") == 0) {

    mode = "MANUAL";
    stopAll();
    return;
  }

  // ===== STOP =====
  if (strcmp(c, "STOP") == 0) {

    stopAll();
    return;
  }

  // ===== AUTO MODE =====
  if (mode == "AUTO") {

    int x, y;

    if (sscanf(c, "%d,%d", &x, &y) == 2) {

      // X AXIS
      if (x < 260) baseAngle++;
      if (x > 380) baseAngle--;

      // Y AXIS
      if (y < 180) hingeAngle++;
      if (y > 300) hingeAngle--;

      baseAngle = constrain(baseAngle, 30, 165);
      hingeAngle = constrain(hingeAngle, 60, 140);

      baseServo.write(baseAngle);
      hingeServo.write(hingeAngle);
    }

    return;
  }

  // ===== MANUAL MODE =====

  // Motors
  if (strcmp(c, "F") == 0) forward();

  else if (strcmp(c, "B") == 0) backward();

  else if (strcmp(c, "L") == 0) left();

  else if (strcmp(c, "R") == 0) right();

  // Servos
  else if (strcmp(c, "BL") == 0) moveBL = true;

  else if (strcmp(c, "BR") == 0) moveBR = true;

  else if (strcmp(c, "HU") == 0) moveHU = true;

  else if (strcmp(c, "HD") == 0) moveHD = true;

  // Laser
  else if (strcmp(c, "LASER") == 0) {

    digitalWrite(laserIN1, HIGH);
    digitalWrite(laserIN2, LOW);
  }
}

// ================= MOTOR CONTROL =================

void forward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void backward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void left() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void right() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// ================= STOP =================
void stopAll() {

  // Motors OFF
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Laser OFF
  digitalWrite(laserIN1, LOW);
  digitalWrite(laserIN2, LOW);

  // Stop Servo Movement
  moveBL = false;
  moveBR = false;
  moveHU = false;
  moveHD = false;
}