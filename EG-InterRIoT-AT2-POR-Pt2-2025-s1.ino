/**
 * Assessment Title: Portfolio Part 2
 * Cluster:          Intermediate RIoT 
 * Qualification:    ICT50220 Diploma of Information Technology (Advanced Programming)
 * Name:             Ethan Game
 * Student ID:       20122739
 * Year/Semester:    2025/S1
 *
 * This Portfolio covers connecting to WiFi and utilizing power effiecency.
 * 
 *
 *
 * Components & Identifiers:
 * 
 *
 */

#include <WiFi.h>
#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>

#include <secrets.h>

#define LED_BLUE_WIFI 12
#define LED_GREEN_MQTT 33

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, IO_SERVER, IO_SERVERPORT, IO_USERNAME, IO_KEY);

void setup() {
  Serial.begin(115200);
  pinMode(LED_BLUE_WIFI, OUTPUT);
  pinMode(LED_GREEN_MQTT, OUTPUT);
  bool wifiConnected = connectWIFI();
  if(wifiConnected) {
    digitalWrite(LED_BLUE_WIFI, HIGH);
    bool mqttConnected = connectMQTT();
    if(mqttConnected) {
      digitalWrite(LED_GREEN_MQTT, HIGH);
    }
  }
}

void loop() {
  
}

bool connectWIFI() {
  int trys = 0;

  Serial.print("Connecting to WiFi\n");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(1000);
    trys++;
    if (trys >= 10) {
      Serial.print("\n");
      trys = 0;
    }
  }
  Serial.print("\nConnected to WiFi Network: " + WiFi.SSID());
  
  return true;
}

bool connectMQTT() {
  int trys = 0;
  int8_t mqttConnectionResult;

  Serial.println("\nConnecting to MQTT");

  while ((mqttConnectionResult = mqtt.connect()) != 0) {
    Serial.print(".");
    Serial.print(mqtt.connect());
    delay(1000);
    trys++;
    if (trys >= 10) {
      Serial.print("\n");
      trys = 0;
    }
    if (mqttConnectionResult != 0) {
      mqtt.disconnect();
    }
  }
  Serial.print("\nConnected to MQTT Server");

  return true;
}