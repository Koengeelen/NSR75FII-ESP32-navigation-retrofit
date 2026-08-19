#pragma once

#include <U8g2lib.h>



U8G2& getDisplay();  // ← Add this

void initDisplay();

void drawNavigationInfo(double currLat, double currLon, double wpLat, double wpLon, double distance, double bearing);
