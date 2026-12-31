// Switched output channels. Channels are numbered from 0.
#pragma once
#include <Arduino.h>

void channelsBegin();                   // all channels off
bool channelIsOn(uint8_t channel);
void channelSet(uint8_t channel, bool on);
void channelsSetAll(bool on);
