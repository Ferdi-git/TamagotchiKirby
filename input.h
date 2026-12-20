#pragma once

#define PIN_ENC_A   4
#define PIN_ENC_B   5
#define PIN_ENC_KEY 0   // pressing the knob

void input_init(void (*click)(), void (*long_press)());
void input_tick();             // call at the start of loop()
long input_get_pos();          // raw encoder position
void input_set_pos(long pos);