#include "DisplayManager.h"
#include "globals.h"
#include "config.h"
#include <U8g2lib.h>
#include <Wire.h>

U8G2_SH1107_64X128_F_HW_I2C u8g2(U8G2_R1, /* cs=*/ 9, /* dc=*/ 8, /* reset=*/ U8X8_PIN_NONE);

void initDisplay() {
  //Wire.begin(8, 9);         // Add SDA/SCL pins here if needed
  u8g2.begin();
  u8g2.setFont(u8g2_font_5x8_tr);
  Serial.println("Display initiated");
}

void drawNavigationInfo(double currLat, double currLon, double wpLat, double wpLon, double distance, double bearing) {
  u8g2.clearBuffer();

  // Current Position
  u8g2.setCursor(0, 10);
  u8g2.print("LAT: "); u8g2.print(currLat, 6);

  u8g2.setCursor(0, 20);
  u8g2.print("LON: "); u8g2.print(currLon, 6);

  // Next Waypoint
  u8g2.setCursor(0, 30);
  u8g2.print("WP LAT: "); u8g2.print(wpLat, 6);

  u8g2.setCursor(0, 40);
  u8g2.print("WP LON: "); u8g2.print(wpLon, 6);

  // Navigation Info
  u8g2.setCursor(0, 50);
  u8g2.print("Dist: "); u8g2.print(distance/1000, 1); u8g2.print("km");

  u8g2.setCursor(0, 60);
  u8g2.print("Angle: "); u8g2.print(bearing, 1); u8g2.print((char)176);  // Degree symbol

  u8g2.sendBuffer();
}

U8G2& getDisplay() {
  return u8g2;
}