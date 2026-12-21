
#include "commun.h"

void  draw_meteo_background();

void action_meteo_screen()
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



void draw_meteo_screen()
{
  draw_meteo_background();
    draw_buttons();
  draw_time();
  draw_selectedbox(anciennePos);
}

void draw_meteo_background()
{
  ecran.fillSprite(0x55E);
}
