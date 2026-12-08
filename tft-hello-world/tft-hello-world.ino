// Hello World for the ESP32 "Cheap Yellow Display" (CYD) using TFT_eSPI.
// Pins and driver come from libraries/TFT_eSPI/User_Setup.h (already set up for the CYD).

#include <TFT_eSPI.h>

TFT_eSPI tft;  // display object; uses the settings in User_Setup.h

void setup() {
  Serial.begin(115200);

  tft.init();                 // start the display (also turns on the backlight, pin 21)
  tft.invertDisplay(true);    // the ST7789 CYD panel shows inverted colours without this
  tft.setRotation(1);         // landscape: 320 wide x 240 tall

  tft.fillScreen(TFT_BLACK);  // clear the screen

  // Small text in the top-left corner using the built-in font
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("Hello World");

  // Big text centred on the screen (font 4, centred at x=160, y=120)
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextDatum(MC_DATUM); // "middle centre": x,y is the middle of the text
  tft.drawString("Hello World!", tft.width() / 2, tft.height() / 2, 4);

  Serial.println("Hello World written to the screen");
}

void loop() {
  // nothing to do
}
