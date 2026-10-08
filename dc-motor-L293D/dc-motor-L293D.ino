
const int ENA_PIN = 9;
const int IN1_PIN = 8;
const int IN2_PIN = 7;

enum Direction { FORWARD, BACKWARD, STOP };

int motorSpeed = 200; // Speed range: 0 (Off) to 255 (Full Speed)
Direction motorDirection = FORWARD;

void setMotor(int speed, Direction dir);
void stopMotor();

void setup() {
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);

  Serial.begin(9600);
  Serial.println("L293D Motor Controller initialized.");
}

void loop() {
  motorSpeed = 200;
  motorDirection = FORWARD;
  Serial.print("Running FORWARD at speed: ");
  Serial.println(motorSpeed);
  setMotor(motorSpeed, motorDirection);
  delay(3000);

  Serial.println("Stopping Motor...");
  stopMotor();
  delay(1000);

  motorSpeed = 150;
  motorDirection = BACKWARD;
  Serial.print("Running BACKWARD at speed: ");
  Serial.println(motorSpeed);
  setMotor(motorSpeed, motorDirection);
  delay(3000);

  Serial.println("Stopping Motor...");
  stopMotor();
  delay(1000);

  Serial.println("Ramping speed UP (FORWARD)...");
  motorDirection = FORWARD;
  for (motorSpeed = 0; motorSpeed <= 255; motorSpeed += 25) {
    setMotor(motorSpeed, motorDirection);
    Serial.print("Speed: ");
    Serial.println(motorSpeed);
    delay(300);
  }

  delay(1000);

  Serial.println("Stopping Motor...\n");
  stopMotor();
  delay(2000);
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

void stopMotor() {
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  analogWrite(ENA_PIN, 0);
}
