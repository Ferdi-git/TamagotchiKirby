#include <Arduino.h>
#include <RotaryEncoder.h>
#include <OneButton.h>
#include "pin_config.h"
#include "ui.h"
#include "input.h"

static OneButton     bouton(PIN_ENC_KEY, true);
static RotaryEncoder encoder(PIN_ENC_B, PIN_ENC_A, RotaryEncoder::LatchMode::TWO03);

static Event pending = EV_NONE;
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

void input_init()
{

}

void input_update()
{
  input_tick();
  long pos = input_get_pos();
  pos = ui_wrap(pos,current_nb_pos);
  if (pos != anciennePos) {
    // the knob moved: pos > anciennePos means one way, otherwise the other
    ui_draw_bar(pos);
    anciennePos = pos;
    Serial.println(pos);
    // only send the button bar to the screen (faster than the whole screen)
    ecran.pushSprite(0, BTN_Y, 0, BTN_Y, SCREEN_W, SCREEN_H - BTN_Y);
  }
}

Event input_get_event()
{
  Event temp;

  temp = pending;
  pending = EV_NONE;
  return temp;
}
