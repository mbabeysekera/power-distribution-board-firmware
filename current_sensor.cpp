#include "current_sensor.h"
#include "config.h"

static constexpr unsigned long AVERAGE_MS = 1000;
static constexpr float AMPS_PER_COUNT = ADC_REF_VOLTS / 1024.0f / SENSOR_VOLTS_PER_AMP;
// The sensor outputs half its supply voltage at zero current.
static constexpr float ZERO_COUNTS = 512.0f;

static float amps = 0.0f;
static uint32_t sum = 0;
static uint32_t samples = 0;
static unsigned long windowStart = 0;

void currentSensorBegin() {
  // AREF is driven externally. This must run before the first analogRead(),
  // otherwise the internal reference gets shorted to the AREF pin.
  analogReference(EXTERNAL);
  windowStart = millis();
}

void currentSensorUpdate() {
  sum += analogRead(PIN_CURRENT);
  samples++;
  if (millis() - windowStart < AVERAGE_MS) return;

  const float average = static_cast<float>(sum) / samples;
  // Magnitude only, so the sensor's wiring direction does not matter.
  amps = fabs(average - ZERO_COUNTS) * AMPS_PER_COUNT;
  if (amps < CURRENT_DEADBAND_AMPS) amps = 0.0f;

  sum = 0;
  samples = 0;
  windowStart = millis();
}

float currentSensorAmps() {
  return amps;
}
