#include "BlynkConfig.h"

#include <WiFi.h>
#include "Sensors.h"
#include "Alarms.h"

const char* ssid = "HuNet STARLINK";
const char* password = "quietflamingo162";

const int PIR_PIN = 27;
const int LED_PIN = 2;     
const int BUZZER_PIN = 26;

const unsigned long NO_MOTION_TIMEOUT = 20000;

PIRsensor pir(PIR_PIN);

Alarm stoveAlarm(
  pir,
  LED_PIN,
  BUZZER_PIN,
  "stove_alert",
  NO_MOTION_TIMEOUT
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
