
#include <TFT_eSPI.h>
#include "display.h"

static bool must_draw = false;
static TFT_eSPI tft;
TFT_eSprite ecran(&tft);

void display_init()
{

    tft.begin();
    tft.setRotation(3);             // 320 x 170, landscape
    
    if (ecran.createSprite(SCREEN_W, SCREEN_H) == nullptr)
        Serial.println("pas de RAM");
}

void display_request_redraw()
{
    must_draw = true;
}

bool display_needs_redraw()
{
    return must_draw;
}

void display_push()
{
    if (!display_needs_redraw())
        return;
        
    Serial.println("push");
    ecran.pushSprite(0,0);
    must_draw = false;
}