#pragma once

#define XPOWERS_CHIP_BQ25896
#include <TFT_eSPI.h>      // replaces Adafruit_GFX + Adafruit_ILI9341 on the T-Embed
#include <XPowersLib.h>
#include <Wire.h>
#include <RotaryEncoder.h>
#include <OneButton.h>
#include <FastLED.h>
#include "display.h"


// ---- Barre de boutons ----
const int BTN_SIZE   = 40;   // width and height of one button
const int BTN_RADIUS = 8;    // rounded corners
const int BTN_X0     = 20;   // x of the first button
const int BTN_STEP   = 60;   // distance from one button to the next
const int BTN_Y      = 126;  // y of the top of the buttons

// ---- Écrans ----
enum Screen
{
  MAIN_SCREEN,
  MUSIC_SCREEN,
  METEO_SCREEN,
  GAMES_SCREEN,
  NIGHT_SCREEN
};

// ---- Variables globales ----
extern RotaryEncoder    encoder;
extern OneButton        bouton;
extern Screen             current_screen;
extern int              current_nb_pos;
extern long             anciennePos;
extern CRGB leds[];
const int NB_LEDS = 8;

// ---- Commun ----
void go_to_screen(Screen screen, int nbpos, int pos);
void draw_border(int x, int y, uint16_t couleur, int epaisseur);
void draw_buttons();
void draw_selectedbox(int pos);
void draw_time();

// ---- Écrans ----
void draw_main_screen();   void action_main_screen();   void draw_kirby();
void draw_music_screen();  void action_music_screen();
void draw_meteo_screen();  void action_meteo_screen();
void draw_games_screen();  void action_games_screen();
void draw_night_screen();  void action_night_screen();