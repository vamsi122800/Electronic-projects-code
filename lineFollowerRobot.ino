/*
change numbers for uno and esp32 and esp8266


*/

//enable for esp32
// #define LS 34 // left sensor
// #define RS 35 // right sensor
// #define LM1 32 // left motor M1a
// #define LM2 33 // left motor M2a
// #define RM1 25 // right motor M2a
// #define RM2 26 // right motor M2b

//enable for uno
#define LS A1 // left sensor
#define RS A0 // right sensor
#define LM1 2 // left motor M1a
#define LM2 3 // left motor M2a
#define RM1 4 // right motor M2a
#define RM2 5 // right motor M2b

void setup()
{
  pinMode(LS, INPUT);
  pinMode(RS, INPUT);
  pinMode(LM1, OUTPUT);
  pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(RM2, OUTPUT);
}
void loop()
{
  if(digitalRead(LS) && digitalRead(RS)) // Finish line, stop both the motors
  {
    digitalWrite(LM1, LOW);
    digitalWrite(LM2, LOW);
    digitalWrite(RM1, LOW);
    digitalWrite(RM2, LOW);
  }
  if(digitalRead(LS) && !(digitalRead(RS))) // turn left by rotationg left motors in forward and right ones in backward direction
  {
    digitalWrite(LM1, LOW);
    digitalWrite(LM2, HIGH);
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, LOW);
  }
  if(!(digitalRead(LS)) && digitalRead(RS)) // Turn right by rotating right motors in forward and left ones in backward direction
  {
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, LOW);
    digitalWrite(RM1, LOW);
    digitalWrite(RM2, HIGH);
  }

  if(!(digitalRead(LS)) && !(digitalRead(RS))) // Move Forward on line
  {
    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, LOW);
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, LOW);
  }
}