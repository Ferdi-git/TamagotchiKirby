

#include "commun.h"

void  draw_games_background();

void action_games_screen()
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

void draw_games_screen()
{
  draw_games_background();
    draw_buttons();
  draw_time();
  draw_selectedbox(anciennePos);
}

void draw_games_background()
{
  ecran.fillSprite(BLUSH_PINK);
}
