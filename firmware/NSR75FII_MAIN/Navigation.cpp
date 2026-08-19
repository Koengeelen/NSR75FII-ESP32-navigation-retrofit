#include "Navigation.h"
#include "GPSManager.h"
#include "SDManager.h"
#include "DisplayManager.h"
#include <TinyGPSPlus.h>
#include "config.h"

int currentWaypoint = 0;
static bool lastBTN1 = HIGH;
static bool lastBTN2 = HIGH;
static bool lastBTN3 = HIGH;

int getCurrentWaypoint() {
  return currentWaypoint;
}

void processNavigation() {

  Serial.println("Starting process navigation");



  if (!gps.location.isValid() || gps.location.age() > 2000 || waypoints.empty()) return;


  Serial.println("Process navigation");

  double currLat = getCurrentLatitude();
  double currLon = getCurrentLongitude();

  Waypoint wp = waypoints[currentWaypoint];

  double distance = TinyGPSPlus::distanceBetween(currLat, currLon, wp.lat, wp.lon);
  double bearing = TinyGPSPlus::courseTo(currLat, currLon, wp.lat, wp.lon);

  Serial.print("Dist: "); Serial.print(distance);
  Serial.print(" m | Bearing: "); Serial.println(bearing);

  drawNavigationInfo(currLat, currLon, wp.lat, wp.lon, distance, bearing);

  if (distance < WAYPOINT_RADIUS_METERS) {
    currentWaypoint++;
    if (currentWaypoint >= waypoints.size()) {
      Serial.println("Destination reached.");
    } else {
      Serial.println("Next waypoint.");
    }
  }
}


void setCurrentWaypoint(int index) {
  if (index >= 0 && index < (int)waypoints.size()) {
    currentWaypoint = index;
    Serial.print("✅ Manually set waypoint to: ");
    Serial.println(currentWaypoint);
  }
}

void handleWaypointButtons() {


  bool btn1 = digitalRead(BTN1_PIN); // Previous
  bool btn2 = digitalRead(BTN2_PIN); // Action (unused)
  bool btn3 = digitalRead(BTN3_PIN); // Next

  bool changed = false;

  // BTN1: Previous
  if (lastBTN1 == HIGH && btn1 == LOW) {
    Serial.println("⬅️ BTN1 pressed");
    if (currentWaypoint > 0) {
      currentWaypoint--;
      changed = true;
    } else {
      Serial.println("⚠️ Already at first waypoint.");
    }
  }

  // BTN3: Next
  if (lastBTN3 == HIGH && btn3 == LOW) {
    Serial.println("➡️ BTN3 pressed");
    if (currentWaypoint + 1 < (int)waypoints.size()) {
      currentWaypoint++;
      changed = true;
    } else {
      Serial.println("⚠️ Already at last waypoint.");
    }
  }

  // BTN2: Action placeholder
  if (lastBTN2 == HIGH && btn2 == LOW) {
    Serial.println("🟢 BTN2 pressed (no action assigned)");
  }

  // Show updated state
  if (changed) {
    Serial.print("📍 Current Waypoint Index: ");
    Serial.print(currentWaypoint);
    Serial.print(" / ");
    Serial.println(waypoints.size() - 1);
  }

  lastBTN1 = btn1;
  lastBTN2 = btn2;
  lastBTN3 = btn3;
}