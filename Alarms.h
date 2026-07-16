#ifndef ALARM_H
#define ALARM_H

#include "BlynkConfig.h"
#include <Arduino.h>
#include "Sensors.h"

class Alarm {
private:
  PIRsensor& pir;  

  int ledPin;
  int buzzerPin;

  const char* eventCode;

  unsigned long noMotionTimeout;
  unsigned long lastBlinkTime = 0;

  bool active = false;
  bool notificationSent = false;
  bool outputState = false;

public:
  Alarm(
    PIRsensor& pirSensor,
    int ledPin,
    int buzzerPin,
    const char* eventCode,
    unsigned long noMotionTimeout
  );

  void begin();
  void update();

private:
  void activate();
  void deactivate();
  void blinkAndBuzz();
};

#endif
