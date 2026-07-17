#include "BlynkConfig.h"

#include <WiFi.h>

#define BLYNK_PRINT Serial
#include <BlynkSimpleEsp32.h>

#include "Sensors.h"
#include "Alarms.h"

const char* ssid = "PUT WIFI NAME";
const char* password = "PUT WIFI PASSWORD";

const int PIR_PIN = 27;
const int LED_PIN = 2;     
const int BUZZER_PIN = 26;

const unsigned long NO_MOTION_TIMEOUT = 20000;

PIRsensor pir(PIR_PIN);

void sendBlynkNotification(const char* eventCode, const char* message);

Alarm stoveAlarm(
  pir,
  LED_PIN,
  BUZZER_PIN,
  "stove_alert",
  NO_MOTION_TIMEOUT,
  sendBlynkNotification
);

void setup() {
  Serial.begin(115200);

  pir.begin();
  stoveAlarm.begin();

  Serial.println("Connecting to WiFi and Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  Serial.println("Connected.");
  Serial.println("Calibrating PIR sensors...");

  delay(10000);

  Serial.println("Sensor active.");
}

void loop() {
  Blynk.run();

  pir.update();
  stoveAlarm.update();

  delay(10);
}

void sendBlynkNotification(const char* eventCode, const char* message) {
  Serial.print("Sending Blynk event: ");
  Serial.println(eventCode);

  if (Blynk.connected()) {
    Blynk.logEvent(eventCode, message);
    Serial.println("Blynk event sent.");
  } else {
    Serial.println("Blynk is not connected. Event was not sent.");
  }
}

BLYNK_CONNECTED() {
  Serial.println("Blynk connected.");
}
