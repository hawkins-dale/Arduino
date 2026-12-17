// Time and temperature for the Ideaspark ESP32 with 1.14" ST7789 TFT (135x240).
// Display driver and pins are set in platformio.ini (build_flags).

#include <Arduino.h>
#include <TFT_eSPI.h>
//#include "Free_Fonts.h" // Include the header file with the font definitions
#include <WiFi.h>
#include "secrets.h"

 
// set up the database connection
#define ESP32_MYSQL_DEBUG_PORT      Serial

// Debug Level from 0 to 4
#define _ESP32_MYSQL_LOGLEVEL_   3 // less verbose   4 // _rather_ verbose

#include <ESP32_MySQL.h>
ESP32_MySQL_Connection conn((Client *)&client);
IPAddress sqlserverIP = IPAddress(192, 168, 4, 32);

TFT_eSPI tft;

bool shouldWeFetchTheTemperature = true; // set to false to skip the database fetch
static int iterations = 0;
static String previousObservation = "";
static String previous2Observation = "";

static char updownSymbol = ' ';

void setup() {
  Serial.begin(115200);

  // set up the totally cute OLED display
  tft.init();                 // also switches the backlight on (TFT_BL)
  tft.setRotation(1);         // landscape: 240 wide x 135 tall
  // If colours look wrong (black background shows white), flip this:
  tft.invertDisplay(true);

  tft.fillScreen(TFT_BLACK);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD); // Initialize WiFi connection

  tft.setCursor(1, 1);
  tft.print("Connecting to WiFi");
 Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nConnected, IP: ");
  Serial.println(WiFi.localIP());

    tft.setCursor(1, 1);
    tft.setTextSize(2);
  tft.print("Connected"); 
  
  configTzTime("EST5EDT,M3.2.0,M11.1.0", "pool.ntp.org");  // change the time zone string to yours

  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

}

void fetchTheTemperature() {

  ESP32_MYSQL_DISPLAY3("Connecting to SQL Server @", sqlserverIP, ", Port =", "3306");

  char database[] = "observations";

  // Initiate the query class instance
  ESP32_MySQL_Query query_mem = ESP32_MySQL_Query(&conn);

  // Run the query and check for errors
  if (conn.connect(sqlserverIP, 3306, DB_USER, DB_PASSWORD, database)) {
      ESP32_MYSQL_DISPLAY("Connected to SQL Server");
      tft.fillScreen(TFT_BLACK);
      if (query_mem.execute("select ((9.0/5.0) * value)+32 AS TempF from observations.observation order by id desc LIMIT 1;"))
      {
          ESP32_MYSQL_DISPLAY("Query executed successfully");
          // Get the results  
          query_mem.get_columns();        
          row_values *row = query_mem.get_next_row();
          conn.close();
          if (row != NULL) {
              // The first (and only) column is an integer
              String observation = row->values[0];

              float observation_float = observation.toFloat();              
              observation = String(observation_float, 1);
              Serial.print("Observation: ");
              Serial.println(observation); 
              ESP32_MYSQL_DISPLAY("Observation: " + observation);
              tft.setTextColor(TFT_ORANGE, TFT_BLACK);
              
              Serial.print("Previous Observation: ");
              Serial.println(previousObservation);

              if (previous2Observation != "" ) {
                if (previous2Observation.toFloat() < observation.toFloat()) {
                  updownSymbol = '+';
                } else if (previous2Observation.toFloat() > observation.toFloat()) {
                  updownSymbol = '-';
                } else {
                  updownSymbol = '=';
                }
                
              }
              tft.setFreeFont(&FreeSans18pt7b);
              tft.drawString(observation + "F " + updownSymbol, 125, 42);
              previous2Observation = previousObservation;
              previousObservation = observation;

          } else {
              ESP32_MYSQL_DISPLAY("No rows returned");
              tft.drawString("No rows returned", tft.width() / 2, 10, 2);
          }
      } else {
          ESP32_MYSQL_DISPLAY("Query execution failed");
          tft.drawString("Query execution fail", tft.width() / 2, 10, 2);
      }
  } else {
      ESP32_MYSQL_DISPLAY("Connection to SQL Server failed");
      tft.drawString("SQL Server offline", tft.width() / 2, 80, 2);
  }

}
void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, reconnecting...");
    tft.setCursor(1, 1);
    tft.print("reconnecting to WiFi");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
    }
    Serial.println("\nReconnected to WiFi");
    tft.setCursor(1, 1);
    tft.print("reconnected");
 
  }

  if (shouldWeFetchTheTemperature)
    {fetchTheTemperature();}

    tft.setTextDatum(MC_DATUM);

    tft.setTextPadding(tft.width() - 4);

    // get the current time of day and format it as a string
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    char timeString[9]; // HH:MM:SS
    strftime(timeString, sizeof(timeString), "%H:%M:%S", timeinfo);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setFreeFont(&FreeSans12pt7b);
    tft.drawString(timeString, tft.width() / 2, 105);

    Serial.print("Iterations: ");
    Serial.println(iterations);

    // if iterations is less than 300, then fetch the temperature and reset the iterations counter to 0.
    if (iterations < 300) {
      shouldWeFetchTheTemperature = false;
      iterations = iterations + 1;
    } else {
      shouldWeFetchTheTemperature = true;
      iterations = 0;
    }
    delay(1000); // update every second

}
