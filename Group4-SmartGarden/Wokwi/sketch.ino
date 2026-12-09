
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

#define SOIL_PIN 34
#define VALVE_PIN 23

#define AWS_IOT_PUBLISH_TOPIC "group4/garden/data"
#define AWS_IOT_SUBSCRIBE_TOPIC "group4/garden/command"

WiFiClientSecure net;
PubSubClient client(net);

int moisture = 0;
bool valveOpen = false;

unsigned long lastPublish = 0;

// Receive watering commands from AWS
void messageHandler(char* topic, byte* payload,
                    unsigned int length) {

  JsonDocument doc;

  DeserializationError error =
      deserializeJson(doc, payload, length);

  if (error) {
    Serial.println("Invalid JSON command");
    return;
  }

  const char* command = doc["valve"];

  if (command == nullptr) return;

  if (strcmp(command, "open") == 0) {
    valveOpen = true;
    digitalWrite(VALVE_PIN, HIGH);

    Serial.println("AWS Command: OPEN");
    Serial.println("Watering started");

  } else if (strcmp(command, "close") == 0) {
    valveOpen = false;
    digitalWrite(VALVE_PIN, LOW);

    Serial.println("AWS Command: CLOSE");
    Serial.println("Watering stopped");
  }
}

// Connect to AWS IoT Core
void connectAWS() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");

  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);

  client.setServer(AWS_IOT_ENDPOINT, 8883);
  client.setCallback(messageHandler);

  Serial.print("Connecting to AWS IoT");

  while (!client.connect(THINGNAME)) {
    Serial.print(".");
    delay(1000);
  }

  client.subscribe(AWS_IOT_SUBSCRIBE_TOPIC);

  Serial.println("\nAWS IoT Connected!");
  Serial.println("Subscribed to valve commands");
}

// Send soil moisture and actual valve status
void publishMessage() {

  int rawValue = analogRead(SOIL_PIN);

  moisture = map(rawValue, 0, 4095, 0, 100);
  moisture = constrain(moisture, 0, 100);

  JsonDocument doc;

  doc["deviceId"] = THINGNAME;
  doc["soilMoisture"] = moisture;
  doc["valve"] = valveOpen ? "open" : "close";
  doc["valveStatus"] = valveOpen ? 1 : 0;

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);

  bool sent = client.publish(
      AWS_IOT_PUBLISH_TOPIC, jsonBuffer);

  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  Serial.print("Valve: ");
  Serial.println(valveOpen ? "OPEN" : "CLOSED");

  Serial.println(sent ? "Data sent to AWS:"
                      : "Publish failed:");
  Serial.println(jsonBuffer);
  Serial.println("-------------------");
}

void setup() {

  Serial.begin(115200);

  pinMode(VALVE_PIN, OUTPUT);
  digitalWrite(VALVE_PIN, LOW);

  Serial.println("SMART GARDEN SYSTEM");

  connectAWS();
}

void loop() {

  if (!client.connected()) {
    connectAWS();
  }

  client.loop();

  if (millis() - lastPublish >= 5000) {
    lastPublish = millis();
    publishMessage();
  }
}
