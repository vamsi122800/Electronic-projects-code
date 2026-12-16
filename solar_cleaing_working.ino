
int IN1 = 8;
int IN2 = 9;
int IN3 = 10;
int IN4 = 11;

int FRONT_TRIG = 12;
int FRONT_ECHO = 13;

int LEFT_TRIG = 4;
int LEFT_ECHO = 5;

int BACK_TRIG = 6;
int BACK_ECHO = 7;

int RIGHT_TRIG = A0;
int RIGHT_ECHO = A1;

int LEFT_SPEED = 2;
int RIGHT_SPEED = 3;

volatile unsigned long leftTurnPulses = 0;
volatile unsigned long rightTurnPulses = 0;

volatile unsigned long leftRPMPulses = 0;
volatile unsigned long rightRPMPulses = 0;

int FIRST_TURN_PULSES = 24;
int SECOND_TURN_PULSES = 23;

int PULSES_PER_REVOLUTION = 20;

int LANE_MOVE_TIME = 500;

unsigned long previousTime = 0;
unsigned long actionStartTime = 0;

unsigned long TURN_TIMEOUT = 10000;

int state = 0;

float getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return 999;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}

void countLeft()
{
  leftTurnPulses++;
  leftRPMPulses++;
}

void countRight()
{
  rightTurnPulses++;
  rightRPMPulses++;
}

void moveForward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopRobot()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnLeft()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void resetTurnPulses()
{
  noInterrupts();

  leftTurnPulses = 0;
  rightTurnPulses = 0;

  interrupts();
}

void updateRPM()
{
  if (millis() - previousTime >= 1000)
  {
    unsigned long leftCount;
    unsigned long rightCount;

    noInterrupts();

    leftCount = leftRPMPulses;
    rightCount = rightRPMPulses;

    leftRPMPulses = 0;
    rightRPMPulses = 0;

    interrupts();

    unsigned long leftRPM =
      (leftCount * 60UL) / PULSES_PER_REVOLUTION;

    unsigned long rightRPM =
      (rightCount * 60UL) / PULSES_PER_REVOLUTION;

    previousTime = millis();

    Serial.print("Left RPM: ");
    Serial.print(leftRPM);

    Serial.print(" | Right RPM: ");
    Serial.println(rightRPM);
  }
}

void readSensors(float &frontDistance,
                 float &leftDistance,
                 float &backDistance,
                 float &rightDistance)
{
  frontDistance = getDistance(FRONT_TRIG, FRONT_ECHO);
  leftDistance = getDistance(LEFT_TRIG, LEFT_ECHO);
  backDistance = getDistance(BACK_TRIG, BACK_ECHO);
  rightDistance = getDistance(RIGHT_TRIG, RIGHT_ECHO);

  Serial.print("Front: ");
  Serial.print(frontDistance);

  Serial.print(" | Left: ");
  Serial.print(leftDistance);

  Serial.print(" | Back: ");
  Serial.print(backDistance);

  Serial.print(" | Right: ");
  Serial.println(rightDistance);
}

void setup()
{
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);

  pinMode(LEFT_TRIG, OUTPUT);
  pinMode(LEFT_ECHO, INPUT);

  pinMode(BACK_TRIG, OUTPUT);
  pinMode(BACK_ECHO, INPUT);

  pinMode(RIGHT_TRIG, OUTPUT);
  pinMode(RIGHT_ECHO, INPUT);

  pinMode(LEFT_SPEED, INPUT);
  pinMode(RIGHT_SPEED, INPUT);

  attachInterrupt(digitalPinToInterrupt(LEFT_SPEED), countLeft, FALLING);
  attachInterrupt(digitalPinToInterrupt(RIGHT_SPEED), countRight, FALLING);

  stopRobot();

  Serial.println("SOLAR PANEL CLEANING ROBOT STARTED");

  Serial.println("FIRST LEFT TURN: 35 PULSES");
  Serial.println("SECOND LEFT TURN: 36 PULSES");
}

// STATE 0: Initial forward movement
void loop()
{
  updateRPM();

  if (state == 0)
  {
    float frontDistance;
    float leftDistance;
    float backDistance;
    float rightDistance;

    readSensors(frontDistance, leftDistance,
                backDistance, rightDistance);

    if (frontDistance == 999 ||
        leftDistance == 999 ||
        backDistance == 999)
    {
      stopRobot();

      Serial.println("SENSOR ERROR - STOPPED");
    }

    // First front edge detected
    else if (frontDistance > 6 &&
             leftDistance < 6 &&
             backDistance < 6)
    {
      stopRobot();

      resetTurnPulses();

      actionStartTime = millis();

      state = 1;

      Serial.println("FIRST FRONT EDGE DETECTED");
      Serial.println("FIRST LEFT TURN STARTED - 35 PULSES");
    }

    // All three required sensors below 6 cm
    else if (frontDistance < 6 &&
             leftDistance < 6 &&
             backDistance < 6)
    {
      moveForward();

      Serial.println("MOVING FORWARD");
    }

    else
    {
      stopRobot();

      Serial.println("ROBOT STOPPED");
    }
  }

  // STATE 1: First LEFT turn - 35 pulses
  else if (state == 1)
  {
    unsigned long leftCount;

    noInterrupts();
    leftCount = leftTurnPulses;
    interrupts();

    if (leftCount >= FIRST_TURN_PULSES)
    {
      stopRobot();

      actionStartTime = millis();

      state = 2;

      Serial.println("FIRST TURN COMPLETED - 35 PULSES");
      Serial.println("MOVING FORWARD FOR 500 MS");
    }

    else if (millis() - actionStartTime >= TURN_TIMEOUT)
    {
      stopRobot();

      state = 5;

      Serial.println("FIRST TURN TIMEOUT - ROBOT STOPPED");
    }

    else
    {
      turnLeft();
    }
  }

  // STATE 2: Move forward for 500 ms
  else if (state == 2)
  {
    moveForward();

    if (millis() - actionStartTime >= LANE_MOVE_TIME)
    {
      stopRobot();

      resetTurnPulses();

      actionStartTime = millis();

      state = 3;

      Serial.println("LANE MOVEMENT COMPLETED");
      Serial.println("SECOND LEFT TURN STARTED - 36 PULSES");
    }
  }

  // STATE 3: Second LEFT turn - 36 pulses
  else if (state == 3)
  {
    unsigned long leftCount;

    noInterrupts();
    leftCount = leftTurnPulses;
    interrupts();

    if (leftCount >= SECOND_TURN_PULSES)
    {
      stopRobot();

      state = 4;

      Serial.println("SECOND TURN COMPLETED - 36 PULSES");
      Serial.println("CONTINUE FORWARD");
    }

    else if (millis() - actionStartTime >= TURN_TIMEOUT)
    {
      stopRobot();

      state = 5;

      Serial.println("SECOND TURN TIMEOUT - ROBOT STOPPED");
    }

    else
    {
      turnLeft();
    }
  }

  // STATE 4: Continue forward until next front edge
  else if (state == 4)
  {
    float frontDistance;
    float leftDistance;
    float backDistance;
    float rightDistance;

    readSensors(frontDistance, leftDistance,
                backDistance, rightDistance);

    if (frontDistance == 999 ||
        leftDistance == 999 ||
        backDistance == 999)
    {
      stopRobot();

      state = 5;

      Serial.println("SENSOR ERROR - ROBOT STOPPED");
    }

    // Next front edge detected
    else if (frontDistance > 6)
    {
      stopRobot();

      state = 5;

      Serial.println("NEXT FRONT EDGE DETECTED");
      Serial.println("ROBOT STOPPED PERMANENTLY");
    }

    // Continue forward
    else if (frontDistance < 6 &&
             leftDistance < 6 &&
             backDistance < 6)
    {
      moveForward();

      Serial.println("MOVING FORWARD");
    }

    else
    {
      stopRobot();

      Serial.println("DISTANCE LIMIT - STOPPED");
    }
  }

  // STATE 5: Permanent stop
  else if (state == 5)
  {
    stopRobot();
  }

  delay(10);
}
