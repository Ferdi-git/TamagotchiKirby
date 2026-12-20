#pragma once

void input_init(void (*click)(), void (*long_press)());
void input_tick();             // call at the start of loop()
long input_get_pos();          // raw encoder position
void input_set_pos(long pos);