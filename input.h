#pragma once

enum Event { EV_NONE, EV_LEFT, EV_RIGHT, EV_CLICK, EV_LONG_PRESS };

void input_init(void (*click)(), void (*long_press)());
void input_tick();             // call at the start of loop()
long input_get_pos();          // raw encoder position
void input_set_pos(long pos);

void input_init();
void input_update();
Event input_get_event();