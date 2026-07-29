/**
 * display.h - OLED SSD1306 128x64 I2C UI
 * Top bar: BPM, MIDI Ch, RUN/STOP. Middle: param name, value, bar. Bottom: 16-step grid.
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include "config.h"
#include "menu.h"

struct StepData;  // forward; defined in rhythm.h

/**
 * Initialize display (I2C). Call once from setup().
 */
void display_init(void);

/**
 * Full redraw: top bar (BPM, MIDI Ch, RUN/STOP, Regen), middle (param name, value, bar), bottom (16-step grid).
 */
void display_update(const SeqParams* params);

/**
 * Signal ze probehl Regen - displej zobrazi "Regen!" cca 2 s.
 */
void display_regen_done(void);

#endif // DISPLAY_H
