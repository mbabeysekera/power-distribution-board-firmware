#include "encoder.h"
#include <util/atomic.h>
#include "config.h"

// This encoder has 2 signal transitions per click and rests with CLK == DT
// (both LOW or both HIGH).
static volatile int8_t steps = 0;
static volatile uint8_t lastState = 0;
static volatile int8_t transitions = 0;

static uint8_t readState() {
  return (digitalRead(PIN_ENC_CLK) << 1) | digitalRead(PIN_ENC_DT);
}

static void onEncoderChange() {
  // Indexed by (previous state << 2 | new state). Bounce cancels itself out.
  static const int8_t TABLE[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  const uint8_t state = readState();
  transitions += TABLE[(lastState << 2) | state];
  lastState = state;

  if (state == 0b00 || state == 0b11) {  // at a click position
    if (transitions >= 2) steps++;
    else if (transitions <= -2) steps--;
    transitions = 0;
  }
}

void encoderBegin() {
  pinMode(PIN_ENC_CLK, INPUT_PULLUP);
  pinMode(PIN_ENC_DT, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);
  lastState = readState();
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_CLK), onEncoderChange, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_DT), onEncoderChange, CHANGE);
}

int8_t encoderReadSteps() {
  int8_t result;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    result = steps;
    steps = 0;
  }
  return result;
}

bool encoderWasPressed() {
  constexpr unsigned long DEBOUNCE_MS = 30;
  static bool stable = HIGH;
  static bool lastRaw = HIGH;
  static unsigned long changedAt = 0;

  const bool raw = digitalRead(PIN_ENC_SW);
  if (raw != lastRaw) {
    lastRaw = raw;
    changedAt = millis();
  }
  if (raw != stable && millis() - changedAt >= DEBOUNCE_MS) {
    stable = raw;
    return stable == LOW;
  }
  return false;
}
