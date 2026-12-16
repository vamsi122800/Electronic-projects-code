
#include <WiFi.h>

// Main WiFi router details
const char* MAIN_SSID = "Omnytrix 2g";
const char* MAIN_PASSWORD = "Omnytrix@2013";

// Repeater WiFi details
const char* REPEATER_SSID = "SaamalaGroup2026";
const char* REPEATER_PASSWORD = "Forte9@2026";

// Previous connected device count
int previousDevices = -1;

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 WIFI REPEATER");
  Serial.println("==============================");

  // Enable Station mode
  WiFi.mode(WIFI_STA);

  // Connect to main router
  WiFi.begin(MAIN_SSID, MAIN_PASSWORD);

  Serial.print("Connecting to Main Router");

  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println("Main Router Connected!");

  Serial.print("Main Router IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("Main Router Signal: ");
  Serial.println(WiFi.RSSI());

  // Enable Access Point and Station mode
  WiFi.mode(WIFI_AP_STA);

  // Configure repeater IP
  IPAddress localIP(192, 168, 4, 1);
  IPAddress gateway(192, 168, 4, 1);
  IPAddress subnet(255, 255, 255, 0);

  WiFi.softAPConfig(localIP, gateway, subnet);

  // Use the main router's WiFi channel
  int channel = WiFi.channel();

  // Start repeater hotspot
  bool started = WiFi.softAP(
    REPEATER_SSID,
    REPEATER_PASSWORD,
    channel,
    false,
    4
  );

  if (started)
  {
    Serial.println();
    Serial.println("Hotspot Started!");

    Serial.print("Hotspot Name: ");
    Serial.println(REPEATER_SSID);

    Serial.print("Hotspot IP: ");
    Serial.println(WiFi.softAPIP());
  }

  if (!started)
  {
    Serial.println("Hotspot Failed!");
    return;
  }

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 HOTSPOT READY");
  Serial.println("==============================");

  Serial.print("Connected to Main Router: ");
  Serial.println(WiFi.SSID());

  Serial.print("Connected Devices: ");
  previousDevices = WiFi.softAPgetStationNum();
  Serial.println(previousDevices);
}

void loop()
{
  // Check main router connection
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Main Router Disconnected!");
    delay(1000);
    return;
  }

  // Read connected devices
  int devices = WiFi.softAPgetStationNum();

  // Display only when count changes
  if (devices != previousDevices)
  {
    if (devices > previousDevices)
    {
      Serial.print("Device Connected: ");
      Serial.println(devices);
    }

    if (devices < previousDevices)
    {
      Serial.print("Device Disconnected. Remaining: ");
      Serial.println(devices);
    }

    previousDevices = devices;
  }

  delay(500);
}
