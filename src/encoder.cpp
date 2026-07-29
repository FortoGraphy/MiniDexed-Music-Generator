/**
 * encoder.cpp - Paul Stoffregen Encoder library, 2x HW-040
 * Debounced: min interval between steps, accumulated turns preserved.
 * ENC_2 reversed (CW = decrease, CCW = increase).
 */
#define ENCODER_DO_NOT_USE_INTERRUPTS
#include <Encoder.h>

#include "config.h"
#include "encoder_io.h"

static Encoder enc1(ENC1_CLK, ENC1_DT);
static Encoder enc2(ENC2_CLK, ENC2_DT);

// SW state machine
static uint8_t swState;
static uint32_t swStateTime;
static uint32_t swPressTime;
static uint16_t swHoldMsOut;

// Encoder step debounce: accumulate during cooldown, output when ready
static int32_t pendingEnc1, pendingEnc2;
static uint32_t lastEnc1Out, lastEnc2Out;

void encoder_init(void) {
  pinMode(ENC1_SW, INPUT_PULLUP);
  swState = digitalRead(ENC1_SW) ? 1 : 0;
  swStateTime = 0;
  swPressTime = 0;
  swHoldMsOut = 0;
  pendingEnc1 = 0;
  pendingEnc2 = 0;
  lastEnc1Out = 0;
  lastEnc2Out = 0;
}

void encoder_poll(EncoderState* out) {
  uint32_t now = millis();

  // Read and accumulate (never lose turns)
  pendingEnc1 += enc1.readAndReset();
  pendingEnc2 += enc2.readAndReset();

  // Output only after cooldown, one step at a time
  out->delta[ENC_1] = 0;
  out->delta[ENC_2] = 0;

  if (now - lastEnc1Out >= ENC_STEP_MS && pendingEnc1 != 0) {
    out->delta[ENC_1] = (pendingEnc1 > 0) ? 1 : -1;
    pendingEnc1 -= out->delta[ENC_1];
    lastEnc1Out = now;
  }
  if (now - lastEnc2Out >= ENC_STEP_MS && pendingEnc2 != 0) {
    out->delta[ENC_2] = (pendingEnc2 > 0) ? -1 : 1;  // reversed
    pendingEnc2 += out->delta[ENC_2];  // subtract magnitude
    lastEnc2Out = now;
  }

  // SW: edge-triggered debounce
  uint8_t sw = digitalRead(ENC1_SW) ? 1 : 0;
  if (sw != swState && (now - swStateTime) >= SW_DEBOUNCE_MS) {
    swStateTime = now;
    swState = sw;
    if (sw == 0) {
      swPressTime = now;
    } else {
      swHoldMsOut = (uint16_t)(now - swPressTime);
      if (swHoldMsOut > 60000) swHoldMsOut = 0;
    }
  }
  out->swHoldMs = swHoldMsOut;
  swHoldMsOut = 0;
}
