#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

class Sensor {
protected:
  int pin;

public:
  Sensor(int pin);

  virtual void begin() = 0;
  virtual void update() = 0;

  virtual ~Sensor() {}
};

class PIRsensor : public Sensor {
private:
  unsigned long lowIn = 0;
  unsigned long pause = 5000;

  bool currentState = false;
  bool previousState = false;
  bool takeLowTime = false;

  unsigned long lastMotionTime = 0;

public:
  PIRsensor(int pin);

  void begin() override;
  void update() override;

  bool motionDetected() const;
  bool motionJustStarted() const;
  bool motionJustEnded() const;

  unsigned long getLastMotionTime() const;
};

class ThermistorSensor : public Sensor {
public:
  ThermistorSensor(int pin);

  void begin() override;
  void update() override;
};


#endif