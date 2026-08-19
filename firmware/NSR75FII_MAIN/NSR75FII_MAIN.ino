
#include <SD.h>


#include "config.h"
#include "GPSManager.h"
#include "SDManager.h"
#include "Navigation.h"
#include "DisplayManager.h"


void setup() {
  pinMode(IND_LED, OUTPUT);
  Serial.begin(115200);
  initGPS();
  initSD();
  //listSDCard();  // 🔍 Debug
  initDisplay();
  loadWaypoints("/waypoints.csv");

  pinMode(BTN1_PIN, INPUT_PULLUP);
  pinMode(BTN2_PIN, INPUT_PULLUP);
  pinMode(BTN3_PIN, INPUT_PULLUP);

  Serial.print("Waypoints loaded: ");
  Serial.println(waypoints.size());


  showInitializationState();


  Serial.println("Setup complete.");
}

void loop() {
  updateGPS();

  handleWaypointButtons();
  Serial.print("Current Waypoint: ");
  Serial.println(getCurrentWaypoint());

  // ⛔ REMOVE the GPS lock check below:
  /*
  if (!hasSufficientGPSLock()) {
    Serial.println("Waiting for satellite lock...");
    CheckSatellites();
    return;
  }
  */

  processNavigation();

  delay(500); // 500ms updates
}



void showInitializationState() {
  auto& screen = getDisplay();
  const char* brand = "HONDA";

  screen.clearBuffer();
  screen.setFont(u8g2_font_logisoso20_tr);
  int16_t textWidth = screen.getStrWidth(brand);
  screen.drawStr((128 - textWidth) / 2, 42, brand);  // ✅ FIXED
  screen.sendBuffer();
  delay(2000);

  screen.clearBuffer();
  screen.setFont(u8g2_font_6x10_tf);
  screen.drawStr(0, 15, "Initializing SD...");
  screen.sendBuffer();

  if (!SD.begin()) {
    screen.clearBuffer();
    screen.drawStr(0, 15, "SD Init failed.");
    screen.drawStr(0, 30, "Please re-start.");
    screen.sendBuffer();
    while (true);
  }

  screen.clearBuffer();
  screen.drawStr(6, 28, "Initializing SD...");
  //there should be some sort of confirmation here?
  //screen.drawStr(0, 30, "Done.");
  screen.sendBuffer();
  delay(1000);

  screen.clearBuffer();
  screen.drawStr(6, 28, "Calibrating GPS...");
  screen.sendBuffer();

  unsigned long start = millis();
  while (gps.satellites.value() < 4) {
    updateGPS();
    delay(200);
    if (millis() - start > 90000) {
      screen.clearBuffer();
      screen.drawStr(0, 15, "GPS Lock Failed.");
      screen.drawStr(0, 30, "Restart device.");
      screen.sendBuffer();
      while (true);
    }
  }

  screen.clearBuffer();
  screen.drawStr(0, 15, "GPS Locked.");
  screen.sendBuffer();
  delay(1000);
}
