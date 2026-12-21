
#include "display.h"
#include "ui.h"

static void draw_border(int x, int y, uint16_t couleur, int epaisseur)
{
  for (int i = 0; i < epaisseur; i++)
    ecran.drawRoundRect(x + i, y + i, BTN_SIZE - 2*i, BTN_SIZE - 2*i, BTN_RADIUS - 2*i, couleur);
}

void ui_draw_bar(int selected)
{
  for (int b = 0; b < BTN_COUNT; b++)
  {
    int x = BTN_X0 + b * BTN_STEP;
    ecran.fillRoundRect(x, BTN_Y, BTN_SIZE, BTN_SIZE, BTN_RADIUS, GRIS_FOND);
    draw_border(x, BTN_Y, GRIS_BORD, 3);
  }
  // moon on the last button (centre of button 4)
  int cx = BTN_X0 + 4 * BTN_STEP + BTN_SIZE / 2;
  int cy = BTN_Y + BTN_SIZE / 2;
  ecran.fillEllipse(cx, cy, 14, 14, 0xFFFF);
  ecran.fillEllipse(cx + 4, cy, 11, 11, GRIS_FOND);

  draw_border(BTN_X0 + selected * BTN_STEP, BTN_Y, BLUSH_PINK, 4);
}

void ui_draw_time()
{
  ecran.setTextColor(TFT_WHITE);
  ecran.setTextSize(3);
  ecran.setCursor(10, 10);
  ecran.print("18H30");
}

int ui_wrap(int value, int count)
{
    return ((value % count) + count) % count;
}