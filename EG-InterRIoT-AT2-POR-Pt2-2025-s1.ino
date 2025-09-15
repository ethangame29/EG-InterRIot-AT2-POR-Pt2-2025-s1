/**
 * Assessment Title: Portfolio Part 2
 * Cluster:          Intermediate RIoT 
 * Qualification:    ICT50220 Diploma of Information Technology (Advanced Programming)
 * Name:             Ethan Game
 * Student ID:       20122739
 * Year/Semester:    2025/S2
 *
 * This Portfolio covers connecting to WiFi and utilizing power effiecency.
 * 
 *
 *
 * Components & Identifiers:
 * ESP32
 * Red LED
 * Blue LED
 * Green LED
 * Ultrasonic sensor
 *
 */

#include <WiFi.h>
#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>

#include <secrets.h>

#define LED_RED 13
#define LED_BLUE 12
#define LED_GREEN 33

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

void flashlight(int led, int flashAmount) {
  int loops = 0;
  while (loops < flashAmount) {
    digitalWrite(led, HIGH);
    delay(200);
    digitalWrite(led, LOW);
    delay(200);
    loops++;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_RED, OUTPUT);
  digitalWrite(LED_RED, HIGH);

  pinMode(LED_BLUE, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  bool wifiConnected = connectWIFI();
  if(wifiConnected) {
    digitalWrite(LED_RED, LOW);
    flashlight(LED_GREEN, 2);

    delay(1000);

    bool mqttConnected = connectMQTT();
    if(mqttConnected) {
      flashlight(LED_GREEN, 3);
    } else {
      sleep(1800);
    }

  } else {
    sleep(1800);
  }

  mqtt.publish(IO_FEED, "ESP32 Device has Connected");

  mqtt.publish(IO_FEED, String(measureDistance()).c_str());
  flashlight(LED_BLUE, 1);

  delay(5000);
  sleep(1800);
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
    delay(10000);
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
    delay(10000);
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
