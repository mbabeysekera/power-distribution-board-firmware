#include "channels.h"
#include "config.h"

static bool states[CHANNEL_COUNT];

void channelSet(uint8_t channel, bool on) {
  if (channel >= CHANNEL_COUNT) return;
  states[channel] = on;
  digitalWrite(CHANNEL_PINS[channel], on ? CHANNEL_ON_LEVEL : !CHANNEL_ON_LEVEL);
}

void channelsBegin() {
  for (uint8_t i = 0; i < CHANNEL_COUNT; i++) {
    channelSet(i, false);  // set the level before driving the pin
    pinMode(CHANNEL_PINS[i], OUTPUT);
  }
}

bool channelIsOn(uint8_t channel) {
  return channel < CHANNEL_COUNT && states[channel];
}

void channelsSetAll(bool on) {
  for (uint8_t i = 0; i < CHANNEL_COUNT; i++) channelSet(i, on);
}
