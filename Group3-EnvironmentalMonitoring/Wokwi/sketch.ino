
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include "secrets.h"

// Sensor and actuator pins
#define DHTPIN 15
#define DHTTYPE DHT22
#define MQ2_PIN 34
#define BUZZER_PIN 25
#define LED_PIN 26

// Alert thresholds
#define TEMP_THRESHOLD 35.0
#define SMOKE_THRESHOLD 2000

// AWS MQTT topic
#define AWS_IOT_PUBLISH_TOPIC "group3/environment"

DHT dht(DHTPIN, DHTTYPE);

WiFiClientSecure net;
PubSubClient client(net);

// Connect to AWS IoT Core
void connectAWS() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.println("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");

  // Configure TLS certificates
  net.setCACert(AWS_CERT_CA);
  net.setCertificate(AWS_CERT_CRT);
  net.setPrivateKey(AWS_CERT_PRIVATE);

  client.setServer(AWS_IOT_ENDPOINT, 8883);

  Serial.println("Connecting to AWS IoT");

  while (!client.connected()) {
    if (client.connect(THINGNAME)) {
      Serial.println("AWS IoT Connected!");
    } else {
      Serial.print("Connection failed: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// Publish environmental measurements
void publishMessage(float temperature,
                    float humidity,
                    int smoke,
                    bool smokeDetected,
                    bool alert) {

  StaticJsonDocument<256> doc;

  doc["deviceId"] = THINGNAME;
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  doc["smoke"] = smoke;
  doc["smokeDetected"] = smokeDetected;
  doc["alert"] = alert;

  char jsonBuffer[256];
  serializeJson(doc, jsonBuffer);

  if (client.publish(AWS_IOT_PUBLISH_TOPIC,
                     jsonBuffer)) {
    Serial.println("Message published:");
    Serial.println(jsonBuffer);
  } else {
    Serial.println("MQTT publication failed");
  }
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  connectAWS();
}

void loop() {
  if (!client.connected()) {
    connectAWS();
  }

  client.loop();

  // Read sensor measurements
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int smoke = analogRead(MQ2_PIN);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 reading failed");
    delay(2000);
    return;
  }

  // Detect dangerous conditions
  bool smokeDetected = smoke > SMOKE_THRESHOLD;

  bool alert = (temperature > TEMP_THRESHOLD)
               || smokeDetected;

  // Local alarm control
  if (alert) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000);
    Serial.println("ALERT: Dangerous conditions!");
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
    Serial.println("Normal conditions");
  }

  // Display measurements
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Smoke: ");
  Serial.println(smoke);

  // Send measurements to AWS
  publishMessage(
    temperature,
    humidity,
    smoke,
    smokeDetected,
    alert
  );

  delay(5000);
}
