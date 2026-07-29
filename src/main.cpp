/**
 * Arduino Micro R3 - USB MIDI Random Rhythm Generator (MiniDexed)
 * Pin definitions in include/config.h. No delay(); non-blocking.
 */

#include <Arduino.h>
#include "config.h"
#include "encoder_io.h"
#include "menu.h"
#include "rhythm.h"
#include "midi_engine.h"
#include "display.h"

static SeqParams params;
static EncoderState encState;
static uint32_t noteOffTime;   // when to send Note Off (0 = none pending)
static uint8_t noteOffNote;    // note to turn off
static uint8_t noteOffCh;

void setup() {
  encoder_init();
  menu_init(&params);
  rhythm_init(&params);
  display_init();
  noteOffTime = 0;
  noteOffCh = 0;
  noteOffNote = 0;
}

void loop() {
  uint32_t now = millis();

  // ----- Encoder input (state machine: process only on events) -----
  encoder_poll(&encState);
  if (encState.delta[ENC_1] != 0)
    menu_move(encState.delta[ENC_1]);

  if (encState.delta[ENC_2] != 0) {
    MenuItem item = menu_current();
    uint16_t oldBpm = params.bpm;
    menu_change_value(&params, encState.delta[ENC_2]);
    if (item == MENU_BPM && params.bpm != oldBpm)
      rhythm_sync_timing();
    if (item == MENU_TYPE || item == MENU_PATTERN_LEN || item == MENU_DENSITY || item == MENU_CHAOS || item == MENU_SEED)
      rhythm_regenerate(&params);
  }

  // SW: kratky klik = Run/Stop, podrzeni >= 1 s = Re-gen
  if (encState.swHoldMs > 0) {
    if (encState.swHoldMs >= 1000) {
      rhythm_regenerate(&params);
      display_regen_done();
    } else {
      params.running = !params.running;
      if (params.running)
        midi_start();
      else {
        midi_stop();
        if (noteOffTime != 0) {
          midi_note_off(noteOffCh, noteOffNote, 0);
          noteOffTime = 0;
        }
        midi_all_notes_off(params.midiCh);
      }
    }
  }

  // ----- Rhythm step advance (catch up all missed steps) -----
  while (rhythm_update(&params, now) && params.running) {
    StepData sd;
    rhythm_get_current_step_data(&sd);
    if (sd.trigger) {
      uint8_t note = rhythm_step_to_midi_note(&sd, &params);
      if (note > 0) {
        if (noteOffTime != 0) {
          midi_note_off(noteOffCh, noteOffNote, 0);
          noteOffTime = 0;
        }
        uint8_t vel = sd.accent ? (uint8_t)(127 * (params.accent + 50) / 100) : 100;
        if (vel > 127) vel = 127;
        midi_note_on(params.midiCh, note, vel);
        uint32_t gateMs = rhythm_gate_ms(&params);
        noteOffTime = now + gateMs;
        noteOffNote = note;
        noteOffCh = params.midiCh;
      }
    }
  }

  // ----- Pending Note Off -----
  if (noteOffTime != 0 && now >= noteOffTime) {
    midi_note_off(noteOffCh, noteOffNote, 0);
    noteOffTime = 0;
  }

  // ----- Display -----
  display_update(&params);

  midi_flush();
}
