
#include <IRremote.hpp>

// IR Receiver
int IR_PIN = 2;

// MAX7219 Eye Display
int DIN = 11;
int CLK = 13;
int CS = 10;

// L298N Motor Driver
int IN1 = 4;
int IN2 = 5;
int IN3 = 6;
int IN4 = 7;

// Eye remote codes
#define BUTTON_1 0x47
#define BUTTON_2 0x46
#define BUTTON_3 0x45
#define BUTTON_4 0x44
#define BUTTON_5 0x40
#define BUTTON_6 0x43
#define BUTTON_7 0x07

// Motor remote codes
#define REMOTE_UP    0x18
#define REMOTE_LEFT  0x08
#define REMOTE_DOWN  0x52
#define REMOTE_RIGHT 0x5A

// Motor movement duration
int motorTime = 1000;

// Eye closing pattern
byte closeEye[8] = {
  0, 0, 0, 0, B01111110, 0, 0, 0
};

// --------------------------------
// SEND DATA TO MAX7219 DISPLAYS
// --------------------------------

void sendData(byte addr, byte left, byte right)
{
  digitalWrite(CS, LOW);

  shiftOut(DIN, CLK, MSBFIRST, addr);
  shiftOut(DIN, CLK, MSBFIRST, right);

  shiftOut(DIN, CLK, MSBFIRST, addr);
  shiftOut(DIN, CLK, MSBFIRST, left);

  digitalWrite(CS, HIGH);
}

// --------------------------------
// REVERSE BITS FOR RIGHT EYE
// --------------------------------

byte flipBits(byte b)
{
  b = (b & 0xF0) >> 4 | (b & 0x0F) << 4;
  b = (b & 0xCC) >> 2 | (b & 0x33) << 2;
  b = (b & 0xAA) >> 1 | (b & 0x55) << 1;

  return b;
}

// --------------------------------
// DRAW BOTH EYES
// --------------------------------

void drawEyes(int pupilX, int pupilY)
{
  // Mirror pupil position for right display
  int rightPupilX = 6 - pupilX;

  for (int row = 0; row < 8; row++)
  {
    byte leftEye = 0;
    byte rightEye = 0;

    for (int col = 0; col < 8; col++)
    {
      float dx = col - 3.5;
      float dy = row - 3.5;

      // Rounded eye shape
      bool whiteEye = (dx * dx + dy * dy <= 12.5);

      // Left eye pupil
      bool leftPupil =
        (col >= pupilX && col < pupilX + 2 &&
         row >= pupilY && row < pupilY + 2);

      // Right eye pupil
      bool rightPupil =
        (col >= rightPupilX && col < rightPupilX + 2 &&
         row >= pupilY && row < pupilY + 2);

      if (whiteEye && !leftPupil)
      {
        bitSet(leftEye, 7 - col);
      }

      if (whiteEye && !rightPupil)
      {
        bitSet(rightEye, 7 - col);
      }
    }

    sendData(row + 1, leftEye, flipBits(rightEye));
  }
}

// --------------------------------
// EYE EXPRESSIONS
// --------------------------------

void centerEyes()
{
  drawEyes(3, 3);
}

void lookLeft()
{
  drawEyes(1, 3);
}

void lookRight()
{
  drawEyes(5, 3);
}

void lookUp()
{
  drawEyes(3, 1);
}

void lookDown()
{
  drawEyes(3, 5);
}

// --------------------------------
// CLOSE BOTH EYES
// --------------------------------

void closeEyes()
{
  for (int row = 0; row < 8; row++)
  {
    sendData(
      row + 1,
      closeEye[row],
      flipBits(closeEye[7 - row])
    );
  }
}

// --------------------------------
// BLINK EYES
// --------------------------------

void blinkEyes()
{
  closeEyes();
  delay(250);
  centerEyes();
}

// --------------------------------
// MOTOR CONTROL
// --------------------------------

void stopMotors()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft()
{
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight()
{
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// --------------------------------
// MOVE FOR 500 MS AND STOP
// --------------------------------

void runMotor(void (*movement)())
{
  stopMotors();

  movement();

  delay(motorTime);

  stopMotors();
}

// --------------------------------
// SETUP
// --------------------------------

void setup()
{
  Serial.begin(9600);

  // MAX7219 pins
  pinMode(DIN, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(CS, OUTPUT);

  digitalWrite(CS, HIGH);

  // Initialize both MAX7219 displays
  sendData(0x0C, 0x01, 0x01);
  sendData(0x09, 0x00, 0x00);
  sendData(0x0B, 0x07, 0x07);
  sendData(0x0A, 0x08, 0x08);

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  // Start IR receiver
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  // Initial eye expression
  centerEyes();

  Serial.println("ROBOT READY");
}

// --------------------------------
// MAIN LOOP
// --------------------------------

void loop()
{
  if (IrReceiver.decode())
  {
    if (!(IrReceiver.decodedIRData.flags &
          IRDATA_FLAGS_IS_REPEAT))
    {
      byte command = IrReceiver.decodedIRData.command;

      Serial.print("IR Command: 0x");
      Serial.println(command, HEX);

      switch (command)
      {
        // EYE CONTROL

        case BUTTON_1:
          centerEyes();
          break;

        case BUTTON_2:
          lookLeft();
          break;

        case BUTTON_3:
          lookRight();
          break;

        case BUTTON_4:
          lookUp();
          break;

        case BUTTON_5:
          lookDown();
          break;

        case BUTTON_6:
          blinkEyes();
          break;

        case BUTTON_7:
          closeEyes();
          break;

        // MOTOR CONTROL

        case REMOTE_UP:
          runMotor(moveForward);
          break;

        case REMOTE_DOWN:
          runMotor(moveBackward);
          break;

        case REMOTE_LEFT:
          runMotor(turnLeft);
          break;

        case REMOTE_RIGHT:
          runMotor(turnRight);
          break;
      }
    }

    IrReceiver.resume();
  }
}
