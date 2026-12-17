#include <TFT_eSPI.h>
#include <RotaryEncoder.h>
#include <OneButton.h>
#include "commun.h"

// ---- Pins of the T-Embed CC1101 ----
const int PIN_PWR_EN    = 15;  // powers the screen and the other parts
const int PIN_BACKLIGHT = 21;
const int PIN_SD_CS     = 13;  // SD card and radio share the SPI wires
const int PIN_RADIO_CS  = 12;  // with the screen: keep them switched off
const int PIN_ENC_A     = 4;
const int PIN_ENC_B     = 5;
const int PIN_ENC_KEY   = 0;   // pressing the knob
const int PIN_LEDS = 14;
CRGB leds[NB_LEDS];

OneButton bouton(PIN_ENC_KEY, true);
RotaryEncoder encoder(PIN_ENC_B, PIN_ENC_A, RotaryEncoder::LatchMode::TWO03);
TFT_eSPI tft;
TFT_eSprite ecran(&tft);
bool must_draw = false;
long anciennePos = 0;
Screen current_screen = MAIN_SCREEN;
int current_nb_pos = 5;
XPowersPPM PPM;

void setup()
{
  Serial.begin(115200);

  pinMode(PIN_PWR_EN, OUTPUT);    digitalWrite(PIN_PWR_EN, HIGH);
  pinMode(PIN_SD_CS, OUTPUT);     digitalWrite(PIN_SD_CS, HIGH);
  pinMode(PIN_RADIO_CS, OUTPUT);  digitalWrite(PIN_RADIO_CS, HIGH);


  turn_leds_on();

  PPM.init(Wire, 8, 18, BQ25896_SLAVE_ADDRESS);  // SDA 8, SCL 18
  bouton.attachLongPressStart(eteindre);

  tft.begin();
  tft.setRotation(3);             // 320 x 170, landscape
  if (ecran.createSprite(SCREEN_W, SCREEN_H) == nullptr)
    Serial.println("pas de RAM");
  bouton.attachClick(on_click);
  anciennePos = 0;
  draw_main_screen();
  ecran.pushSprite(0, 0);

  pinMode(PIN_BACKLIGHT, OUTPUT); digitalWrite(PIN_BACKLIGHT, HIGH);
}

// in setup():


// new function:
void eteindre() {
  // 1. wait until you let go of the knob,
  while (digitalRead(PIN_ENC_KEY) == LOW) delay(10);

  // 2. turn off the screen and its power
  digitalWrite(PIN_BACKLIGHT, LOW);
  digitalWrite(PIN_PWR_EN, LOW);

  esp_sleep_enable_ext0_wakeup(GPIO_NUM_0, 0);

  // 4. sleep
  esp_deep_sleep_start();
}
void loop()
{
  must_draw = false;

  handle_input();

  if(must_draw)
  {
    ecran.pushSprite(0, 0);
  }

}

void handle_input()
{
  encoder.tick();
  long pos = encoder.getPosition();
  bouton.tick();
  pos = ((pos % current_nb_pos) + current_nb_pos) % current_nb_pos;
  if (pos != anciennePos) {
    // the knob moved: pos > anciennePos means one way, otherwise the other
    draw_selectedbox(pos);
    anciennePos = pos;
    Serial.println(pos);
    // only send the button bar to the screen (faster than the whole screen)
    ecran.pushSprite(0, BTN_Y, 0, BTN_Y, SCREEN_W, SCREEN_H - BTN_Y);
  }
}

void on_click()
{

  switch (current_screen)
  {
    case MAIN_SCREEN:
      action_main_screen();
    break;
    case MUSIC_SCREEN:
      action_music_screen();
    break;
    case METEO_SCREEN:
      action_meteo_screen();
    break;
    case GAMES_SCREEN:
      action_games_screen();
    break;
    case NIGHT_SCREEN:
      action_night_screen();
    break;
  }
}

void go_to_screen(Screen screen,int nbpos, int pos)
{
  draw_screen(screen);
  current_screen = screen;
  current_nb_pos = nbpos;
  encoder.setPosition(pos);
  anciennePos = pos;
}

void draw_screen(Screen screen)
{
  switch (screen)
  {
    case MAIN_SCREEN:
      draw_main_screen();
    break;
    case MUSIC_SCREEN:
      draw_music_screen();
    break;
    case METEO_SCREEN:
      draw_meteo_screen();
    break;
    case GAMES_SCREEN:
      draw_games_screen();
    break;
    case NIGHT_SCREEN:
      draw_night_screen();
    break;
  }
}


void draw_selectedbox(int pos)
{
  int oldx = BTN_X0 + anciennePos * BTN_STEP;
  draw_border(oldx, BTN_Y, GRIS_FOND, 4);   // erase the pink border
  draw_border(oldx, BTN_Y, GRIS_BORD, 3);   // put the normal border back
  draw_border(BTN_X0 + pos * BTN_STEP, BTN_Y, BLUSH_PINK, 4);
}


void draw_buttons()
{
  for (int b = 0; b < 5; b++)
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
}

void draw_border(int x, int y, uint16_t couleur, int epaisseur)
{
  for (int i = 0; i < epaisseur; i++)
    ecran.drawRoundRect(x + i, y + i, BTN_SIZE - 2*i, BTN_SIZE - 2*i, BTN_RADIUS - 2*i, couleur);
}

void   turn_leds_on()
{
  FastLED.addLeds<WS2813, 14, GRB>(leds, 8); 
  FastLED.setBrightness(50);           
  fill_solid(leds, 8, CRGB::Pink);
  FastLED.show();       
}
