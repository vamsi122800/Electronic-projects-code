
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic sensor pins
int trigPin = 2;
int echoPin = 3;

long duration;
int distance;

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Bluetooth communication
  Serial.begin(9600);

  // LCD initialization
  lcd.begin();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("ROAD MONITOR");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM START");

  delay(2000);
  lcd.clear();
}

void loop()
{
  // Trigger ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read distance
  duration = pulseIn(echoPin, HIGH, 30000);

  lcd.clear();

  if (duration == 0)
  {
    lcd.setCursor(0, 0);
    lcd.print("NO OBJECT");

    Serial.println("NO OBJECT");
  }
  else
  {
    distance = duration * 0.034 / 2;

    if (distance > 15)
    {
      // Pothole detected
      lcd.setCursor(0, 0);
      lcd.print("ROAD POTHOLE");

      lcd.setCursor(0, 1);
      lcd.print("DETECTED");

      Serial.println("ROAD POTHOLE DETECTED");
    }
    else
    {
      // Road clear
      lcd.setCursor(0, 0);
      lcd.print("ROAD IS CLEAR");

      lcd.setCursor(0, 1);
      lcd.print("Distance:");
      lcd.print(distance);
      lcd.print("cm");

      Serial.print("ROAD IS CLEAR - ");
      Serial.print(distance);
      Serial.println(" cm");
    }
  }

  delay(500);
}
