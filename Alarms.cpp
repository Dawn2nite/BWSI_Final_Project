#include "Alarms.h"

Alarm::Alarm(
  PIRsensor& pirSensor,
  TemperatureSensor& temperatureSensor,
  int ledPin,
  int buzzerPin,
  const char* eventCode,
  unsigned long noMotionTimeout,
  AlarmNotifier notifier
)
  : pir(pirSensor),
    temperature(temperatureSensor),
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
  if (!temperature.isReady() || !temperature.isStoveHot()) {
    if (active) {
      deactivate();
      Serial.println("Stove is not hot. Alarm stopped.");
    }

    notificationSent = false;
    return;
  }

  if (pir.motionJustStarted()) {
    Serial.println("Motion detected.");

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

void Alarm::stop() {
  deactivate();
}

bool Alarm::isActive() const {
  return active;
}

void Alarm::activate() {
  active = true;

  Serial.print("Activated stove unattended for ");
  Serial.print(noMotionTimeout / 1000);
  Serial.println(" seconds.");

  if (!notificationSent) {
    notify("WARNING: Stove is hot and unattended.");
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
