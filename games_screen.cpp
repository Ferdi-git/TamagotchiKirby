

#include "commun.h"
#include "ui.h"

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
  ui_draw_time();
  ui_draw_bar(anciennePos);
}

void draw_games_background()
{
  ecran.fillSprite(BLUSH_PINK);
}
