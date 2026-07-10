#include <arduino.h>
#ifndef SENSORS_H
#define SENSORS_H


class sensor{
  protected:
    int pin;
  public:
    sensor(int pin);

    virtual void begin() = 0;
    virtual void detect() = 0;
  
};

class PIRsensor : public sensor {
  private:
    int calibrationTime = 30;        
    //the time when the sensor outputs a low impulse
    long unsigned int lowIn;         
    //the amount of milliseconds the sensor has to be low 
    //before we assume all motion has stopped
    long unsigned int pause = 5000;  

    bool lockLow = true;
    bool takeLowTime;  

  //the digital pin connected to the PIR sensor's output
  public:
    PIRsensor(int pin);
    void begin() override;
    void detect() override;
};

class ThermistorSensor : public sensor {
  public:
    ThermistorSensor(int pin);
    void begin() override;
    void detect() override;


};

#endif