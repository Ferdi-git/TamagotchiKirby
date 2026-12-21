#pragma once

#include <TFT_eSPI.h>

extern TFT_eSPI         tft;
extern TFT_eSprite      ecran;   // a "sprite" is TFT_eSPI's canvas: draw in memory, then push

// ---- Constantes ----
const uint16_t GRIS_FOND  = 0x2103;
const uint16_t GRIS_BORD  = 0x4228;
const uint16_t KIRBY_PINK = 0xFD9D;
const uint16_t BLUSH_PINK = 0xFC9D;

// ---- Taille de l'écran (T-Embed: 320 x 170) ----
const int SCREEN_W = 320;
const int SCREEN_H = 170;

void display_init();
void display_request_redraw();
bool display_needs_redraw();
void display_push();