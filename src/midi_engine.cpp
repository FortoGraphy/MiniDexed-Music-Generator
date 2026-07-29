/**
 * midi_engine.cpp - USB MIDI via MIDIUSB (class-compliant)
 */

#include "midi_engine.h"
#include <MIDIUSB.h>

void midi_note_on(uint8_t channel, uint8_t note, uint8_t velocity) {
  midiEventPacket_t ev = { 0x09, (uint8_t)(0x90 | (channel & 0x0F)), note, velocity };
  MidiUSB.sendMIDI(ev);
}

void midi_note_off(uint8_t channel, uint8_t note, uint8_t velocity) {
  midiEventPacket_t ev = { 0x08, (uint8_t)(0x80 | (channel & 0x0F)), note, velocity };
  MidiUSB.sendMIDI(ev);
}

void midi_clock(void) {
  midiEventPacket_t ev = { 0x0F, 0xF8, 0, 0 };
  MidiUSB.sendMIDI(ev);
}

void midi_start(void) {
  midiEventPacket_t ev = { 0x0F, 0xFA, 0, 0 };
  MidiUSB.sendMIDI(ev);
}

void midi_stop(void) {
  midiEventPacket_t ev = { 0x0F, 0xFC, 0, 0 };
  MidiUSB.sendMIDI(ev);
}

void midi_all_notes_off(uint8_t channel) {
  midiEventPacket_t ev = { 0x0B, (uint8_t)(0xB0 | (channel & 0x0F)), 123, 0 };
  MidiUSB.sendMIDI(ev);
}

void midi_flush(void) {
  MidiUSB.flush();
}
