// ACS712 DC current measurement.
#pragma once
#include <Arduino.h>

void currentSensorBegin();   // sets the ADC reference
void currentSensorUpdate();  // takes one sample: call on every loop()
float currentSensorAmps();   // latest averaged reading
