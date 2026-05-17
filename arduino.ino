#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver board1 = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN 125
#define SERVOMAX 625

// Servo positions
int activatedRight = 130;
int relaxedRight = 180;

int activatedLeft = 50;
int relaxedLeft = 0;

int activatedTail = 60; 
int relaxedTail = 180;

// Servo pins
#define rightMotorPin  0
#define leftMotorPin   1
#define tailMotorPin   2

// Interpolation settings
#define STEP_DELAY 10     // milliseconds between steps
#define STEP_SIZE  1      // angle increment per step

void setup() {
  Serial.begin(9600);

  board1.begin();
  board1.setPWMFreq(60);

  // Start in relaxed state
  setServoAngle(rightMotorPin, relaxedRight);
  setServoAngle(leftMotorPin, relaxedLeft);
  setServoAngle(tailMotorPin, relaxedTail);

  delay(1000);
}

void loop() {
  checkSerial();
}

void checkSerial() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    if (command == 'f') {
      Serial.println("Moving Forward");
      moveForward();
    }
    else if (command == 'l') {
      Serial.println("Moving Left");
      moveLeft();
    }
    else if (command == 'r') {
      Serial.println("Moving Right");
      moveRight();
    }
  }
}

int angleToPulse(int ang) {
  return map(ang, 0, 180, SERVOMIN, SERVOMAX);
}

void setServoAngle(int pin, int angle) {
  board1.setPWM(pin, 0, angleToPulse(angle));
}

void interpolateDualServo(int pin1,int start1, int end1, int pin2, int start2, int end2, int stepDelay) {

  int steps1 = abs(end1 - start1);
  int steps2 = abs(end2 - start2);

  int maxSteps = max(steps1, steps2);

  for (int i = 0; i <= maxSteps; i++) {

    float progress = (float)i / maxSteps;

    int angle1 = start1 + (end1 - start1) * progress;
    int angle2 = start2 + (end2 - start2) * progress;

    setServoAngle(pin1, angle1);
    setServoAngle(pin2, angle2);

    delay(stepDelay);
  }
}
// Smooth interpolation
void interpolateServo(int pin, int startAngle, int endAngle, int stepDelay) {

  if (startAngle < endAngle) {
    for (int angle = startAngle; angle <= endAngle; angle += STEP_SIZE) {
      setServoAngle(pin, angle);
      delay(stepDelay);
    }
  }
  else {
    for (int angle = startAngle; angle >= endAngle; angle -= STEP_SIZE) {
      setServoAngle(pin, angle);
      delay(stepDelay);
    }
  }
}

void moveForward() {

  // Front legs activate smoothly
  interpolateDualServo(rightMotorPin, relaxedRight, activatedRight, leftMotorPin, relaxedLeft, activatedLeft, STEP_DELAY);

  delay(300);

  // Tail activate smoothly
  interpolateServo(tailMotorPin, relaxedTail, activatedTail, STEP_DELAY);

  delay(500);

  // Return to relaxed state
  interpolateDualServo(rightMotorPin, activatedRight, relaxedRight, leftMotorPin, activatedLeft, relaxedLeft,1);

  delay(300);

  interpolateServo(tailMotorPin, activatedTail, relaxedTail, STEP_DELAY);
}

void moveLeft() {

  interpolateServo(tailMotorPin, relaxedTail, activatedTail, STEP_DELAY);
  delay(200);

  interpolateServo(rightMotorPin, relaxedRight, activatedRight, STEP_DELAY);

  delay(300);

  interpolateServo(rightMotorPin, activatedRight, relaxedRight, 1);

  delay(300);

  interpolateServo(tailMotorPin, activatedTail, relaxedTail, STEP_DELAY);
}

void moveRight() {

 
  interpolateServo(tailMotorPin, relaxedTail, activatedTail, STEP_DELAY);

  delay(200);

  interpolateServo(leftMotorPin, relaxedLeft, activatedLeft, STEP_DELAY);

  delay(300);

  interpolateServo(leftMotorPin, activatedLeft, relaxedLeft, 1);
  delay(300);

  interpolateServo(tailMotorPin, activatedTail, relaxedTail, STEP_DELAY);
}
