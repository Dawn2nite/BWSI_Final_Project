#ifndef ALARM_H
#define ALARM_H

#include <Arduino.h>
#include "Sensors.h"

typedef void (*AlarmNotifier)(const char* eventCode, const char* message);

class Alarm {
private:
  PIRsensor& pir;  
  TemperatureSensor& temperature;

  int ledPin;
  int buzzerPin;

  const char* eventCode;
  AlarmNotifier notifier;

  unsigned long noMotionTimeout;
  unsigned long lastBlinkTime = 0;

  bool active = false;
  bool notificationSent = false;
  bool outputState = false;

public:
  Alarm(
    PIRsensor& pirSensor,
    TemperatureSensor& temperatureSensor,
    int ledPin,
    int buzzerPin,
    const char* eventCode,
    unsigned long noMotionTimeout,
    AlarmNotifier notifier
  );

  void begin();
  void update();
  void stop();
  bool isActive() const;

private:
  void activate();
  void deactivate();
  void blinkAndBuzz();
  void notify(const char* message);
};

#endif
