/**
 * rhythm.h - Step sequencer with probability, Euclidean, accents, seedable random
 * Timing via millis(); BPM-based step advance.
 */

#ifndef RHYTHM_H
#define RHYTHM_H

#include "config.h"
#include "menu.h"

// One step: trigger, accent, scale degree (0-6, 7=octave up)
struct StepData {
  bool trigger;
  bool accent;
  uint8_t scaleDegree;  // 0=root, 1=2nd, ... 7=root+octave
};

/**
 * Initialize rhythm engine. Call after menu_init.
 */
void rhythm_init(const SeqParams* params);

/**
 * Update rhythm: advance step when timing elapsed (call every loop).
 * Returns true when step advanced (caller can send MIDI).
 */
bool rhythm_update(const SeqParams* params, uint32_t nowMs);

/**
 * Get current step index (0 .. patternLen-1).
 */
uint8_t rhythm_current_step(void);

/**
 * Get pattern length in use.
 */
uint8_t rhythm_pattern_len(void);

/**
 * Get step data for a given step index (for display and MIDI).
 */
void rhythm_get_step(uint8_t stepIndex, StepData* out);

/**
 * Get current step data (for MIDI trigger).
 */
void rhythm_get_current_step_data(StepData* out);

/**
 * Re-generate pattern (probability + optional Euclidean). Use params->seed.
 */
void rhythm_regenerate(const SeqParams* params);

/**
 * Reset to step 0 (e.g. on Stop or Reset action).
 */
void rhythm_reset(void);

/**
 * Resync timing (e.g. when BPM changed). Keeps current step.
 */
void rhythm_sync_timing(void);

/**
 * Compute gate duration in ms from params (gate length % of step).
 */
uint32_t rhythm_gate_ms(const SeqParams* params);

/**
 * Compute MIDI note from step data (scale degree + root + scale).
 * Returns 0-127, base octave C2=36.
 */
uint8_t rhythm_step_to_midi_note(const StepData* sd, const SeqParams* params);

#endif // RHYTHM_H
