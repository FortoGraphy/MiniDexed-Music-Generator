/**
 * menu.h - Menu state and parameter handling
 * BPM, length, density, swing, MIDI ch, note, gate, chaos, seed, accent,
 * Run/Stop = kratky klik SW. Re-gen = podrzeni SW >= 1 s.
 */

#ifndef MENU_H
#define MENU_H

#include "config.h"

enum MenuItem {
  MENU_BPM = 0,
  MENU_SCALE,
  MENU_ROOT,
  MENU_TYPE,
  MENU_PATTERN_LEN,
  MENU_DENSITY,
  MENU_SWING,
  MENU_MIDI_CH,
  MENU_NOTE,
  MENU_GATE_LEN,
  MENU_CHAOS,
  MENU_SEED,
  MENU_ACCENT,
  MENU_COUNT
};

struct SeqParams {
  uint16_t bpm;
  uint8_t  scale;      // 0=major, 1=minor, 2=pentatonic
  uint8_t  root;       // 0=C .. 11=B
  uint8_t  bassType;   // typ basove linky
  uint8_t  patternLen;
  uint8_t  density;    // 0-100 %
  uint8_t  swing;      // 0-100 %
  uint8_t  midiCh;     // 0-15
  uint8_t  note;       // base octave / offset
  uint8_t  gateLen;    // 1-100 % of step
  uint8_t  chaos;      // 0-100
  uint32_t seed;       // random seed
  uint8_t  accent;     // 0-100
  bool     running;
};

/**
 * Initialize default parameters.
 */
void menu_init(SeqParams* params);

/**
 * Get current menu item (for display).
 */
MenuItem menu_current(void);

/**
 * Move menu selection (Encoder 1). delta: -1 up, +1 down. Plynule - na konci zacatek.
 */
void menu_move(int8_t delta);

/**
 * Change value of current parameter (Encoder 2). step = 1.
 */
bool menu_change_value(SeqParams* params, int8_t delta);

void menu_apply_chaos(SeqParams* params, int8_t delta);


/**
 * Get min/max and current value for display (numeric items). Pass params for current value.
 */
void menu_get_value_bounds(const SeqParams* params, MenuItem item, int32_t* value, int32_t* minVal, int32_t* maxVal);

/**
 * Get label string for menu item (for OLED).
 */
const char* menu_item_label(MenuItem item);

/**
 * Get value display string for Scale/Root/Type (text labels).
 * Returns nullptr for numeric items (use val directly).
 */
const char* menu_value_label(MenuItem item, int32_t value);

#endif // MENU_H
