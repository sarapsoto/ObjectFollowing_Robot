#include <NewPing.h> 

#define ULTRASONIC_SENSOR_TRIG 11 
#define ULTRASONIC_SENSOR_ECHO 12

#define MAX_FORWARD_MOTOR_SPEED 175 // Define motor speed to 175% of its capacity
#define MAX_MOTOR_TURN_SPEED_ADJUSTMENT 50 // Adjust motor speed to 50% when the robot turns

#define MIN_DISTANCE 10 // Define 10 cm as the minimum distance for an object to be detected
#define MAX_DISTANCE 30 // Define 30 cm as the maximum distance for an object to be detected

#define IR_SENSOR_RIGHT 2 // Right sensor connects to digital pin 2
#define IR_SENSOR_LEFT 3 // Left sensor connects to digital pin 3

// Right motor
int enableRightMotor = 6; // Speed control connects to digital pin 6
int rightMotorPin1 = 2; // Direction pin 1 connects to digital pin 2
int rightMotorPin2 = 3; // Direction pin 2 connects to pin 3

// Left motor
int enableLeftMotor = 5; // Speed control connects to digital pin 5
int leftMotorPin1 = 7; // Direction pin 1 connects to digital pin 7
int leftMotorPin2 = 4; // Direction pin 2 connects to pin 4

int LEDR = 13;
float Speed = 0.0343; 
long duration, distance;

NewPing mySensor(ULTRASONIC_SENSOR_TRIG, ULTRASONIC_SENSOR_ECHO, 400);

void setup() {
  // Setup motor pins as "OUTPUT"
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  // Setup IR pins as "INPUT"
  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  // Stop both motors
  rotateMotor(0, 0);

  // Define digital pin 11 as an output
  pinMode(LEDR, OUTPUT);
  // Define digital pin 11 in a low status
  digitalWrite(LEDR, LOW);
}

void loop() {
  int distance = mySensor.ping_cm(); // Read distance of the ultrasonic sensor
  int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT); // Read IR sensors values
  int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT); // Read IR sensors values

  if (rightIRSensorValue == LOW && leftIRSensorValue == HIGH) {
    rotateMotor(MAX_FORWARD_MOTOR_SPEED - MAX_MOTOR_TURN_SPEED_ADJUSTMENT, MAX_FORWARD_MOTOR_SPEED + MAX_MOTOR_TURN_SPEED_ADJUSTMENT);
  }
  // Robot turns left by increasing the right motor and decreasing the left motor speed when the left sensor detects an object
  else if (rightIRSensorValue == HIGH && leftIRSensorValue == LOW) {
    rotateMotor(MAX_FORWARD_MOTOR_SPEED + MAX_MOTOR_TURN_SPEED_ADJUSTMENT, MAX_FORWARD_MOTOR_SPEED - MAX_MOTOR_TURN_SPEED_ADJUSTMENT);
  }
  // Robot moves forward if the distance is between the minimum and maximum
  else if (distance >= MIN_DISTANCE && distance <= MAX_DISTANCE) {
    rotateMotor(MAX_FORWARD_MOTOR_SPEED, MAX_FORWARD_MOTOR_SPEED);
  }
  // Motors stop
  else {
    rotateMotor(0, 0);
  }
}

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed) {
  if (rightMotorSpeed < 0) { // Right motor rotates backward if the speed is negative
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  } else if (rightMotorSpeed > 0) { // Right motor rotates forward if the speed is positive
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  } else { // Right motor stops
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);
  }

  if (leftMotorSpeed < 0) { // Left motor rotates backward if the speed is negative
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  } else if (leftMotorSpeed > 0) { // Right motor rotates forward if the speed is positive
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  } else { // Left motor stops
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);
  }

  digitalWrite(ULTRASONIC_SENSOR_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_SENSOR_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_SENSOR_TRIG, LOW);

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));
}
