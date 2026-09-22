
#include <Stepper.h>
const int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);
const int motorSpeed = 5;
bool isClockwise = true;
const int switchPin = A2;
int btnSwitchVal;
void setup() {
  pinMode(switchPin, INPUT);
  myStepper.setSpeed(motorSpeed);
  Serial.begin(9600);
}
void loop() {
  btnSwitchVal = digitalRead(switchPin);
  Serial.print("Val ");
  Serial.print(btnSwitchVal);
  if (btnSwitchVal == 1) {
    isClockwise = !isClockwise;
  }
  Serial.print(" |  Direction ");
  Serial.println(isClockwise);
  if (isClockwise) {
    myStepper.step(motorSpeed);
  } else {
    myStepper.step(-motorSpeed);
  }
}
