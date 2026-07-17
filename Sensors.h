#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MLX90614.h>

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
  void resetMotionTimer();
};

class TemperatureSensor : public Sensor {
private:
  int sclPin;
  float stoveOnThresholdF;
  unsigned long readInterval;
  unsigned long lastReadTime = 0;

  Adafruit_MLX90614 mlx;

  float ambientC = 0.0;
  float ambientF = 0.0;
  float objectC = 0.0;
  float objectF = 0.0;

  bool ready = false;
  bool stoveHot = false;
  bool newReading = false;

public:
  TemperatureSensor(
    int sdaPin,
    int sclPin,
    float stoveOnThresholdF,
    unsigned long readInterval
  );

  void begin() override;
  void update() override;

  bool isReady() const;
  bool isStoveHot() const;
  bool hasNewReading() const;

  float getAmbientC() const;
  float getAmbientF() const;
  float getObjectC() const;
  float getObjectF() const;
};


#endif
