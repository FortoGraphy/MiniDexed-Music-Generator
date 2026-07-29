/**
 * menu.cpp - Menu and parameter handling implementation
 */

#include "menu.h"
#include <stdlib.h>

static MenuItem s_currentItem = MENU_BPM;

void menu_init(SeqParams* params) {
  params->bpm = 120;
  params->scale = SCALE_MINOR;
  params->root = 0;     // C
  params->bassType = 0; // Root
  params->patternLen = 16;
  params->density = 70;
  params->swing = 0;
  params->midiCh = 0;   // default MIDI channel
  params->note = 36;    // base octave (C2)
  params->gateLen = 50;
  params->chaos = 20;
  params->seed = 12345;
  params->accent = 30;
  params->running = false;
  s_currentItem = MENU_BPM;
}

MenuItem menu_current(void) {
  return s_currentItem;
}

void menu_move(int8_t delta) {
  int n = (int)s_currentItem + (int)delta;
  while (n < 0) n += (int)MENU_COUNT;
  while (n >= (int)MENU_COUNT) n -= (int)MENU_COUNT;
  s_currentItem = (MenuItem)n;
}

static void clamp_param(SeqParams* p, MenuItem item, int32_t* v, int32_t minV, int32_t maxV) {
  if (*v < minV) *v = minV;
  if (*v > maxV) *v = maxV;
  switch (item) {
    case MENU_BPM:         p->bpm = (uint16_t)*v; break;
    case MENU_SCALE:       p->scale = (uint8_t)*v; break;
    case MENU_ROOT:        p->root = (uint8_t)*v; break;
    case MENU_TYPE:        p->bassType = (uint8_t)*v; break;
    case MENU_PATTERN_LEN:  p->patternLen = (uint8_t)*v; break;
    case MENU_DENSITY:      p->density = (uint8_t)*v; break;
    case MENU_SWING:        p->swing = (uint8_t)*v; break;
    case MENU_MIDI_CH:      p->midiCh = (uint8_t)*v; break;
    case MENU_NOTE:         p->note = (uint8_t)*v; break;
    case MENU_GATE_LEN:     p->gateLen = (uint8_t)*v; break;
    case MENU_CHAOS:        p->chaos = (uint8_t)*v; break;
    case MENU_SEED:         p->seed = (uint32_t)*v; break;
    case MENU_ACCENT:       p->accent = (uint8_t)*v; break;
    default: break;
  }
}

bool menu_change_value(SeqParams* params, int8_t delta) {
  if (delta == 0) return false;
  const int8_t step = 1;  // vzdy krok 1
  int32_t v;
  switch (s_currentItem) {
    case MENU_BPM:
      v = (int32_t)params->bpm + (int32_t)delta * step;
      clamp_param(params, MENU_BPM, &v, BPM_MIN, BPM_MAX);
      break;
    case MENU_SCALE:
      v = (int32_t)params->scale + (int32_t)delta * step;
      clamp_param(params, MENU_SCALE, &v, 0, SCALE_COUNT - 1);
      break;
    case MENU_ROOT:
      v = (int32_t)params->root + (int32_t)delta * step;
      clamp_param(params, MENU_ROOT, &v, 0, ROOT_COUNT - 1);
      break;
    case MENU_TYPE:
      v = (int32_t)params->bassType + (int32_t)delta * step;
      clamp_param(params, MENU_TYPE, &v, 0, BASS_TYPE_COUNT - 1);
      break;
    case MENU_PATTERN_LEN:
      v = (int32_t)params->patternLen + (int32_t)delta * step;
      clamp_param(params, MENU_PATTERN_LEN, &v, PATTERN_LEN_MIN, PATTERN_LEN_MAX);
      break;
    case MENU_DENSITY:
      v = (int32_t)params->density + (int32_t)delta * step;
      clamp_param(params, MENU_DENSITY, &v, DENSITY_MIN, DENSITY_MAX);
      break;
    case MENU_SWING:
      v = (int32_t)params->swing + (int32_t)delta * step;
      clamp_param(params, MENU_SWING, &v, SWING_MIN, SWING_MAX);
      break;
    case MENU_MIDI_CH:
      v = (int32_t)params->midiCh + (int32_t)delta * step;
      clamp_param(params, MENU_MIDI_CH, &v, MIDI_CH_MIN, MIDI_CH_MAX);
      break;
    case MENU_NOTE:
      v = (int32_t)params->note + (int32_t)delta * step;
      clamp_param(params, MENU_NOTE, &v, NOTE_MIN, NOTE_MAX);
      break;
    case MENU_GATE_LEN:
      v = (int32_t)params->gateLen + (int32_t)delta * step;
      clamp_param(params, MENU_GATE_LEN, &v, GATE_LEN_MIN, GATE_LEN_MAX);
      break;
    case MENU_CHAOS:
      v = (int32_t)params->chaos + (int32_t)delta * step;
      clamp_param(params, MENU_CHAOS, &v, CHAOS_MIN, CHAOS_MAX);
      break;
    case MENU_SEED: {
      int32_t cur = (int32_t)(params->seed & 0x7FFFFFFF);
      v = (delta > 0) ? ((cur >= (int32_t)SEED_MAX) ? (int32_t)SEED_MAX : cur + 1)
                      : ((cur <= 0) ? 0 : cur - 1);
      clamp_param(params, MENU_SEED, &v, 0, (int32_t)SEED_MAX);
      break;
    }
    case MENU_ACCENT:
      v = (int32_t)params->accent + (int32_t)delta * step;
      clamp_param(params, MENU_ACCENT, &v, ACCENT_MIN, ACCENT_MAX);
      break;
    default:
      return false;
  }
  return false;
}

void menu_apply_chaos(SeqParams* params, int8_t delta) {
  if (delta == 0) return;
  int32_t v = (int32_t)params->chaos + (int32_t)delta * 5;
  if (v < CHAOS_MIN) v = CHAOS_MIN;
  if (v > CHAOS_MAX) v = CHAOS_MAX;
  params->chaos = (uint8_t)v;
}

void menu_get_value_bounds(const SeqParams* params, MenuItem item, int32_t* value, int32_t* minVal, int32_t* maxVal) {
  if (!params) return;
  switch (item) {
    case MENU_BPM:          *value = params->bpm;         *minVal = BPM_MIN;          *maxVal = BPM_MAX;          break;
    case MENU_SCALE:        *value = params->scale;       *minVal = 0;                *maxVal = SCALE_COUNT - 1;   break;
    case MENU_ROOT:         *value = params->root;         *minVal = 0;                *maxVal = ROOT_COUNT - 1;    break;
    case MENU_TYPE:         *value = params->bassType;     *minVal = 0;                *maxVal = BASS_TYPE_COUNT - 1; break;
    case MENU_PATTERN_LEN:  *value = params->patternLen;  *minVal = PATTERN_LEN_MIN; *maxVal = PATTERN_LEN_MAX;   break;
    case MENU_DENSITY:      *value = params->density;     *minVal = DENSITY_MIN;     *maxVal = DENSITY_MAX;       break;
    case MENU_SWING:        *value = params->swing;       *minVal = SWING_MIN;       *maxVal = SWING_MAX;         break;
    case MENU_MIDI_CH:      *value = params->midiCh;      *minVal = MIDI_CH_MIN;     *maxVal = MIDI_CH_MAX;       break;
    case MENU_NOTE:         *value = params->note;        *minVal = NOTE_MIN;        *maxVal = NOTE_MAX;           break;
    case MENU_GATE_LEN:     *value = params->gateLen;     *minVal = GATE_LEN_MIN;    *maxVal = GATE_LEN_MAX;      break;
    case MENU_CHAOS:        *value = params->chaos;       *minVal = CHAOS_MIN;       *maxVal = CHAOS_MAX;         break;
    case MENU_SEED:         *value = (int32_t)(params->seed & 0x7FFFFFFF); *minVal = 0; *maxVal = (int32_t)SEED_MAX; break;
    case MENU_ACCENT:       *value = params->accent;      *minVal = ACCENT_MIN;      *maxVal = ACCENT_MAX;        break;
    default:                *value = 0;                   *minVal = 0;                *maxVal = 0;                break;
  }
}

const char* menu_item_label(MenuItem item) {
  switch (item) {
    case MENU_BPM:         return "BPM";
    case MENU_SCALE:       return "Scale";
    case MENU_ROOT:        return "Root";
    case MENU_TYPE:        return "Type";
    case MENU_PATTERN_LEN: return "Length";
    case MENU_DENSITY:     return "Density";
    case MENU_SWING:       return "Swing";
    case MENU_MIDI_CH:     return "MIDI Ch";
    case MENU_NOTE:        return "Note";
    case MENU_GATE_LEN:    return "Gate";
    case MENU_CHAOS:       return "Chaos";
    case MENU_SEED:        return "Seed";
    case MENU_ACCENT:      return "Accent";
    default:               return "?";
  }
}

static const char* s_rootNames[] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
static const char* s_scaleNames[] = { "Major", "Minor", "Pentatonic" };
static const char* s_bassTypeNames[] = {
  "Root", "Root+5th", "Eighth", "Syncopated", "Walking",
  "Arpeggio", "Octave", "Pedal", "Triad", "Groove"
};

const char* menu_value_label(MenuItem item, int32_t value) {
  switch (item) {
    case MENU_SCALE:
      if (value >= 0 && value < SCALE_COUNT) return s_scaleNames[value];
      return "?";
    case MENU_ROOT:
      if (value >= 0 && value < ROOT_COUNT) return s_rootNames[value];
      return "?";
    case MENU_TYPE:
      if (value >= 0 && value < BASS_TYPE_COUNT) return s_bassTypeNames[value];
      return "?";
    default:
      return nullptr;
  }
}
