#include "Sensors.h"

PIRsensor PIR(22);
ThermistorSensor Thermistor(A0);


void setup(){
  Serial.begin(9600);
  PIR.begin();
  Thermistor.begin();
}

void loop(){
  PIR.detect();

}