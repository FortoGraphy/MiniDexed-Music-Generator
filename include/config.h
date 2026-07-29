/**
 * config.h - Pin definitions and global constants
 * Arduino Micro R3 - USB MIDI Random Rhythm Generator (MiniDexed)
 *
 * Pinout: I2C D2 (SDA), D3 (SCL). Enkodery: ENC1 D4,D5,D6(SW), ENC2 D7,D8.
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------------------------------------------------------------------------
// OLED SSD1306 (I2C, 128x64)
// ---------------------------------------------------------------------------
#define OLED_WIDTH   128
#define OLED_HEIGHT  64
#define OLED_ADDR    0x3C   // 1.3" IIC: na modulu 0x78 = 0x3C (7-bit), nebo 0x7A = 0x3D
// I2C pins: D2 = SDA, D3 = SCL (hardware Wire on Arduino Micro)

// ---------------------------------------------------------------------------
// Encoder 1 (menu + SW)
// ---------------------------------------------------------------------------
#define ENC1_CLK     4
#define ENC1_DT      5
#define ENC1_SW      6

// ---------------------------------------------------------------------------
// Encoder 2 (zmena hodnoty parametru)
// ---------------------------------------------------------------------------
#define ENC2_CLK     7
#define ENC2_DT      8

// ---------------------------------------------------------------------------
// Parameter limits (from plan)
// ---------------------------------------------------------------------------
#define BPM_MIN           40
#define BPM_MAX           240
#define PATTERN_LEN_MIN   4
#define PATTERN_LEN_MAX   32
#define DENSITY_MIN       0
#define DENSITY_MAX       100
#define SWING_MIN         0
#define SWING_MAX         100
#define MIDI_CH_MIN       0
#define MIDI_CH_MAX       15
#define GATE_LEN_MIN      1
#define GATE_LEN_MAX      100   // % of step
#define CHAOS_MIN         0
#define CHAOS_MAX         100
#define ACCENT_MIN        0
#define ACCENT_MAX        100
#define NOTE_MIN          0
#define NOTE_MAX          127
#define SCALE_MAJOR       0
#define SCALE_MINOR       1
#define SCALE_PENTATONIC  2
#define SCALE_COUNT       3
#define ROOT_COUNT        12   // C .. B
#define BASS_TYPE_COUNT   10   // typy basovych linek
#define SEED_MAX          2147483647

// ---------------------------------------------------------------------------
// Sequencer
// ---------------------------------------------------------------------------
#define MAX_STEPS         32
#define DEFAULT_STEPS     16

// ---------------------------------------------------------------------------
// Encoder debounce (ms)
// ---------------------------------------------------------------------------
#define SW_DEBOUNCE_MS    40     // SW min stable time before edge
#define ENC_STEP_MS       35     // min ms between encoder steps (anti-bounce)

#endif // CONFIG_H
