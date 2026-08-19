#include "SDManager.h"
#include "config.h"
#include <SPI.h>
#include <SD.h>

std::vector<Waypoint> waypoints;

// Define the custom SPI bus
SPIClass customSPI(HSPI);  // VSPI is free on most ESP32s

void initSD() {
  const int maxAttempts = 5;
  bool initialized = false;
  int initDelay = 500; //time delay after spi init in ms

  // Start SPI
  customSPI.begin(SD_SCK_PIN, SD_MISO_PIN, SD_MOSI_PIN, SD_CS_PIN);
  delay(initDelay);

  for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
    Serial.print("Attempting SD card init (try ");
    Serial.print(attempt);
    Serial.println(")...");

    initialized = SD.begin(SD_CS_PIN, customSPI);
    if (initialized) {
      Serial.println("✅ SD card initialized successfully.");
      break;
    }

    Serial.println("⚠️ SD init failed, retrying...");
    SD.end();                  // Close any previous session
    delay(250);                // Wait before retry
    customSPI.end();           // Reset SPI bus
    delay(250);
    customSPI.begin(SD_SCK_PIN, SD_MISO_PIN, SD_MOSI_PIN, SD_CS_PIN); // Re-init SPI
    delay(initDelay);
  }

  if (!initialized) {
    Serial.println("❌ SD card failed to initialize after multiple attempts.");
    while (true);  // Halt program
  }
}


void loadWaypoints(const char* filename) {
  Serial.print("Attempting to open: ");
  Serial.println(filename);
  File file = SD.open(filename);
  if (!file) {
    Serial.println("Failed to open waypoint file.");
    return;
  }

  while (file.available()) {
    String line = file.readStringUntil('\n');
    line.trim();
    if (line.length() < 3) continue;

    int commaIndex = line.indexOf(',');
    if (commaIndex < 0) continue;

    double lat = line.substring(0, commaIndex).toFloat();
    double lon = line.substring(commaIndex + 1).toFloat();

    waypoints.push_back({lat, lon});
  }

  Serial.print("Loaded "); Serial.print(waypoints.size()); Serial.println(" waypoints.");
  file.close();
}

void listSDCard() {
  File root = SD.open("/");
  if (!root) {
    Serial.println("Failed to open root directory");
    return;
  }

  Serial.println("Files on SD card:");
  File file = root.openNextFile();
  while (file) {
    Serial.print(" - ");
    Serial.println(file.name());
    file.close();  // ✅ important
    file = root.openNextFile();
  }

  Serial.println("Finished listing SD files.");
}


