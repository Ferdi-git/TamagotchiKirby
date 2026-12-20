#pragma once


// ---- Pins of the T-Embed CC1101 ----
#define PIN_PWR_EN 15  // powers the screen and the other parts
#define PIN_BACKLIGHT 21
#define PIN_SD_CS 13  // SD card and radio share the SPI wires
#define PIN_RADIO_CS 12  // with the screen: keep them switched off
#define PIN_LEDS 14
#define PIN_ENC_A   4
#define PIN_ENC_B   5
#define PIN_ENC_KEY 0   // pressing the knob
#define PIN_I2C_SDA 8
#define PIN_I2C_SCL 18