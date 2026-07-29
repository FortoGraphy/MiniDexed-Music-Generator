/**
 * midi_engine.h - USB MIDI (MIDIUSB): Note On/Off, Clock, Start/Stop
 * Class-compliant; no driver needed on PC or Raspberry Pi.
 */

#ifndef MIDI_ENGINE_H
#define MIDI_ENGINE_H

#include "config.h"
#include "menu.h"

/**
 * Send Note On. velocity 0-127. channel 0-15.
 */
void midi_note_on(uint8_t channel, uint8_t note, uint8_t velocity);

/**
 * Send Note Off (velocity 0 or explicit Note Off).
 */
void midi_note_off(uint8_t channel, uint8_t note, uint8_t velocity);

/**
 * Send MIDI Clock (optional; call 24 times per quarter note).
 */
void midi_clock(void);

/**
 * Send Start (reset to beginning of sequence).
 */
void midi_start(void);

/**
 * Send Stop.
 */
void midi_stop(void);

/**
 * All Notes Off on channel (CC 123) - kills stuck notes.
 */
void midi_all_notes_off(uint8_t channel);

/**
 * Flush USB MIDI buffer (call periodically in loop).
 */
void midi_flush(void);

#endif // MIDI_ENGINE_H
