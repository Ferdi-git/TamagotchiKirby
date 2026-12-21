#pragma once

extern TFT_eSPI         tft;
extern TFT_eSprite      ecran;   // a "sprite" is TFT_eSPI's canvas: draw in memory, then push

void display_init();
void display_request_redraw();
bool display_needs_redraw();
void display_push();