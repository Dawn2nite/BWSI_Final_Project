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

void PIRsensor::resetMotionTimer() {
  lastMotionTime = millis();
}

// --------------------
// TEMPERATURE SENSOR
// --------------------

TemperatureSensor::TemperatureSensor(
  int sdaPin,
  int sclPin,
  float stoveOnThresholdF,
  unsigned long readInterval
)
  : Sensor(sdaPin),
    sclPin(sclPin),
    stoveOnThresholdF(stoveOnThresholdF),
    readInterval(readInterval) {}

void TemperatureSensor::begin() {
  Wire.begin(pin, sclPin);
  ready = mlx.begin();

  if (ready) {
    lastReadTime = millis() - readInterval;
    Serial.println("Temperature sensor ready.");
  } else {
    Serial.println("Temperature sensor not detected.");
  }
}

void TemperatureSensor::update() {
  newReading = false;

  if (!ready || millis() - lastReadTime < readInterval) {
    return;
  }

  lastReadTime = millis();

  ambientC = mlx.readAmbientTempC();
  ambientF = mlx.readAmbientTempF();
  objectC = mlx.readObjectTempC();
  objectF = mlx.readObjectTempF();

  stoveHot = objectF >= stoveOnThresholdF;
  newReading = true;

  Serial.println("____________________________________");

  Serial.print("Ambient: ");
  Serial.print(ambientC, 2);
  Serial.print(" C | ");
  Serial.print(ambientF, 2);
  Serial.println(" F");

  Serial.print("Stove: ");
  Serial.print(objectC, 2);
  Serial.print(" C | ");
  Serial.print(objectF, 2);
  Serial.println(" F");
}

bool TemperatureSensor::isReady() const {
  return ready;
}

bool TemperatureSensor::isStoveHot() const {
  return stoveHot;
}

bool TemperatureSensor::hasNewReading() const {
  return newReading;
}

float TemperatureSensor::getAmbientC() const {
  return ambientC;
}

float TemperatureSensor::getAmbientF() const {
  return ambientF;
}

float TemperatureSensor::getObjectC() const {
  return objectC;
}

float TemperatureSensor::getObjectF() const {
  return objectF;
}
