#include "Sensors.h"

Sensor::Sensor(int pin) {
  this->pin = pin;
}

// --------------------
// PIR SENSOR
// --------------------

PIRsensor::PIRsensor(int pin) : Sensor(pin) {}

void PIRsensor::begin() {
  pinMode(pin, INPUT_PULLDOWN);
  lastMotionTime = millis();
}

void PIRsensor::update() {
  previousState = currentState;

  bool rawState = digitalRead(pin) == HIGH;

  if (rawState) {
    currentState = true;
    lastMotionTime = millis();
    takeLowTime = true;
  } 
  else {
    if (takeLowTime) {
      lowIn = millis();
      takeLowTime = false;
    }

    if (currentState && millis() - lowIn > pause) {
      currentState = false;
    }
  }
}

bool PIRsensor::motionDetected() const {
  return currentState;
}

bool PIRsensor::motionJustStarted() const {
  return currentState && !previousState;
}

bool PIRsensor::motionJustEnded() const {
  return !currentState && previousState;
}

unsigned long PIRsensor::getLastMotionTime() const {
  return lastMotionTime;
}

// --------------------
// THERMISTOR SENSOR
// --------------------

ThermistorSensor::ThermistorSensor(int pin) : Sensor(pin) {}

void ThermistorSensor::begin() {
  pinMode(pin, INPUT);
}

void ThermistorSensor::update() {
  // Add thermistor reading logic later
}
