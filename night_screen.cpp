

#include "commun.h"

void  draw_night_background();

void action_night_screen()
{
  Serial.println(anciennePos);
  switch (anciennePos)
  {
    case 0:
      go_to_screen(MAIN_SCREEN, 5, 0);
    default:
      break;
  }
  display_request_redraw();
}


void draw_night_screen()
{
  draw_night_background();
    draw_buttons();
  draw_time();
  draw_selectedbox(anciennePos);
}



void draw_night_background()
{
  ecran.fillSprite(0x5FB4);  // was 0x1a5fb4: colours are 16-bit, Wokwi only kept the last 4 digits
}