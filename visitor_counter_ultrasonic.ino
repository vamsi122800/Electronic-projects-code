
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor A pins
int trigA = 7;
int echoA = 8;

// Sensor B pins
int trigB = 9;
int echoB = 10;

int visitorCount = 0;

int distanceA;
int distanceB;

int detectionDistance = 50;

int stage = 0;

unsigned long startTime = 0;

void setup()
{
  pinMode(trigA, OUTPUT);
  pinMode(echoA, INPUT);

  pinMode(trigB, OUTPUT);
  pinMode(echoB, INPUT);

  lcd.begin();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("VISITOR COUNTER");

  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  delay(2000);
  lcd.clear();

  displayCount();
}

void loop()
{
  distanceA = getDistance(trigA, echoA);

  delay(60);

  distanceB = getDistance(trigB, echoB);

  bool sensorA = (distanceA > 0 && distanceA < detectionDistance);
  bool sensorB = (distanceB > 0 && distanceB < detectionDistance);

  // Start detection
  if (stage == 0)
  {
    if (sensorA && !sensorB)
    {
      stage = 1;
      startTime = millis();
    }
    else if (sensorB && !sensorA)
    {
      stage = 2;
      startTime = millis();
    }
  }

  // Sensor A first, Sensor B second = ENTRY
  else if (stage == 1)
  {
    if (sensorB)
    {
      visitorCount++;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("VISITOR ENTERED");

      stage = 3;
      displayCount();
    }

    else if (millis() - startTime > 2000)
    {
      stage = 3;
    }
  }

  // Sensor B first, Sensor A second = EXIT
  else if (stage == 2)
  {
    if (sensorA)
    {
      if (visitorCount > 0)
      {
        visitorCount--;
      }

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("VISITOR EXITED");

      stage = 3;
      displayCount();
    }

    else if (millis() - startTime > 2000)
    {
      stage = 3;
    }
  }

  // Wait until both sensors become clear
  else if (stage == 3)
  {
    if (!sensorA && !sensorB)
    {
      stage = 0;
      displayCount();
    }
  }

  delay(50);
}

// Ultrasonic distance function
int getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0)
  {
    return 0;
  }

  int distance = duration * 0.034 / 2;

  return distance;
}

// LCD visitor count
void displayCount()
{
  lcd.setCursor(0, 1);
  lcd.print("Visitors:       ");

  lcd.setCursor(10, 1);
  lcd.print(visitorCount);
}
