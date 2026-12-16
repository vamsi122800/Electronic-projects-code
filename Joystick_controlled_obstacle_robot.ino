                            //assign UNO board pins to sensor, motors and other devices for robot working
const int trigPin = 9;      // Connect trigger pin of ultrasonic sensor to 9 pin of UNO board
const int echoPin = 10;     // Connect echo pin of ultrasonic sensor to 10 pin of UNO board

int left_motor_1=2;        // Connect right side motor 1st wire to 2 pin of UNO board
int left_motor_2=3;        // Connect right side motor 2nd wire to 3 pin of UNO board
int right_motor_1=4;         // Connect left side motor 1st wire to 4 pin of UNO board
int right_motor_2=5;         /* Connect left side motor 2nd wire to 5 pin of UNO board*/
int buzzer = 6; 

const int x_position=A0;
const int y_position=A1;

long duration;              // This is a variable to store the duration of ultrasonic signal
int distance;               // This is a variable to store the distance measured by ultrasonic sensor

void setup() 
{
                                    //setup ultrasonic sensor and motors as Output or input devices
  pinMode(trigPin, OUTPUT);         // Set the trigger pin of ultrasonic sensor as Output from UNO board to send signals out
  pinMode(echoPin, INPUT);          // Set the echo pin of ultrasonic sensor as input to UNO board to read the recieved signals
                                    //Set all motor pins as outputs to UNO board to send signals to run the motors
  pinMode(x_position, INPUT);
  pinMode(y_position, INPUT);
  pinMode(right_motor_1, OUTPUT);
  pinMode(right_motor_2, OUTPUT);
  pinMode(left_motor_1, OUTPUT);
  pinMode(left_motor_2, OUTPUT);
  pinMode(buzzer,OUTPUT);
  Serial.begin(9600);               // Starts the serial communication with specified speed
}

//set the default position of robot as stop
void rest()
{
        //to hold robot in stop position by default
  digitalWrite(right_motor_1, LOW);
  digitalWrite(right_motor_2,LOW);
  digitalWrite(left_motor_1, LOW);
  digitalWrite(left_motor_2, LOW);
}

void loop() 
{
  int x_value = analogRead(x_position);
  int y_value = analogRead(y_position);
                                      // run the ultrasonic sensor
                                      //We have to send the signal sound out of ultrasonic sensor
  digitalWrite(trigPin, LOW);         // To make trigger pin clear from any values by making it to zero value
  delayMicroseconds(2);               // wait for 2 microseconds after making trigger pin zero
  digitalWrite(trigPin, HIGH);        // Sets the trigPin on HIGH state
  delayMicroseconds(10);              // Hold trigger pin on HIGH state for 10 Microseconds
  digitalWrite(trigPin, LOW);         // Stop the trigger pin or turn off the trigger pin HIGH state
  
                                      //calculate the distance measured by sensor
  duration = pulseIn(echoPin, HIGH);  // Read how much time HIGH value of signal received at echo pin and store it in DURATION variable
  distance = duration*0.034/2;        // Calculating the distance based on duration

  Serial.print(" X value: ");
  Serial.println ( x_value);
  Serial.print( " Y value: ");
  Serial.println (y_value);
  Serial.print ( " distance ");
  Serial.println (distance);
  //delay(1000);
  if(distance>10 && x_value < 300)        // we are making robot move forward if distance is more than 30 cm and Joystick is upside...
  {
    
         digitalWrite(right_motor_1, HIGH);
     digitalWrite(right_motor_2,LOW);
     digitalWrite(left_motor_1, HIGH);
     digitalWrite(left_motor_2, LOW);
    delay(200);
    rest();
  }
  if(distance<=30 && x_value< 300)     // stop robot if distance is less than 30 cm   
  {
    rest();
    digitalWrite(buzzer,HIGH);
    delay(200);
    digitalWrite(buzzer,LOW);
  }
  if(x_value > 700)
  {
     digitalWrite(right_motor_1, LOW);
    digitalWrite(right_motor_2, HIGH);
    digitalWrite(left_motor_1, LOW);
    digitalWrite(left_motor_2, HIGH);
    delay(200);
    rest();
  }
  if(y_value > 700)
  {
     digitalWrite(right_motor_1, HIGH);
    digitalWrite(right_motor_2, LOW);
    digitalWrite(left_motor_1, LOW);
    digitalWrite(left_motor_2, HIGH);
    delay(200);
    rest();
  }
  if(y_value < 300)
  {
        digitalWrite(right_motor_1, LOW);
    digitalWrite(right_motor_2, HIGH);
    digitalWrite(left_motor_1, HIGH);
    digitalWrite(left_motor_2, LOW);
    delay(200);
    rest();
  }
}
