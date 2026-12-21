

#include "commun.h"

void  draw_music_background();

void action_music_screen()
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



void draw_music_screen()
{
  draw_music_background();
  draw_buttons();
  draw_time();
  draw_selectedbox(anciennePos);
}


void draw_music_background()
{
  ecran.fillSprite(0xBF40);  // was 0x4abf40: colours are 16-bit, Wokwi only kept the last 4 digits
}