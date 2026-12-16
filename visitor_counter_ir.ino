
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// Wi-Fi details
const char* ssid = "Omnytrix 2g";
const char* password = "Omnytrix@2013";

// Your Google Apps Script Web App URL
const char* scriptURL = "https://script.google.com/macros/s/AKfycbxJAK09xPDMLin86JONDDn5m8E50kbVJ2VaFhLvHCLj6azqeaAt-UYEtuzZpP0SreNw/exec";

// IR sensor pins
int IR1 = 27;
int IR2 = 26;

// Visitor counts
int entryCount = 0;
int exitCount = 0;
int insideCount = 0;

// Sensor sequence
int firstSensor = 0;

// Timing
unsigned long firstSensorTime = 0;
unsigned long sequenceTimeout = 4000;
unsigned long lastEventTime = 0;

// Prevent repeated detections
unsigned long debounceDelay = 1000;

// Previous sensor states
int previousIR1 = HIGH;
int previousIR2 = HIGH;

void setup() {
  Serial.begin(115200);

  // Configure IR sensor pins
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");
  Serial.println(WiFi.localIP());

  Serial.println("ESP32 Visitor Counter Ready");
  Serial.println("IR1 -> IR2 = ENTRY");
  Serial.println("IR2 -> IR1 = EXIT");
}

void loop() {
  // Read sensor states
  int currentIR1 = digitalRead(IR1);
  int currentIR2 = digitalRead(IR2);

  // Detect IR1 activation
  if (currentIR1 == LOW && previousIR1 == HIGH) {
    if (firstSensor == 0) {
      firstSensor = 1;
      firstSensorTime = millis();

      Serial.println("IR1 detected first");
    }
  }

  // Detect IR2 activation
  if (currentIR2 == LOW && previousIR2 == HIGH) {
    if (firstSensor == 0) {
      firstSensor = 2;
      firstSensorTime = millis();

      Serial.println("IR2 detected first");
    }
  }

  // Check for ENTRY: IR1 followed by IR2
  if (firstSensor == 1 && currentIR2 == LOW) {
    if (millis() - lastEventTime >= debounceDelay) {
      entryCount++;
      insideCount++;

      Serial.println();
      Serial.println("ENTRY DETECTED");

      sendToGoogleSheets("ENTRY");

      lastEventTime = millis();
    }

    firstSensor = 0;
  }

  // Check for EXIT: IR2 followed by IR1
  if (firstSensor == 2 && currentIR1 == LOW) {
    if (millis() - lastEventTime >= debounceDelay) {
      exitCount++;

      if (insideCount > 0) {
        insideCount--;
      }

      Serial.println();
      Serial.println("EXIT DETECTED");

      sendToGoogleSheets("EXIT");

      lastEventTime = millis();
    }

    firstSensor = 0;
  }

  // Reset if the second sensor is not reached in time
  if (firstSensor != 0 &&
      millis() - firstSensorTime > sequenceTimeout) {
    firstSensor = 0;
    Serial.println("Sensor sequence timed out");
  }

  // Save current states for edge detection
  previousIR1 = currentIR1;
  previousIR2 = currentIR2;

  delay(20);
}

void sendToGoogleSheets(String eventName) {
  // Ensure Wi-Fi is connected
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected. Data not sent.");
    return;
  }

  WiFiClientSecure client;

  // For demonstration only; skips certificate verification
  client.setInsecure();

  HTTPClient https;

  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  if (https.begin(client, scriptURL)) {
    https.addHeader("Content-Type", "application/json");

    // Create JSON data
    String jsonData = "{";
    jsonData += "\"event\":\"" + eventName + "\",";
    jsonData += "\"entries\":" + String(entryCount) + ",";
    jsonData += "\"exits\":" + String(exitCount) + ",";
    jsonData += "\"inside\":" + String(insideCount);
    jsonData += "}";

    Serial.println("Sending data to Google Sheets:");
    Serial.println(jsonData);

    // Send HTTP POST request
    int httpCode = https.POST(jsonData);

    if (httpCode > 0) {
      Serial.print("HTTP Response Code: ");
      Serial.println(httpCode);

      Serial.println("Server response:");
      Serial.println(https.getString());
    } else {
      Serial.print("HTTP request failed: ");
      Serial.println(https.errorToString(httpCode));
    }

    https.end();
  } else {
    Serial.println("Unable to connect to Google Apps Script");
  }

  // Display latest counts
  Serial.println("----------------------");
  Serial.print("Total Entries: ");
  Serial.println(entryCount);

  Serial.print("Total Exits: ");
  Serial.println(exitCount);

  Serial.print("People Inside: ");
  Serial.println(insideCount);

  Serial.println("----------------------");
}
