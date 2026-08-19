#pragma once
#include <TinyGPSPlus.h>

extern TinyGPSPlus gps;

void initGPS();
void updateGPS();
double getCurrentLatitude();
double getCurrentLongitude();
void CheckSatellites();
bool hasSufficientGPSLock();