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

#include <secrets.h>


void setup() {
  Serial.begin(115200);
  connectWIFI();
}

void loop() {
  
}

void connectWIFI() {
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
}