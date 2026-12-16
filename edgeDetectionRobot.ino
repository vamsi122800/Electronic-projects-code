#define LS A0 // left sensor
#define RS A1 // right sensor

int left_motor_1=2;
int left_motor_2=3;
int right_motor_1=4;
int right_motor_2=5;
int buzzer = 8; 

void setup()
{
  pinMode(LS, INPUT);
  pinMode(RS, INPUT);
  pinMode(right_motor_1, OUTPUT);
  pinMode(right_motor_2, OUTPUT);
  pinMode(left_motor_1, OUTPUT);
  pinMode(left_motor_2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  Serial.begin(9600);
}
void loop()
{
  if(digitalRead(LS) && digitalRead(RS)) // Finish line, stop both the motors
  {
    digitalWrite(right_motor_1, LOW);
    digitalWrite(right_motor_2,LOW);
    digitalWrite(left_motor_1, LOW);
    digitalWrite(left_motor_2, LOW);
    Serial.println("stop");
    delay(30);
  }
  if(!digitalRead(LS) && (digitalRead(RS))) // turn left by rotationg left motors in forward and right ones in backward direction
  {
    digitalWrite(right_motor_1, HIGH);
    digitalWrite(right_motor_2, LOW);
    digitalWrite(left_motor_1, LOW);
    digitalWrite(left_motor_2, HIGH);
    Serial.println("left");
    digitalWrite(buzzer, HIGH);  
    delay(30);
    digitalWrite(buzzer, LOW);
  }
  if((digitalRead(LS)) && !digitalRead(RS)) // Turn right by rotating right motors in forward and left ones in backward direction
  {
    digitalWrite(right_motor_1, LOW);
    digitalWrite(right_motor_2, HIGH);
    digitalWrite(left_motor_1, HIGH);
    digitalWrite(left_motor_2, LOW);
    Serial.println("right");
    digitalWrite(buzzer, HIGH);  
    delay(30);
    digitalWrite(buzzer, LOW);
  }

  if(!(digitalRead(LS)) && !(digitalRead(RS))) // Move Forward on line
  {
    digitalWrite(right_motor_1, HIGH);
    digitalWrite(right_motor_2,LOW);
    digitalWrite(left_motor_1, HIGH);
    digitalWrite(left_motor_2, LOW);
    Serial.println("forward");
  }
}
