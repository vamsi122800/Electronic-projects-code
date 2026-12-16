#include "RMaker.h"
#include "WiFi.h"
#include "WiFiProv.h"
#include "AppInsights.h"

static int ultrasonic_trig = 5;
static int ultrasonic_echo = 18;

static int pump_relay = 19;

const float TANK_HEIGHT_CM = 40.0;
const float PUMP_ON_LEVEL = 20.0;
const float PUMP_OFF_LEVEL = 90.0;

#define RELAY_ON  LOW
#define RELAY_OFF HIGH

const char *service_name = "WaterTank_01";
const char *pop = "abcd1234";

static Switch *pump_switch = NULL; // these are devices
static Switch *auto_switch = NULL;

bool pump_state = false;
bool auto_mode = true;

float water_distance = 0;
float water_level_percent = 0;

void sysProvEvent(arduino_event_t *sys_event)
{
    switch (sys_event->event_id)
    {
        case ARDUINO_EVENT_PROV_START:
            #if CONFIG_IDF_TARGET_ESP32S2
                        Serial.printf("\nProvisioning Started with name \"%s\" and PoP \"%s\" on SoftAP\n", service_name, pop);
                        printQR(service_name, pop, "softap");
            #else
                        Serial.printf( "\nProvisioning Started with name \"%s\" and PoP \"%s\" on BLE\n",service_name,pop);
                        printQR(service_name, pop, "ble");
            #endif
                        break;

        case ARDUINO_EVENT_PROV_INIT: wifi_prov_mgr_disable_auto_stop(10000);
            break;

        case ARDUINO_EVENT_PROV_CRED_SUCCESS: wifi_prov_mgr_stop_provisioning();
            break;
        default:
            break;
    }
}

void setPump(bool state)
{
    pump_state = state;

    digitalWrite(pump_relay,state ? RELAY_ON : RELAY_OFF);
    Serial.print("Pump: ");
    if (state)
        Serial.println("ON");
    else
        Serial.println("OFF");

    if (pump_switch != NULL)
    {
        pump_switch->updateAndReportParam( ESP_RMAKER_DEF_POWER_NAME, state);
    }
}

float readDistance()
{
    digitalWrite(ultrasonic_trig, LOW);
    delayMicroseconds(2);
    digitalWrite(ultrasonic_trig,HIGH);
    delayMicroseconds(10);
    digitalWrite(ultrasonic_trig,LOW);

    long duration = pulseIn(ultrasonic_echo,HIGH,30000);
    if (duration == 0)
    {
        return -1;
    }
    float distance =duration * 0.0343 / 2.0;
    return distance;
}

float calculateWaterLevel(float distance)
{
    if (distance < 0)
    {
        return -1;
    }
    if (distance > TANK_HEIGHT_CM)
    {
        distance = TANK_HEIGHT_CM;
    }
    float level = ((TANK_HEIGHT_CM - distance) / TANK_HEIGHT_CM) * 100.0;
    if (level < 0)
        level = 0;
    if (level > 100)
        level = 100;
    return level;
}

void write_callback(Device *device,Param *param,const param_val_t val,void *priv_data,write_ctx_t *ctx)
{
    const char *device_name =device->getDeviceName();
    const char *param_name = param->getParamName();
    if (strcmp(param_name, "Power") == 0)
    {
        bool state = val.val.b;
        if ( strcmp(device_name,"Water Pump") == 0)
        {
            Serial.print("RainMaker Pump command: ");
            Serial.println(state ? "ON" : "OFF");
            if (!auto_mode)
            {
                setPump(state);
            }
            else
            {
                Serial.println("Auto Mode is ON - manual command ignored.");
            }
        }
        else if (strcmp(device_name,"Auto Mode") == 0)
        {
            auto_mode = state;
            Serial.print("Auto Mode: ");
            Serial.println(auto_mode ? "ON" : "OFF");
            if (auto_mode &&water_level_percent >= 0)
            {
                if (water_level_percent <=PUMP_ON_LEVEL)
                {
                    setPump(true);
                }
                else if (water_level_percent >=PUMP_OFF_LEVEL)
                {
                    setPump(false);
                }
            }
        }
        param->updateAndReport(val);
    }
}

void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println();
    Serial.println("==============================");
    Serial.println("ESP RainMaker");
    Serial.println("SMART WATER TANK");
    Serial.println("==============================");
    pinMode(ultrasonic_trig,OUTPUT);
    pinMode(ultrasonic_echo,INPUT);
    pinMode(pump_relay,OUTPUT);
    digitalWrite(pump_relay,RELAY_OFF);
    Node my_node;
    my_node = RMaker.initNode("Smart Water Tank");
    pump_switch = new Switch("Water Pump",NULL);
    auto_switch = new Switch("Auto Mode",NULL);
    if (!pump_switch ||!auto_switch)
    {
        Serial.println("ERROR: Failed to create RainMaker devices!");
        return;
    }
    pump_switch->addCb(write_callback);
    auto_switch->addCb(write_callback);
    my_node.addDevice(*pump_switch);
    my_node.addDevice(*auto_switch);
    Param water_level_param("Water Level",NULL,value(0.0f),PROP_FLAG_READ |PROP_FLAG_TIME_SERIES);
    water_level_param.addUIType(ESP_RMAKER_UI_TEXT);
    pump_switch->addParam(water_level_param);
    RMaker.enableOTA(OTA_USING_TOPICS);
    RMaker.enableTZService();
    RMaker.enableSchedule();
    RMaker.enableScenes();
    initAppInsights();
    RMaker.enableSystemService(SYSTEM_SERV_FLAGS_ALL,2,2,2);
    RMaker.setTimeZone("Asia/Kolkata");
    RMaker.start();
    WiFi.onEvent(sysProvEvent);
    #if CONFIG_IDF_TARGET_ESP32S2
        WiFiProv.beginProvision(WIFI_PROV_SCHEME_SOFTAP,WIFI_PROV_SCHEME_HANDLER_NONE,WIFI_PROV_SECURITY_1,pop,service_name);
    #else
        WiFiProv.beginProvision(WIFI_PROV_SCHEME_BLE,WIFI_PROV_SCHEME_HANDLER_FREE_BTDM,WIFI_PROV_SECURITY_1,pop,service_name);
    #endif
        Serial.println("RainMaker started.");
}

void loop()
{
    static unsigned long lastReading = 0;
    if (millis() - lastReading >= 500)
    {
        lastReading = millis();
        water_distance =readDistance();
        water_level_percent =calculateWaterLevel(water_distance);
        Serial.print("Distance: ");
        if (water_distance >= 0)
        {
            Serial.print(water_distance);
            Serial.print(" cm");
        }
        else
        {
            Serial.print("ERROR");
        }
        Serial.print(" | Water Level: ");
        if (water_level_percent >= 0)
        {
            Serial.print(water_level_percent);
            Serial.println(" %");
        }
        else
        {
            Serial.println("ERROR");
        }
        if (water_level_percent >= 0 && pump_switch != NULL)
        {
            pump_switch->updateAndReportParam("Water Level",water_level_percent);
        }
        if (auto_mode && water_level_percent >= 0 )
        {
            if ( water_level_percent <= PUMP_ON_LEVEL)
            {
                if (!pump_state)
                {
                    Serial.println("AUTO: Water LOW -> Pump ON");
                    setPump(true);
                }
            }
            else if (water_level_percent >=PUMP_OFF_LEVEL)
            {
                if (pump_state)
                {
                    Serial.println("AUTO: Water HIGH -> Pump OFF");
                    setPump(false);
                }
            }
        }
    }
    delay(10);
}