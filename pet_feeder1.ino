#include <Servo.h>

Servo servo;

const int irSensor = 2;
const int servoPin = 9;

void setup() {
  pinMode(irSensor, INPUT);
  
  servo.attach(servoPin);
  servo.write(0);
}

void loop() {
  int sensorValue = digitalRead(irSensor);

  if (sensorValue == LOW) {
    // Object detected
    servo.write(90);
  } 
  else {
    // No object
    servo.write(0);
  }

  delay(100);
}
