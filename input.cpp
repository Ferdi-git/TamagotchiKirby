#include <Arduino.h>
#include <RotaryEncoder.h>
#include <OneButton.h>
#include "pin_config.h"
#include "input.h"

static OneButton     bouton(PIN_ENC_KEY, true);
static RotaryEncoder encoder(PIN_ENC_B, PIN_ENC_A, RotaryEncoder::LatchMode::TWO03);

static void IRAM_ATTR lire_encodeur() { encoder.tick(); }

void input_init(void (*click)(), void (*long_press)())
{
  bouton.attachClick(click);
  bouton.attachLongPressStart(long_press);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), lire_encodeur, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), lire_encodeur, CHANGE);
}

void input_tick()            { bouton.tick(); }
long input_get_pos()         { return encoder.getPosition(); }
void input_set_pos(long pos) { encoder.setPosition(pos); }