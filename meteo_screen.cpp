
#include "commun.h"
#include "ui.h"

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
  ui_draw_time();
  ui_draw_bar(anciennePos);
}

void draw_meteo_background()
{
  ecran.fillSprite(0x55E);
}
