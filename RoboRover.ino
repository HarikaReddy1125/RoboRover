#include <Servo.h>

// HC-SR04 ultrasonic sensor
#define TRIG_PIN 12
#define ECHO_PIN 11

// L293D motor driver control pins
// Left motor uses L293D pins 1, 2, 7 (enable, inputs)
// Right motor uses L293D pins 9, 10, 15 (enable, inputs)
#define ENA 5
#define ENB 6
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10

// SG90 servo signal pin
#define SERVO_PIN 3

Servo scanner;

const int SAFE_DISTANCE = 20;  // centimeters
const int MOTOR_SPEED = 180;   // PWM range: 0-255

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  scanner.attach(SERVO_PIN);
  scanner.write(90);

  stopCar();
  delay(1000);
  Serial.println("L293D Autonomous Robot Car Started!");
}

void loop() {
  scanner.write(90);
  delay(200);

  int distance = getDistance();

  Serial.print("Front Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > SAFE_DISTANCE) {
    moveForward();
  } else {
    avoidObstacle();
  }

  delay(50);
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  // If no echo is received, treat it as an invalid/far reading.
  // For safety-critical use, change this behavior to stop the car.
  if (duration == 0) {
    return 400;
  }

  return (int)(duration * 0.0343 / 2.0);
}

void setMotorSpeed(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void moveForward() {
  setMotorSpeed(MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  setMotorSpeed(MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  setMotorSpeed(MOTOR_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  setMotorSpeed(MOTOR_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  setMotorSpeed(0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void avoidObstacle() {
  stopCar();
  delay(300);

  moveBackward();
  delay(350);

  stopCar();
  delay(300);

  // Scan left
  scanner.write(150);
  delay(500);
  int leftDistance = getDistance();

  // Scan right
  scanner.write(30);
  delay(500);
  int rightDistance = getDistance();

  // Face forward again
  scanner.write(90);
  delay(300);

  Serial.print("Left Distance: ");
  Serial.println(leftDistance);
  Serial.print("Right Distance: ");
  Serial.println(rightDistance);

  if (leftDistance > rightDistance && leftDistance > SAFE_DISTANCE) {
    turnLeft();
    delay(500);
  } else if (rightDistance > SAFE_DISTANCE) {
    turnRight();
    delay(500);
  } else {
    // Both directions are blocked
    moveBackward();
    delay(600);
  }

  stopCar();
  delay(200);
}
