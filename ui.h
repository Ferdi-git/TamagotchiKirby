#pragma once

// ---- Barre de boutons ----
const int BTN_SIZE   = 40;   // width and height of one button
const int BTN_RADIUS = 8;    // rounded corners
const int BTN_X0     = 20;   // x of the first button
const int BTN_STEP   = 60;   // distance from one button to the next
const int BTN_Y      = 126;  // y of the top of the buttons
const int BTN_COUNT = 5;

void ui_draw_bar(int selected);

void ui_draw_time();

int ui_wrap(int value, int count);