// Hello World for the Ideaspark ESP32 with 1.14" ST7789 TFT (135x240).
// Display driver and pins are set in platformio.ini (build_flags).

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include "secrets.h"

TFT_eSPI tft;

void setup() {
  Serial.begin(115200);
 WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // Initialize WiFi connection

 Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nConnected, IP: ");
  Serial.println(WiFi.localIP());

  configTzTime("EST5EDT,M3.2.0,M11.1.0", "pool.ntp.org");  // change the time zone string to yours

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
  tft.drawString("Hello Jello!", tft.width() / 2, 60, 4);

  Serial.println("Hello World written to the screen");
}

void loop() {
  // Seconds counter, so you can see the board is alive
  static uint32_t last = 0;
  if (millis() - last >= 1000) {
    last = millis();
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextPadding(tft.width() - 4);

   // get the current time of day and format it as a string
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    char timeString[9]; // HH:MM:SS
    strftime(timeString, sizeof(timeString), "%H:%M:%S", timeinfo);
    
    tft.drawString(timeString, tft.width() / 2, 105, 4);

  }
}
