#include "GPSManager.h"
#include "config.h"

HardwareSerial gpsSerial(2);
TinyGPSPlus gps;

void initGPS() {
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
}

void CheckSatellites(){
  Serial.print("Satellites: ");
  Serial.println(gps.satellites.value());

  Serial.print("HDOP: ");
  Serial.println(gps.hdop.hdop());
}


bool hasSufficientGPSLock() {
  return gps.satellites.isValid() && gps.satellites.value() > 3;
}

void updateGPS() {
  unsigned long start = millis();
  while (millis() - start < 100) {  // read GPS for ~100ms
    while (gpsSerial.available()) {
      gps.encode(gpsSerial.read());
    }
  }

  while (gpsSerial.available()) {
  char c = gpsSerial.read();
  Serial.write(c); // This prints raw NMEA to Serial Monitor
  gps.encode(c);

  }
}

double getCurrentLatitude() {
  return gps.location.isValid() ? gps.location.lat() : 0.0;
}

double getCurrentLongitude() {
  return gps.location.isValid() ? gps.location.lng() : 0.0;
}
