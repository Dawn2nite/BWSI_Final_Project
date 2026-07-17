#include "Alarms.h"

Alarm::Alarm(
  PIRsensor& pirSensor,
  int ledPin,
  int buzzerPin,
  const char* eventCode,
  unsigned long noMotionTimeout,
  AlarmNotifier notifier
)
  : pir(pirSensor),
    ledPin(ledPin),
    buzzerPin(buzzerPin),
    eventCode(eventCode),
    notifier(notifier),
    noMotionTimeout(noMotionTimeout) {}

void Alarm::begin() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(ledPin, LOW);
  noTone(buzzerPin);
}

void Alarm::update() {
  if (pir.motionJustStarted()) {
    Serial.println("Motion detected.");
    notify("Sensor activated: motion detected near the stove.");

    if (active) {
      deactivate();
      Serial.println("Alarm stopped.");
    }
  }

  if (pir.motionJustEnded()) {
    Serial.println("Motion ended.");
  }

  if (!active && millis() - pir.getLastMotionTime() >= noMotionTimeout) {
    activate();
  }

  if (active) {
    blinkAndBuzz();
  }
}

void Alarm::activate() {
  active = true;

  Serial.println("No motion detected. Alarm activated.");

  if (!notificationSent) {
    notify("No motion detected near the stove.");
    notificationSent = true;
  }
}

void Alarm::deactivate() {
  active = false;
  notificationSent = false;
  outputState = false;

  digitalWrite(ledPin, LOW);
  noTone(buzzerPin);
}

void Alarm::blinkAndBuzz() {
  if (millis() - lastBlinkTime >= 150) {
    lastBlinkTime = millis();

    outputState = !outputState;

    digitalWrite(ledPin, outputState);

    if (outputState) {
      tone(buzzerPin, 2000);   // passive buzzer
    } else {
      noTone(buzzerPin);
    }
  }
}

void Alarm::notify(const char* message) {
  if (notifier != nullptr) {
    notifier(eventCode, message);
  }
}
