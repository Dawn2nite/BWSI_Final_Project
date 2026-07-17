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
const int BUTTON_PIN = 4;
const int SDA_PIN = 21;
const int SCL_PIN = 22;

const float STOVE_ON_THRESHOLD_F = 100.0;
const unsigned long NO_MOTION_TIMEOUT = 20000;
const unsigned long TEMPERATURE_READ_INTERVAL = 5000;
const unsigned long BLYNK_STATUS_INTERVAL = 1000;

PIRsensor pir(PIR_PIN);
TemperatureSensor stoveTemperature(
  SDA_PIN,
  SCL_PIN,
  STOVE_ON_THRESHOLD_F,
  TEMPERATURE_READ_INTERVAL
);

bool systemArmed = true;
unsigned long lastBlynkStatusWrite = 0;

void sendBlynkNotification(const char* eventCode, const char* message);
void sendBlynkStatus();
void checkPushbutton();
void setSystemArmed(bool armed);

Alarm stoveAlarm(
  pir,
  stoveTemperature,
  LED_PIN,
  BUZZER_PIN,
  "stove_alert",
  NO_MOTION_TIMEOUT,
  sendBlynkNotification
);

void setup() {
  Serial.begin(115200);

  pir.begin();
  stoveTemperature.begin();
  stoveAlarm.begin();
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("Connecting to WiFi and Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  Serial.println("Connected.");
  Serial.println("Calibrating PIR sensors...");

  delay(10000);

  Serial.println("Sensor active.");
  Serial.println(systemArmed ? "POWER ON" : "POWER OFF");
}

void loop() {
  Blynk.run();

  checkPushbutton();
  pir.update();
  stoveTemperature.update();

  if (!systemArmed || !stoveTemperature.isReady()) {
    stoveAlarm.stop();
    pir.resetMotionTimer();
  } else {
    stoveAlarm.update();
  }

  if (stoveTemperature.hasNewReading() ||
      millis() - lastBlynkStatusWrite >= BLYNK_STATUS_INTERVAL) {
    sendBlynkStatus();
  }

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

void sendBlynkStatus() {
  lastBlynkStatusWrite = millis();

  if (!Blynk.connected()) {
    return;
  }

  Blynk.virtualWrite(V0, pir.motionDetected());

  if (stoveTemperature.isReady()) {
    Blynk.virtualWrite(V1, stoveTemperature.getObjectF());
    Blynk.virtualWrite(V5, stoveTemperature.getObjectC());
  }

  Blynk.virtualWrite(V3, systemArmed ? "ARMED" : "DISARMED");
  Blynk.virtualWrite(V4, stoveAlarm.isActive());
}

void checkPushbutton() {
  static bool lastState = HIGH;
  static unsigned long lastPressTime = 0;

  bool currentState = digitalRead(BUTTON_PIN);

  if (lastState == HIGH &&
      currentState == LOW &&
      millis() - lastPressTime >= 250) {
    lastPressTime = millis();
    setSystemArmed(!systemArmed);
  }

  lastState = currentState;
}

void setSystemArmed(bool armed) {
  if (systemArmed == armed) {
    sendBlynkStatus();
    return;
  }

  systemArmed = armed;
  stoveAlarm.stop();
  pir.resetMotionTimer();

  Serial.println();
  Serial.println(systemArmed ? "POWER ON" : "POWER OFF");

  sendBlynkStatus();
}

BLYNK_CONNECTED() {
  Serial.println("Blynk connected.");
  Blynk.virtualWrite(V2, systemArmed);
  sendBlynkStatus();
}

BLYNK_WRITE(V2) {
  setSystemArmed(param.asInt() != 0);
}
