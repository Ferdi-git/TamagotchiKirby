
#include "commun.h"

int kirby_x = 155;
int kirby_y = 78;

void draw_main_background();
void draw_kirby();
void draw_time();
void change_led_color();

void action_main_screen()
{
    Serial.print("clic sur le bouton ");
  Serial.println(anciennePos);
  switch (anciennePos)
  {
    case 0:
      //Other
      break;
    case 1:
      go_to_screen(MUSIC_SCREEN, 1, 0);
      break;
    case 2:
      go_to_screen(METEO_SCREEN, 1, 0);
      break;
    case 3:
      go_to_screen(GAMES_SCREEN, 1, 0);
      break;
    case 4:
      go_to_screen(NIGHT_SCREEN, 1, 0);
      break;
    default:
      break;
  }
  display_request_redraw();
}

void draw_main_screen()
{
  draw_main_background();
  draw_kirby();
  draw_buttons();
  draw_time();
  draw_selectedbox(anciennePos);
  change_led_color();
}

void draw_time()
{
  ecran.setTextColor(TFT_WHITE);
  ecran.setTextSize(3);
  ecran.setCursor(10, 10);
  ecran.print("18H30");
}

// Clouds: same x, y squeezed from 240 to 170 px high
void draw_main_background()
{
  ecran.fillSprite(0x55E);

  // cloud
  ecran.fillEllipse(37, 156, 71, 41, 0xFFFF);
  ecran.fillEllipse(127, 173, 71, 41, 0xFFFF);
  ecran.fillEllipse(226, 159, 75, 48, 0xFFFF);
  ecran.fillEllipse(51, 171, 71, 41, 0xFFFF);
  ecran.fillEllipse(298, 156, 71, 44, 0xFFFF);
}


void draw_kirby()
{
  int x = kirby_x;
  int y = kirby_y;

  // feet2
  ecran.fillEllipse(x + 45, y + 41, 27, 18, 0xE8EC);
  // feet
  ecran.fillEllipse(x - 39, y + 42, 27, 18, 0xE8EC);
  // arm
  ecran.fillEllipse(x + 56, y - 16, 19, 18, 0xFD9D);
  // arm
  ecran.fillEllipse(x - 55, y - 5, 19, 18, 0xFD9D);
  // body
  ecran.fillEllipse(x, y, 53, 51, 0xFD9D);
  // eye2
  ecran.fillEllipse(x + 24, y - 18, 13, 19, 0xFFFF);
  // eye1
  ecran.fillEllipse(x - 21, y - 18, 13, 19, 0xFFFF);
  // eye2
  ecran.fillEllipse(x + 26, y - 19, 11, 15, 0x0);
  // eye1
  ecran.fillEllipse(x - 24, y - 19, 11, 15, 0x0);
  // eye1 shine
  ecran.fillEllipse(x - 20, y - 27, 4, 7, 0xFFFF);
  // eye2 shine
  ecran.fillEllipse(x + 32, y - 26, 4, 7, 0xFFFF);
  // mouth
  ecran.fillEllipse(x + 1, y + 16, 3, 3, 0x0);
  // blush
  ecran.fillEllipse(x + 34, y + 10, 11, 5, 0xFC9D);
  // blush
  ecran.fillEllipse(x - 34, y + 10, 12, 6, 0xFC9D);
  // star
  ecran.fillEllipse(x + 66, y - 43, 13, 23, 0xFE85);
  // star
  ecran.fillEllipse(x + 66, y - 43, 23, 13, 0xFE85);
  // star sparkle
  ecran.fillEllipse(x + 72, y - 57, 4, 6, 0xFF31);

}


  void change_led_color()
{
  fill_solid(leds, NB_LEDS, CRGB::Blue);   // all 8 LEDs pink
  FastLED.show();                          // send the colour
}