#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "time.h"

// ==========================================
// 1. WIFI SETTINGS
// ==========================================
const char *ssid = "444/324_2.4G";
const char *password = "0846431777";

// ==========================================
// 2. NETPIE 2020 SETTINGS
// ==========================================
const char *mqtt_server = "broker.netpie.io";
const int mqtt_port = 1883;
const char *mqtt_client_id = "b3c4059e-e4a8-4c80-902c-1fe5f3105cd4";
const char *mqtt_username = "asffMrmjquK7ownPNnnWKYgmqerwcS7w";
const char *mqtt_password = "hwNXBcNhYXvVG3gL34WSCy7tmwsrEQx3";

// ==========================================
// 3. HARDWARE SERIAL (STM32 Connection)
// ==========================================
#define RX_PIN 16 // Connect this to STM32 TX (PA9)
#define TX_PIN 17 // Connect this to STM32 RX (PA10)

// ==========================================
// 4. TIME SETTINGS
// ==========================================
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 25200; // GMT+7
const int daylightOffset_sec = 0;

WiFiClient espClient;
PubSubClient client(espClient);

void setup()
{
    // USB Serial
    Serial.begin(115200);

    // STM32 Serial (For Sensor Data)
    // We use Serial2 so it doesn't conflict with USB
    Serial2.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);

    // Connect WiFi
    setup_wifi();

    // Setup Time
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    Serial.println("Waiting for time sync...");
    struct tm timeinfo;

    while (!getLocalTime(&timeinfo))
    {
        Serial.print(".");
        delay(100);
    }
    Serial.println("\nTime synchronized!");

    // Connect MQTT
    client.setServer(mqtt_server, mqtt_port);
}

void loop()
{
    if (!client.connected())
    {
        reconnect();
    }
    client.loop();

    // ==================================================
    // READ DATA FROM STM32
    // ==================================================
    if (Serial2.available())
    {
        // Read the line sent by STM32 (e.g., {"ldr":2000,"led":1})
        String stm32Message = Serial2.readStringUntil('\n');
        stm32Message.trim(); // Remove extra spaces

        if (stm32Message.length() > 0)
        {
            Serial.print("Received from STM32: ");
            Serial.println(stm32Message);

            // Parse the raw JSON from STM32
            StaticJsonDocument<200> docIn;
            DeserializationError error = deserializeJson(docIn, stm32Message);

            if (!error)
            {
                int ledState = docIn["led"];
                int ldrVal = docIn["ldr"];
                int micVal = docIn["mic"]; 
                const char *sysMode = docIn["mode"];

                // Get Current Date & Time
                struct tm timeinfo;
                getLocalTime(&timeinfo);
                char timeStr[20];
                char dateStr[20];
                strftime(timeStr, 20, "%H:%M:%S", &timeinfo);
                strftime(dateStr, 20, "%Y-%m-%d", &timeinfo);

                // Create FINAL JSON
                StaticJsonDocument<400> docOut;
                docOut["data"]["ledStatus"] = ledState;
                docOut["data"]["ldrValue"] = ldrVal;
                docOut["data"]["micValue"] = micVal;
                docOut["data"]["mode"] = sysMode;
                docOut["data"]["date"] = dateStr;
                docOut["data"]["time"] = timeStr;

                // Pack & Publish
                String outputJSON;
                serializeJson(docOut, outputJSON);

                // Show real-time
                client.publish("@shadow/data/update", outputJSON.c_str());

                Serial.print("Sent to NETPIE: ");
                Serial.println(outputJSON);
            }
            else
            {
                Serial.print("JSON Error. Raw data was: ");
                Serial.println(stm32Message);
            }
        }
    }
}

// --- Helper Functions ---
void setup_wifi()
{
    delay(10);
    Serial.println();
    Serial.print("Connecting to ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");
}

void reconnect()
{
    while (!client.connected())
    {
        Serial.print("Attempting MQTT connection...");
        if (client.connect(mqtt_client_id, mqtt_username, mqtt_password))
        {
            Serial.println("connected");
        }
        else
        {
            Serial.print("failed, rc=");
            Serial.print(client.state());
            Serial.println(" try again in 5 seconds");
            delay(5000);
        }
    }
}