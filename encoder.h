// Rotary encoder with push button.
#pragma once
#include <Arduino.h>

void encoderBegin();
int8_t encoderReadSteps();   // clicks since the last call, positive = clockwise
bool encoderWasPressed();    // true once per debounced button press
