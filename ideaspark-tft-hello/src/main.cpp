// Hello World for the Ideaspark ESP32 with 1.14" ST7789 TFT (135x240).
// Display driver and pins are set in platformio.ini (build_flags).

#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;

void setup() {
  Serial.begin(115200);

  tft.init();                 // also switches the backlight on (TFT_BL)
  tft.setRotation(1);         // landscape: 240 wide x 135 tall
  // If colours look wrong (black background shows white), flip this:
  tft.invertDisplay(true);

  tft.fillScreen(TFT_BLACK);

  // Colour bars along the top, to check colours and edge alignment
  const uint16_t colours[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_CYAN, TFT_MAGENTA};
  int barW = tft.width() / 6;
  for (int i = 0; i < 6; i++) {
    tft.fillRect(i * barW, 0, barW, 20, colours[i]);
  }

  // Outline the whole screen: all four edges should be visible
  tft.drawRect(0, 0, tft.width(), tft.height(), TFT_WHITE);

  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Hello Ideaspark!", tft.width() / 2, 60, 4);

  Serial.println("Hello World written to the screen");
}

void loop() {
  // Seconds counter, so you can see the board is alive
  static uint32_t last = 0;
  if (millis() - last >= 1000) {
    last = millis();
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextPadding(tft.width() - 4);
    tft.drawString(String(last / 1000) + " s", tft.width() / 2, 105, 4);
  }
}
