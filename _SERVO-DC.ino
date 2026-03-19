#include <ESP32Servo.h>

const int pinENA = 14;   
const int pinIN1 = 12;   
const int pinIN2 = 13;   
const int servoPin = 2;    

Servo myServo;

// CLEAR INPUT BUFFER
void flushSerial() {
  while (Serial.available() > 0) {
    Serial.read();
  }
}

// SETUP
void setup() {
  Serial.begin(115200);

  pinMode(pinENA, OUTPUT);
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);

  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400); // 180° servo

  Serial.println("=== ESP32 Motor & Servo Control ===");
}

void loop() {
  char repeat = 'Y';

  while (repeat == 'Y') {
    char motorDir = 0;
    int motorSpeed = 0;
    int steeringAngle = 0;

    // --- Motor Direction ---
    Serial.println("\nEnter Motor Direction (F or B): ");
    while (Serial.available() == 0) {}  // wait for input
    motorDir = toupper(Serial.read());
    flushSerial(); // clear leftover newline
    Serial.println(motorDir);

    // --- Motor Speed ---
    Serial.println("Enter Motor Speed (0-255): ");
    while (Serial.available() == 0) {}  // wait for input
    motorSpeed = Serial.parseInt();
    motorSpeed = constrain(motorSpeed, 0, 255);
    flushSerial(); // clear leftover newline
    Serial.println(motorSpeed);

    // --- Apply Motor Immediately ---
    if (motorDir == 'F') {
      digitalWrite(pinIN1, HIGH);
      digitalWrite(pinIN2, LOW);
    } else if (motorDir == 'B') {
      digitalWrite(pinIN1, LOW);
      digitalWrite(pinIN2, HIGH);
    } else {
      digitalWrite(pinIN1, LOW);
      digitalWrite(pinIN2, LOW);
      motorSpeed = 0;
      Serial.println("Invalid motor direction! Motor stopped.");
    }
    analogWrite(pinENA, motorSpeed);

    // --- Steering Angle ---
    Serial.println("Enter Steering Angle (0-900): ");
    while (Serial.available() == 0) {}  // wait
    steeringAngle = Serial.parseInt();
    steeringAngle = constrain(steeringAngle, 0, 900);
    flushSerial(); // clear leftover newline
    Serial.println(steeringAngle);

    // --- Apply Steering ---
    int servoAngle = map(steeringAngle, 0, 900, 0, 180);
    myServo.write(servoAngle);

    Serial.println("Command applied!");

    // --- Ask to repeat ---
    Serial.println("\nNew Input? (Y or N): ");
    while (Serial.available() == 0) {}  // wait
    repeat = toupper(Serial.read());
    flushSerial(); // clear leftover newline
    Serial.println(repeat);

    // If N, stop motor for safety
    if (repeat != 'Y') {
      analogWrite(pinENA, 0);
      digitalWrite(pinIN1, LOW);
      digitalWrite(pinIN2, LOW);
      Serial.println("Exiting. Motor stopped.");
    }
  }

  delay(100);
}