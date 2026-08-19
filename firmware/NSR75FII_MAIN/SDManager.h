#pragma once
#include <vector>
#include <Arduino.h>

// === Waypoint Structure ===
struct Waypoint {
    double lat;
    double lon;
};

// === Extern Variables ===
extern std::vector<Waypoint> waypoints;

// === Function Declarations ===
void initSD();
void loadWaypoints(const char* filename);
void listSDCard();