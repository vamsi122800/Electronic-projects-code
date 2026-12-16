
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo gasServo;

int MQ6_PIN = A0;

int LED_GREEN = 3;
int LED_RED = 4;

int BUZZER = 6;
int RELAY_PIN = 7;
int SERVO_PIN = 9;

// Gas level conversion
int GAS_MIN = 450;
int GAS_MAX = 600;

// Gas alarm percentage
int GAS_THRESHOLD_PERCENT = 50;

void setup()
{
  Serial.begin(9600);

  pinMode(MQ6_PIN, INPUT);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // Relay OFF (active-LOW module)
  digitalWrite(RELAY_PIN, HIGH);

  gasServo.attach(SERVO_PIN);
  gasServo.write(0);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LPG GAS");

  lcd.setCursor(0, 1);
  lcd.print("DETECTION SYSTEM");

  delay(3000);
  lcd.clear();

  Serial.println("==============================");
  Serial.println("LPG GAS DETECTION SYSTEM");
  Serial.println("==============================");
}

void loop()
{
  int gasValue = analogRead(MQ6_PIN);

  // Convert raw value to percentage
  int gasPercent = map(gasValue, GAS_MIN, GAS_MAX, 0, 100);

  // Limit percentage between 0 and 100
  if (gasPercent < 0)
  {
    gasPercent = 0;
  }

  if (gasPercent > 100)
  {
    gasPercent = 100;
  }

  Serial.print("MQ-6 Raw Value: ");
  Serial.print(gasValue);

  Serial.print(" | GAS LEVEL: ");
  Serial.print(gasPercent);
  Serial.println("%");

  // GAS LEVEL ABOVE 50%
  if (gasPercent > GAS_THRESHOLD_PERCENT)
  {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);

    digitalWrite(BUZZER, HIGH);

    // Relay ON (active-LOW)
    digitalWrite(RELAY_PIN, LOW);

    // Servo moves to 45 degrees
    gasServo.write(45);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("!!! LPG GAS !!!");

    lcd.setCursor(0, 1);
    lcd.print("GAS LEVEL:");
    lcd.print(gasPercent);
    lcd.print("%");

    Serial.println("!!! GAS DETECTED !!!");
    Serial.println("BUZZER: ON");
    Serial.println("RELAY: ON");
    Serial.println("SERVO: 45 DEG");
  }
  // GAS LEVEL 50% OR BELOW
  else
  {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);

    digitalWrite(BUZZER, LOW);

    // Relay OFF (active-LOW)
    digitalWrite(RELAY_PIN, HIGH);

    // Servo returns to 0 degrees
    gasServo.write(0);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("STATUS: SAFE");

    lcd.setCursor(0, 1);
    lcd.print("GAS LEVEL:");
    lcd.print(gasPercent);
    lcd.print("%");

    Serial.println("STATUS: SAFE");
    Serial.println("BUZZER: OFF");
    Serial.println("RELAY: OFF");
    Serial.println("SERVO: 0 DEG");
  }

  Serial.println("----------------------------");

  delay(1000);
}