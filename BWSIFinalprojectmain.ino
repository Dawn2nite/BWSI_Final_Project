#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Kitchen Safety Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const int PIR_PIN = 15;
const int LED_PIN = 2;
const int BUZZER_PIN = 33;

const unsigned long calibrationTime = 10000;
const unsigned long motionEndDelay = 5000;
const unsigned long noMotionTimeout = 20000;

unsigned long lowIn = 0;
unsigned long lastMotionTime = 0;
unsigned long lastBlinkTime = 0;

bool lockLow = true;
bool takeLowTime = false;
bool alarmActive = false;
bool outputState = false;
bool notificationSent = false;

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Connecting to WiFi and Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  Serial.println("WiFi Connected!");
  Serial.println("Blynk Connected!");

  Serial.print("Calibrating sensor");

  for (int i = 0; i < calibrationTime / 1000; i++) {
    Serial.print(".");
    delay(1000);
  }

  Serial.println(" Done");
  Serial.println("Sensor Active");

  lastMotionTime = millis();
}

void loop() {

  Blynk.run();

  if (digitalRead(PIR_PIN) == HIGH) {

    lastMotionTime = millis();

    if (alarmActive) {

      alarmActive = false;
      notificationSent = false;

      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);

      Serial.println("Motion detected. Alarm stopped.");
    }

    if (lockLow) {

      lockLow = false;

      Serial.println("------------------------");
      Serial.print("Motion detected at ");
      Serial.print(millis() / 1000.0);
      Serial.println(" sec");
    }

    takeLowTime = true;
  }

  else {

    if (takeLowTime) {

      lowIn = millis();
      takeLowTime = false;
    }

    if (!lockLow && (millis() - lowIn > motionEndDelay)) {

      lockLow = true;

      Serial.print("Motion ended at ");
      Serial.print((millis() - motionEndDelay) / 1000.0);
      Serial.println(" sec");
    }
  }

  if (!alarmActive &&
      (millis() - lastMotionTime >= noMotionTimeout)) {

    alarmActive = true;

    Serial.println("No motion detected for 20 seconds! Alarm activated.");

    if (!notificationSent) {

      Blynk.logEvent(
        "stove_alert",
        "No motion detected for 20 seconds."
      );

      notificationSent = true;
    }
  }

  if (alarmActive) {

    if (millis() - lastBlinkTime >= 150) {

      lastBlinkTime = millis();

      outputState = !outputState;

      digitalWrite(LED_PIN, outputState);
      digitalWrite(BUZZER_PIN, outputState);
    }
  }

  delay(10);
}
