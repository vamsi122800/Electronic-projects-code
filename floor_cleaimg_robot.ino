// Drive motors (first L293D)
const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;

// Continuous motor (second L293D)
const int M3_IN1 = 6;
const int M3_IN2 = 7;

// Relay
const int RELAY = 5;
const int RELAY_ON = LOW;    // Most relay modules are active LOW.
const int RELAY_OFF = HIGH;  // Swap these two if yours works in reverse.

char command;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(M3_IN1, OUTPUT);
  pinMode(M3_IN2, OUTPUT);

  digitalWrite(RELAY, RELAY_OFF);  // set level first to avoid a click at startup
  pinMode(RELAY, OUTPUT);

  Serial.begin(9600);

  stopRobot();
  startMotor3();  // runs continuously from power-on
}

void loop() {
  if (Serial.available() > 0) {
    command = Serial.read();

    if (command == 'F' || command == 'f') {
      forward();
    }
    else if (command == 'B' || command == 'b') {
      backward();
    }
    else if (command == 'L' || command == 'l') {
      left();
    }
    else if (command == 'R' || command == 'r') {
      right();
    }
    else if (command == 'S' || command == 's') {
      stopRobot();  // stops the wheels only
    }
    else if (command == 'O' || command == 'o') {
      digitalWrite(RELAY, RELAY_ON);
    }
    else if (command == 'X' || command == 'x') {
      digitalWrite(RELAY, RELAY_OFF);
    }
  }
}

void startMotor3() {
  digitalWrite(M3_IN1, HIGH);  // swap HIGH/LOW to reverse direction
  digitalWrite(M3_IN2, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}