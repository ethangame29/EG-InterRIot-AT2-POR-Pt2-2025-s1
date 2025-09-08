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

#define TRIG 2
#define ECHO 15

float measureDistance() {
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  float time = pulseIn(ECHO, HIGH);
  float distance = (time*0.0343)/2;
  return distance;
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_BLUE_WIFI, OUTPUT);
  pinMode(LED_GREEN_MQTT, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  bool wifiConnected = connectWIFI();
  if(wifiConnected) {
    digitalWrite(LED_BLUE_WIFI, HIGH);
    bool mqttConnected = connectMQTT();
    if(mqttConnected) {
      digitalWrite(LED_GREEN_MQTT, HIGH);
    } else {
      sleep(10);
    }
  } else {
    sleep(10);
  }
  mqtt.publish(IO_FEED, "ESP32 Device has Connected");

  mqtt.publish(IO_FEED, String(measureDistance()).c_str());

  delay(5000);
  sleep(10);
}

void loop() {
  
}

bool connectWIFI() {
  int trys = 0;

  Serial.print("Connecting to WiFi\n");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED && trys <= 5){
    Serial.print(".");
    delay(1000);
    trys++;
    if (trys >= 10) {
      Serial.print("\n");
      trys = 0;
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nConnected to WiFi Network: " + WiFi.SSID());
    return true;
  } else {
    Serial.print("\nFailed to Connect to WiFi Network, Code: ");
    Serial.print(WiFi.status());
    return false;
  }
}

bool connectMQTT() {
  int trys = 0;
  int8_t mqttConnectionResult;

  Serial.println("\nConnecting to MQTT");

  while ((mqttConnectionResult = mqtt.connect()) != 0 && trys <= 5) {
    Serial.print(".");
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

  if (mqttConnectionResult == 0) {
    Serial.print("\nConnected to MQTT Server");
    return true;
  } else {
    Serial.print("\nFailed to Connect to MQTT Server, Code: ");
    Serial.print(mqttConnectionResult);
    return false;
  }
}

void sleep(int seconds) {
  esp_sleep_enable_timer_wakeup(seconds * 1000000);
  Serial.print("\nEntering Sleep.");
  esp_deep_sleep_start();
}