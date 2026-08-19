#include <TinyGPSPlus.h>

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // Adjust if using different UART

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, 18, 17);  // RX=16, TX=17
  Serial.println("GPS Test Starting...");

  delay(2000);
  
  gpsSerial.print("$PMTK220,200*2C\r\n");  // 5Hz update rate (200ms interval)

}

void loop() {

  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);
    Serial.write(c);  // Optional: print raw GPS NMEA sentences
  }  

  if (gps.location.isValid()) {
    Serial.println(" ");
    Serial.println(" ");

    Serial.print("Lat: ");
    Serial.println(gps.location.lat(), 6);
    Serial.print("Lng: ");
    Serial.println(gps.location.lng(), 6);
    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());
    Serial.print("HDOP: ");
    Serial.println(gps.hdop.hdop());

  } else {
    Serial.println("Waiting for GPS fix...");
  }

  delay(1000);
}
