#include <TFT_eSPI.h>
#include "commun.h"
#include "pin_config.h"
#include "input.h"
#include "ui.h"

CRGB leds[NB_LEDS];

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

  PPM.init(Wire, PIN_I2C_SDA, PIN_I2C_SCL, BQ25896_SLAVE_ADDRESS);  // SDA 8, SCL 18


  display_init();
  input_init(on_click, eteindre);
  anciennePos = 0;
  draw_main_screen();
  display_request_redraw();
  display_push();

  pinMode(PIN_BACKLIGHT, OUTPUT); digitalWrite(PIN_BACKLIGHT, HIGH);
}

// new function:
void eteindre()
{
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
  handle_input();
  if(display_needs_redraw())
    display_push();
}

void handle_input()
{
  input_tick();
  long pos = input_get_pos();
  pos = ui_wrap(pos,current_nb_pos);
  if (pos != anciennePos) {
    // the knob moved: pos > anciennePos means one way, otherwise the other
    ui_draw_bar(pos);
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
  input_set_pos(pos);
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


void   turn_leds_on()
{
  FastLED.addLeds<WS2813, 14, GRB>(leds, 8); 
  FastLED.setBrightness(50);           
  fill_solid(leds, 8, CRGB::Pink);
  FastLED.show();       
}