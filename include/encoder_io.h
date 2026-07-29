/**
 * encoder_io.h - Interface pro rotary encoders (2x HW-040)
 * Pouziva Paul Stoffregen Encoder library.
 */

#ifndef ENCODER_IO_H
#define ENCODER_IO_H

#include "config.h"

#define ENC_COUNT  2

enum EncoderId {
  ENC_1 = 0,  // menu + SW
  ENC_2,      // zmena hodnoty parametru
};

struct EncoderState {
  int8_t delta[ENC_COUNT];  // -1 CCW, 0 none, +1 CW
  uint16_t swHoldMs;        // pri uvolneni: jak dlouho bylo drzeno (0 = nic)
};

void encoder_init(void);
void encoder_poll(EncoderState* out);

#endif // ENCODER_IO_H
