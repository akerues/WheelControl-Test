#include <ESP32Servo.h>

// ESP32 GPIO Pins
const int pinENA = 14;   // PWM Speed for DC Motor
const int pinIN1 = 12;   // Direction 1
const int pinIN2 = 13;   // Direction 2

// Potentiometer Pins (ESP32-S2 ADC1)
const int motorPotPin = 1; // Pot 1: Controls DC Motor
const int servoPotPin = 3; // Pot 2: Controls Servo
const int servoPin = 2;    // Servo signal

Servo myServo;

void setup() {
  pinMode(pinENA, OUTPUT);
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);
  
  // Attach servo
  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);

  Serial.begin(115200);
}

void loop() {
  // 1. Read each potentiometer into its own variable
  int motorValue = analogRead(motorPotPin);
  int servoValue = analogRead(servoPotPin);

  // --- SERVO LOGIC (Uses ONLY servoValue) ---
  int servoAngle = map(servoValue, 0, 8191, 0, 180);
  myServo.write(servoAngle);

  // --- DC MOTOR LOGIC (Uses ONLY motorValue) ---
  int motorSpeed = 0;

  // Center Zone Deadzone
  if (motorValue >= 3900 && motorValue <= 4200) {
    motorSpeed = 0;
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, LOW);
  } 
  // Forward
  else if (motorValue > 2150) {
    motorSpeed = map(motorValue, 4200, 8191, 0, 255);
    digitalWrite(pinIN1, HIGH);
    digitalWrite(pinIN2, LOW);
  } 
  // Backward
  else if (motorValue < 1950) {
    motorSpeed = map(motorValue, 3900, 0, 0, 255);
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, HIGH);
  }

  analogWrite(pinENA, motorSpeed);

  // Debugging: View both values separately in the Serial Monitor
  Serial.print("M-Pot: "); Serial.print(motorValue);
  Serial.print("| Virual-Angle: "); Serial.print(servoAngle*2);
  Serial.print(" | S-Pot: "); Serial.print(servoValue);
  Serial.print(" | Speed: "); Serial.println(motorSpeed);
  
  delay(15); 
}#include <ESP32Servo.h>


// ESP32 GPIO Pins
const int pinENA = 14;   // PWM Speed for DC Motor
const int pinIN1 = 12;   // Direction 1
const int pinIN2 = 13;   // Direction 2


// Potentiometer Pins (ESP32-S2 ADC1)
const int motorPotPin = 1; // Pot 1: Controls DC Motor
const int servoPotPin = 3; // Pot 2: Controls Servo
const int servoPin = 2;    // Servo signal


Servo myServo;


void setup() {
  pinMode(pinENA, OUTPUT);
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);
 
  // Attach servo
  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);


  Serial.begin(115200);
}


void loop() {
  // 1. Read each potentiometer into its own variable
  int motorValue = analogRead(motorPotPin);
  int servoValue = analogRead(servoPotPin);


  // --- SERVO LOGIC (Uses ONLY servoValue) ---
  int servoAngle = map(servoValue, 0, 8191, 0, 180);
  myServo.write(servoAngle);


  // --- DC MOTOR LOGIC (Uses ONLY motorValue) ---
  int motorSpeed = 0;


  // Center Zone Deadzone
  if (motorValue >= 3900 && motorValue <= 4200) {
    motorSpeed = 0;
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, LOW);
  }
  // Forward
  else if (motorValue > 2150) {
    motorSpeed = map(motorValue, 4200, 8191, 0, 255);
    digitalWrite(pinIN1, HIGH);
    digitalWrite(pinIN2, LOW);
  }
  // Backward
  else if (motorValue < 1950) {
    motorSpeed = map(motorValue, 3900, 0, 0, 255);
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, HIGH);
  }


  analogWrite(pinENA, motorSpeed);


  // Debugging: View both values separately in the Serial Monitor
  Serial.print("M-Pot: "); Serial.print(motorValue);
  Serial.print("| Virual-Angle: "); Serial.print(servoAngle*2);
  Serial.print(" | S-Pot: "); Serial.print(servoValue);
  Serial.print(" | Speed: "); Serial.println(motorSpeed);
 
  delay(15);
}

