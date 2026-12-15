
#include <Servo.h>
const int SERVO_PIN = 10;
const int ENA_PIN = 9;
const int IN1_PIN = 8;
const int IN2_PIN = 7;
const int READ_X_PIN = A0;
const int READ_Y_PIN = A1;
const int dv = 250;

enum Direction { FORWARD, BACKWARD, STOP };
int motorSpeed = 0;
Direction motorDirection = FORWARD;
float servoVal = 0;
void setMotor(int speed, Direction dir);
Servo servo;

void setup() {
  Serial.begin(9600);
  pinMode(READ_X_PIN, INPUT);
  pinMode(READ_Y_PIN, INPUT);
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  servo.attach(SERVO_PIN);
  servo.write(90);
}

void loop() {
  float tempServoVal = analogRead(READ_X_PIN);
  Serial.print("X value: ");
  Serial.print(tempServoVal);
  float tempMotorVal = analogRead(READ_Y_PIN);
  Serial.print(" | Y value: ");
  Serial.print(tempMotorVal);
  servoVal = (180 * tempServoVal) / 1023;
  if (tempMotorVal < 510) {
    motorSpeed = 256 - (tempMotorVal/2);
    motorDirection = FORWARD;
  } else if (tempMotorVal > 515) {
    motorSpeed = (tempMotorVal/2) - 256;
    motorDirection = BACKWARD;
  } else {
    motorSpeed = 0;
    motorDirection = STOP;
  }
  Serial.print(" | Motor Speed: ");
  Serial.print(motorSpeed);
  Serial.print(" | Servo Val: ");
  Serial.print(servoVal);
  Serial.println("...");
  setMotor(motorSpeed, motorDirection);
  servo.write(servoVal);
}

void setMotor(int speed, Direction dir) {
  speed = constrain(speed, 0, 255);
  switch (dir) {
  case FORWARD:
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);
    break;
  case BACKWARD:
    digitalWrite(IN1_PIN, LOW);
    digitalWrite(IN2_PIN, HIGH);
    break;
  case STOP:
  default:
    digitalWrite(IN1_PIN, LOW);
    digitalWrite(IN2_PIN, LOW);
    break;
  }
  analogWrite(ENA_PIN, speed);
}
