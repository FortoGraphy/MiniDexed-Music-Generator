/**
 * rhythm.cpp - Bass line sequencer with scale, root, type patterns
 * BPM timing: 16th notes. Scale/root/type pro basove linky.
 */

#include "rhythm.h"
#include <stdlib.h>

static StepData s_pattern[MAX_STEPS];
static uint8_t  s_currentStep;
static uint32_t s_lastStepTime;
static uint8_t  s_patternLen;
static bool     s_stepAdvanced;

static uint32_t s_randState;
static uint32_t nextRand(void) {
  s_randState = s_randState * 1103515245u + 12345u;
  return (s_randState >> 16) & 0x7FFFu;
}

// Scale intervals (semitones from root). Index = scale degree.
// Major: C D E F G A B
static const uint8_t s_scaleMajor[] = { 0, 2, 4, 5, 7, 9, 11 };
// Minor: C D Eb F G Ab Bb
static const uint8_t s_scaleMinor[] = { 0, 2, 3, 5, 7, 8, 10 };
// Pentatonic minor: C Eb F G Bb (5 notes)
static const uint8_t s_scalePenta[] = { 0, 3, 5, 7, 10 };

#define BASS_ROOT      0
#define BASS_ROOT_FIFTH 1
#define BASS_EIGHTH    2
#define BASS_SYNCO     3
#define BASS_WALKING   4
#define BASS_ARPEGGIO  5
#define BASS_OCTAVE    6
#define BASS_PEDAL     7
#define BASS_TRIAD     8
#define BASS_GROOVE    9

#define BASS_OCTAVE_BASE  36   // C2

void rhythm_init(const SeqParams* params) {
  s_patternLen = params->patternLen;
  if (s_patternLen > MAX_STEPS) s_patternLen = MAX_STEPS;
  s_currentStep = 0;
  s_lastStepTime = 0;
  s_stepAdvanced = false;
  s_randState = params->seed;
  rhythm_regenerate(params);
}

static uint32_t step_period_ms(uint16_t bpm) {
  if (bpm == 0) return 500;
  return (uint32_t)60000 / ((uint32_t)bpm * 4);
}

bool rhythm_update(const SeqParams* params, uint32_t nowMs) {
  s_stepAdvanced = false;
  if (!params->running) return false;
  uint32_t period = step_period_ms(params->bpm);
  if (s_lastStepTime == 0) s_lastStepTime = nowMs;
  while ((nowMs - s_lastStepTime) >= period) {
    s_lastStepTime += period;
    s_currentStep++;
    if (s_currentStep >= s_patternLen) s_currentStep = 0;
    s_stepAdvanced = true;
  }
  return s_stepAdvanced;
}

uint8_t rhythm_current_step(void) { return s_currentStep; }
uint8_t rhythm_pattern_len(void) { return s_patternLen; }

void rhythm_get_step(uint8_t stepIndex, StepData* out) {
  if (!out || stepIndex >= MAX_STEPS) return;
  if (stepIndex >= s_patternLen) {
    out->trigger = false;
    out->accent = false;
    out->scaleDegree = 0;
    return;
  }
  *out = s_pattern[stepIndex];
}

void rhythm_get_current_step_data(StepData* out) {
  rhythm_get_step(s_currentStep, out);
}

// Get scale size and interval for degree (0=root, 7=octave)
static uint8_t get_scale_interval(uint8_t scale, uint8_t degree, uint8_t* outSize) {
  if (degree >= 7) {
    *outSize = (scale == SCALE_PENTATONIC) ? 5 : 7;
    return 12;  // octave up
  }
  if (scale == SCALE_PENTATONIC) {
    *outSize = 5;
    return s_scalePenta[degree % 5];
  }
  *outSize = 7;
  return (scale == SCALE_MAJOR) ? s_scaleMajor[degree] : s_scaleMinor[degree];
}

uint8_t rhythm_step_to_midi_note(const StepData* sd, const SeqParams* params) {
  if (!sd || !params || !sd->trigger) return 0;
  uint8_t scaleSize;
  uint8_t semitones = get_scale_interval(params->scale, sd->scaleDegree, &scaleSize);
  int note = BASS_OCTAVE_BASE + params->root + semitones;
  if (note < 0) note = 0;
  if (note > 127) note = 127;
  return (uint8_t)note;
}

// Bass type pattern generators - vraceji scale degree a trigger
static void gen_root(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < p->density;
  out->scaleDegree = 0;
  out->accent = (i % 4 == 0);
}

static void gen_root_fifth(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < p->density;
  out->scaleDegree = (i % 2 == 0) ? 0 : 4;  // root, 5th
  out->accent = (i % 4 == 0);
}

static void gen_eighth(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < (p->density + 20);
  if (out->trigger) out->trigger = (nextRand() % 100) < 85;
  out->scaleDegree = (i % 2 == 0) ? 0 : 4;
  out->accent = (i % 4 == 0);
}

static void gen_syncopated(uint8_t i, const SeqParams* p, StepData* out) {
  bool offbeat = (i % 2 == 1);
  out->trigger = offbeat ? (nextRand() % 100) < (p->density + 10) : (nextRand() % 100) < (p->density - 20);
  out->scaleDegree = (i % 4 == 1 || i % 4 == 3) ? 4 : 0;
  out->accent = offbeat && (nextRand() % 100) < p->accent;
}

static void gen_walking(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < (p->density + 30);
  int walk = (i / 2) % 7;
  out->scaleDegree = (uint8_t)walk;
  out->accent = (i % 4 == 0);
}

static void gen_arpeggio(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = true;
  out->scaleDegree = (uint8_t)(i % 3);  // 0, 1, 2 = root, 3rd, 5th
  if (out->scaleDegree == 1) out->scaleDegree = 2;
  else if (out->scaleDegree == 2) out->scaleDegree = 4;
  out->accent = (i % 4 == 0);
}

static void gen_octave(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < p->density;
  out->scaleDegree = (i % 2 == 0) ? 0 : 7;  // root, octave
  out->accent = (i % 4 == 0);
}

static void gen_pedal(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < (p->density + 40);
  out->scaleDegree = (nextRand() % 100) < (100 - p->chaos) ? 0 : (nextRand() % 3);
  out->accent = (i % 4 == 0);
}

static void gen_triad(uint8_t i, const SeqParams* p, StepData* out) {
  out->trigger = (nextRand() % 100) < p->density;
  uint8_t tri[] = { 0, 2, 4 };
  out->scaleDegree = tri[i % 3];
  out->accent = (i % 4 == 0);
}

static void gen_groove(uint8_t i, const SeqParams* p, StepData* out) {
  bool hit = (i == 0 || i == 4 || i == 8 || i == 12) || (nextRand() % 100) < (p->density - 20);
  out->trigger = hit;
  out->scaleDegree = (i % 2 == 0) ? 0 : 4;
  out->accent = (i % 4 == 0) && hit;
}

typedef void (*BassGenFn)(uint8_t i, const SeqParams* p, StepData* out);
static const BassGenFn s_bassGen[] = {
  gen_root, gen_root_fifth, gen_eighth, gen_syncopated, gen_walking,
  gen_arpeggio, gen_octave, gen_pedal, gen_triad, gen_groove
};

void rhythm_regenerate(const SeqParams* params) {
  s_randState = params->seed;
  s_patternLen = params->patternLen;
  if (s_patternLen > MAX_STEPS) s_patternLen = MAX_STEPS;

  uint8_t type = params->bassType;
  if (type >= BASS_TYPE_COUNT) type = BASS_ROOT;
  BassGenFn gen = s_bassGen[type];

  for (uint8_t i = 0; i < s_patternLen; i++) {
    gen(i, params, &s_pattern[i]);
  }
}

void rhythm_reset(void) {
  s_currentStep = 0;
  s_lastStepTime = 0;
}

void rhythm_sync_timing(void) {
  s_lastStepTime = 0;
}

uint32_t rhythm_gate_ms(const SeqParams* params) {
  uint32_t stepMs = step_period_ms(params->bpm);
  return (stepMs * (uint32_t)params->gateLen) / 100;
}
