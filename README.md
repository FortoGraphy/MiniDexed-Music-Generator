# MiniDexed Random Bass Sequencer

A **USB MIDI random bass-line sequencer** for Arduino Micro. It appears as a class-compliant USB MIDI device (no driver needed on PC or Raspberry Pi). Designed to drive **MiniDexed** or any MIDI synth with scale-based bass patterns: choose scale, root note, pattern type, then generate and tweak in real time.

## Features

- **Bass-line patterns** – Root, Root+5th, Eighth, Syncopated, Walking, Arpeggio, Octave, Pedal, Triad, Groove
- **Scale & root** – Major, Minor, Pentatonic; root C–B (12 semitones)
- **Parameters** – BPM (40–240), pattern length (4–32 steps), density, gate, accent, chaos, seed
- **Run/Stop** – Short press encoder button; **Regenerate** – hold button ≥1 s
- **USB MIDI** – Note On/Off, Start/Stop, All Notes Off on stop

## Hardware

- **Arduino Micro R3** (ATmega32U4, 5V)
- **2× rotary encoders** (e.g. KY-040 / HW-040); encoder 1 with push button (SW)
- **1.3" OLED** – SH1106 or SSD1306, I2C, 128×64
- Power from USB

## Wiring (Arduino Micro R3)

| Component      | Pin  | Arduino pin |
|----------------|------|-------------|
| **OLED I2C**   | SDA  | **D2**      |
|               | SCL  | **D3**      |
| **Encoder 1**  | CLK  | **D4**      |
|               | DT   | **D5**      |
|               | SW   | **D6** (use INPUT_PULLUP) |
| **Encoder 2** | CLK  | **D7**      |
|               | DT   | **D8**      |

- I2C: D2 = SDA, D3 = SCL (hardware `Wire`).
- Encoder CLK/DT: use module pull-ups (connect VCC); do not use `INPUT_PULLUP` on CLK/DT.
- Encoder SW: use `INPUT_PULLUP` on D6 (or external 10kΩ to 5V).

## Build & Upload

[PlatformIO](https://platformio.org/) (CLI or VS Code extension):

```bash
cd MiniDexed_Random_Sequencer
pio run
pio run -t upload
```

**Arduino Micro upload tip:** The 32U4 bootloader is only active briefly after reset. If upload fails:

1. Close Serial Monitor so the port is free.
2. Use a data-capable USB cable.
3. Start upload; when you see “Forcing reset using 1200bps…”, **press RESET** on the board.
4. Or double-tap RESET, then run upload immediately.

If the COM port changes after reset, set it in `platformio.ini` as `upload_port = COMx` (or `/dev/ttyACMx` on Linux).

## Usage

| Control | Action |
|--------|--------|
| **Encoder 1** (rotate) | Move menu (BPM → Scale → Root → Type → Length → …) |
| **Encoder 2** (rotate) | Change value of current parameter |
| **Encoder 1 button** (short press) | Run / Stop |
| **Encoder 1 button** (hold ≥1 s) | Regenerate pattern (new random from current seed) |

### Menu parameters

- **BPM** – 40–240 (16th-note grid)
- **Scale** – Major, Minor, Pentatonic
- **Root** – C, C#, D … B (12 semitones)
- **Type** – Bass pattern (Root, Root+5th, Eighth, Syncopated, Walking, Arpeggio, Octave, Pedal, Triad, Groove)
- **Length** – 4–32 steps
- **Density**, **Swing**, **MIDI Ch**, **Gate**, **Chaos**, **Seed**, **Accent**

## MIDI

- **Note On / Note Off** – Bass notes in scale (base octave C2 = MIDI 36).
- **Start** (0xFA) on Run, **Stop** (0xFC) on Stop.
- **All Notes Off** (CC 123) on Stop to avoid stuck notes.

Device is USB MIDI class–compliant; works with MiniDexed, DAWs, and other MIDI hosts without extra drivers.

## Project structure

```
src/          – main.cpp, rhythm.cpp, menu.cpp, encoder.cpp, display.cpp, midi_engine.cpp
include/      – config.h, menu.h, rhythm.h, encoder_io.h, display.h, midi_engine.h
platformio.ini
```

## Dependencies (PlatformIO)

- `arduino-libraries/MIDIUSB`
- `adafruit/Adafruit SH110X` (or SSD1306 for compatible displays)
- `adafruit/Adafruit GFX Library`
- `paulstoffregen/Encoder`

## License

Use and modify as you like for your project.
