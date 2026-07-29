/**
 * display.cpp - 1.3" OLED IIC (SH1106), 128x64
 * SH1106 ma jiny memory layout nez SSD1306 - SSD1306 knihovna zpusobuje posun a snow.
 */

#include "display.h"
#include "menu.h"
#include "rhythm.h"
#include <Adafruit_SH110X.h>
#include <Adafruit_GFX.h>

// SH1106G pro 1.3" IIC; preclk/postclk 100kHz pro stabilitu
static Adafruit_SH1106G display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1, 100000, 100000);
static uint32_t s_lastRefreshMs;
static uint32_t s_regenDoneTime;  // 0 = nic, else millis() kdy byl Regen
static bool s_displayOk = false;
#define DISPLAY_REFRESH_MS  150
#define REGEN_SHOW_MS       2000  // jak dlouho zobrazit "Regen!"

void display_init(void) {
  s_displayOk = false;
  Wire.begin();
  delay(150);
  Wire.setClock(100000);
  if (display.begin(0x3C, true)) s_displayOk = true;
  if (!s_displayOk && display.begin(0x3D, true)) s_displayOk = true;
  if (!s_displayOk) return;
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.display();
  delay(200);
  s_lastRefreshMs = 0;
  s_regenDoneTime = 0;
}

void display_regen_done(void) {
  s_regenDoneTime = millis();
}

void display_update(const SeqParams* params) {
  if (!params || !s_displayOk) return;
  uint32_t now = millis();
  display.clearDisplay();

  uint8_t patternLen = rhythm_pattern_len();
  uint8_t currentStep = rhythm_current_step();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(params->bpm);
  display.print(" BPM");
  display.setCursor(50, 0);
  display.print("Ch");
  display.print(params->midiCh + 1);
  display.setCursor(68, 0);
  display.print(params->running ? "RUN" : "STP");
  display.print(" ");
  bool regenJustDone = (s_regenDoneTime != 0 && (now - s_regenDoneTime) < REGEN_SHOW_MS);
  if (regenJustDone)
    display.print("Regen!");
  else {
    display.print("Regen");
    if (s_regenDoneTime != 0 && (now - s_regenDoneTime) >= REGEN_SHOW_MS)
      s_regenDoneTime = 0;
  }

  MenuItem item = menu_current();
  display.setCursor(0, 12);
  display.print(menu_item_label(item));

  int32_t val, vMin, vMax;
  menu_get_value_bounds(params, item, &val, &vMin, &vMax);
  display.setCursor(0, 22);
  const char* valLabel = menu_value_label(item, val);
  if (valLabel)
    display.print(valLabel);
  else
    display.print(val);
  if (vMax > 0) {
      int barW = OLED_WIDTH - 60;
      int fill = (barW * (val - vMin)) / (vMax - vMin + 1);
      if (fill < 0) fill = 0;
      display.drawRect(0, 32, barW, 6, SH110X_WHITE);
      display.fillRect(1, 33, fill, 4, SH110X_WHITE);
  }

  int stepsPerRow = 16;
  int cellW = OLED_WIDTH / stepsPerRow;
  int gridY = 44;
  int cellH = 9;
  int rows = (patternLen > 16) ? 2 : 1;
  for (int row = 0; row < rows; row++) {
    int y = gridY + row * (cellH + 1);
    for (int i = 0; i < stepsPerRow; i++) {
      int stepIdx = row * 16 + i;
      if (stepIdx >= (int)patternLen) break;
      int x = i * cellW;
      StepData sd;
      rhythm_get_step((uint8_t)stepIdx, &sd);
      bool current = (stepIdx == (int)currentStep && params->running);
      if (current) {
        display.fillRect(x + 1, y, cellW - 1, cellH, SH110X_WHITE);
      } else {
        display.drawRect(x, y, cellW, cellH, SH110X_WHITE);
        if (sd.trigger)
          display.fillRect(x + 1, y + 1, cellW - 2, cellH - 2, SH110X_WHITE);
      }
    }
  }

  if (s_lastRefreshMs == 0 || (now - s_lastRefreshMs) >= DISPLAY_REFRESH_MS) {
    s_lastRefreshMs = now;
    display.display();
  }
}
