// Power distribution board: shows the DC current draw and switches the output
// channels from a rotary encoder menu on a 16x2 I2C LCD.
//
// Library: "LiquidCrystal I2C" by Frank de Brabander.
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

#include "channels.h"
#include "config.h"
#include "current_sensor.h"
#include "encoder.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

// Menu entries: one per channel, followed by these.
constexpr uint8_t ITEM_ALL_ON = CHANNEL_COUNT;
constexpr uint8_t ITEM_ALL_OFF = CHANNEL_COUNT + 1;
constexpr uint8_t ITEM_BACK = CHANNEL_COUNT + 2;
constexpr uint8_t ITEM_COUNT = CHANNEL_COUNT + 3;

static bool inMenu = false;
static uint8_t selected = 0;
static unsigned long lastInput = 0;

// Writes a full 16-character row, only when its text changed (avoids flicker).
static void showLine(uint8_t row, const char *text) {
  static char shown[2][17];
  char padded[17];
  snprintf(padded, sizeof(padded), "%-16s", text);
  if (strcmp(padded, shown[row]) == 0) return;
  strcpy(shown[row], padded);
  lcd.setCursor(0, row);
  lcd.print(padded);
  Serial.print(row);
  Serial.print('|');
  Serial.print(padded);
  Serial.println('|');
}

static void render() {
  char line[17];
  char value[8];

  dtostrf(currentSensorAmps(), 4, 2, value);
  snprintf(line, sizeof(line), "Current:%7sA", value);
  showLine(0, line);

  if (!inMenu) {
    // Channel numbers that are on, "-" for those that are off.
    uint8_t n = snprintf(line, sizeof(line), "ON:");
    for (uint8_t i = 0; i < CHANNEL_COUNT && n < sizeof(line) - 3; i++) {
      line[n++] = ' ';
      line[n++] = ' ';
      line[n++] = channelIsOn(i) ? '1' + i : '-';
    }
    line[n] = '\0';
  } else if (selected < CHANNEL_COUNT) {
    snprintf(line, sizeof(line), ">Channel %u   %3s", selected + 1,
             channelIsOn(selected) ? "ON" : "OFF");
  } else if (selected == ITEM_ALL_ON) {
    snprintf(line, sizeof(line), ">All ON");
  } else if (selected == ITEM_ALL_OFF) {
    snprintf(line, sizeof(line), ">All OFF");
  } else {
    snprintf(line, sizeof(line), ">Back");
  }
  showLine(1, line);
}

static void activateSelected() {
  if (selected < CHANNEL_COUNT) {
    channelSet(selected, !channelIsOn(selected));
  } else if (selected == ITEM_ALL_ON) {
    channelsSetAll(true);
  } else if (selected == ITEM_ALL_OFF) {
    channelsSetAll(false);
  } else {
    inMenu = false;
  }
}

static void handleInput() {
  const int8_t steps = encoderReadSteps();
  const bool pressed = encoderWasPressed();

  if (steps != 0 || pressed) {
    lastInput = millis();
    if (!inMenu) {
      // The first turn or press only opens the menu.
      inMenu = true;
      selected = 0;
    } else {
      const int16_t next = (selected + steps) % ITEM_COUNT;
      selected = next < 0 ? next + ITEM_COUNT : next;
      if (pressed) activateSelected();
    }
  } else if (inMenu && millis() - lastInput >= MENU_TIMEOUT_MS) {
    inMenu = false;
  }
}

void setup() {
  channelsBegin();  // first, so every output is off as early as possible
  Serial.begin(115200);

  lcd.begin();
  lcd.backlight();
  showLine(0, "Power Board");
  showLine(1, "Starting...");

  currentSensorBegin();
  encoderBegin();
}

void loop() {
  currentSensorUpdate();
  handleInput();
  render();
}
