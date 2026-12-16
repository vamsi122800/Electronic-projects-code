#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- SENSOR PINS ----------------

const int SOIL1_PIN = A0;   // UPPER SOIL - 70%
const int SOIL2_PIN = A1;   // LOWER SOIL - 40%
const int RAIN_PIN = A2;

const int VIB_PIN = 2;      // SW-520D vibration sensor
const int TILT_PIN = 7;     // Tilt sensor

// ---------------- OUTPUT PINS ----------------

const int LED_GREEN = 3;
const int LED_YELLOW = 4;
const int LED_RED = 5;

const int BUZZER = 6;

// ---------------- SOIL VALUES ----------------

const int DRY_VALUE = 950;
const int WET_VALUE = 300;

// ---------------- ALERT DELAY ----------------

const unsigned long VIBRATION_DELAY = 3000;
const unsigned long TILT_DELAY = 3000;


// =================================================
// SOIL PERCENTAGE FUNCTION
// =================================================

int toPercentage(int raw)
{
  int p = map(raw, DRY_VALUE, WET_VALUE, 0, 100);

  if (p < 0)
  {
    p = 0;
  }

  if (p > 100)
  {
    p = 100;
  }

  return p;
}


// =================================================
// SETUP
// =================================================

void setup()
{
  Serial.begin(9600);

  // Sensors
  pinMode(VIB_PIN, INPUT);
  pinMode(TILT_PIN, INPUT);

  // LEDs
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  // Buzzer
  pinMode(BUZZER, OUTPUT);

  // LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("LANDSLIDE");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM");

  delay(2000);

  lcd.clear();
}


// =================================================
// MAIN LOOP
// =================================================

void loop()
{
  // ---------------- READ SOIL ----------------

  int s1 = toPercentage(analogRead(SOIL1_PIN));
  int s2 = toPercentage(analogRead(SOIL2_PIN));

  // ---------------- READ RAIN ----------------

  int rainRaw = analogRead(RAIN_PIN);

  int rainPercent = map(rainRaw, 1023, 300, 0, 100);

  if (rainPercent < 0)
  {
    rainPercent = 0;
  }

  if (rainPercent > 100)
  {
    rainPercent = 100;
  }

  // ---------------- READ VIBRATION ----------------

  int vib = digitalRead(VIB_PIN);

  // ---------------- READ TILT ----------------

  int tilt = digitalRead(TILT_PIN);

  // ---------------- CONDITIONS ----------------

  bool isRaining = rainRaw < 600;

  bool heavyRain = rainRaw < 400;

  bool upperWet = s1 >= 70;

  bool lowerWet = s2 >= 40;


  // =================================================
  // SERIAL MONITOR
  // =================================================

  Serial.print("UPPER:");
  Serial.print(s1);
  Serial.print("%  ");

  Serial.print("LOWER:");
  Serial.print(s2);
  Serial.print("%  ");

  Serial.print("RAIN:");
  Serial.print(rainPercent);
  Serial.print("%  ");

  Serial.print("VIB:");
  Serial.print(vib);

  Serial.print("  TILT:");
  Serial.println(tilt);


  // =================================================
  // 1. TILT ALERT
  // =================================================

  if (tilt == HIGH)
  {
    Serial.println("!!! TILT DETECTED !!!");

    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, HIGH);

    tone(BUZZER, 1000);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("TILT ALERT");

    lcd.setCursor(0, 1);
    lcd.print("LANDSLIDE RISK");

    // Keep alert ON for 3 seconds
    delay(TILT_DELAY);

    noTone(BUZZER);

    Serial.println("TILT ALERT END");

    return;
  }


  // =================================================
  // 2. VIBRATION ALERT
  // =================================================

  if (vib == HIGH)
  {
    Serial.println("!!! VIBRATION DETECTED !!!");

    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, HIGH);

    tone(BUZZER, 1000);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("VIBRATION ALERT");

    lcd.setCursor(0, 1);
    lcd.print("LANDSLIDE RISK");

    // Keep alert ON for 3 seconds
    delay(VIBRATION_DELAY);

    noTone(BUZZER);

    Serial.println("VIBRATION ALERT END");

    return;
  }


  // =================================================
  // 3. RED = LANDSLIDE DANGER
  // =================================================

  if ((upperWet && lowerWet) ||
      (heavyRain && (upperWet || lowerWet)))
  {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, HIGH);

    tone(BUZZER, 1000);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("LANDSLIDE ALERT");

    lcd.setCursor(0, 1);

    lcd.print("R:");
    lcd.print(rainPercent);
    lcd.print("% U:");
    lcd.print(s1);
    lcd.print("%");
  }


  // =================================================
  // 4. YELLOW = WARNING
  // =================================================

  else if (upperWet || lowerWet || isRaining)
  {
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_RED, LOW);

    tone(BUZZER, 600);

    delay(250);

    noTone(BUZZER);

    delay(250);

    lcd.clear();

    lcd.setCursor(0, 0);

    if (upperWet)
    {
      lcd.print("UPPER WET 70%+");
    }

    else if (lowerWet)
    {
      lcd.print("LOWER WET 40%+");
    }

    else
    {
      lcd.print("RAIN WARNING");
    }

    lcd.setCursor(0, 1);

    lcd.print("R:");
    lcd.print(rainPercent);
    lcd.print("% L:");
    lcd.print(s2);
    lcd.print("%");
  }


  // =================================================
  // 5. GREEN = SAFE
  // =================================================

  else
  {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, LOW);

    noTone(BUZZER);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("STATUS: SAFE");

    lcd.setCursor(0, 1);

    lcd.print("U:");
    lcd.print(s1);
    lcd.print("% L:");
    lcd.print(s2);
    lcd.print("%");
  }


  delay(1000);
}