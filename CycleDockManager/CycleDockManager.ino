#include <CycleDockManager.h>

CycleDockManager dock(
  "your_wifi",
  "your_password",
  "your_api_key",
  "https://your-project-id.firebaseio.com/",
  "/cycle_status",
  "/cycle_message",
  25,     // Relay pin
  32,     // HX711 DOUT
  33,     // HX711 SCK
  200.0   // Weight threshold
);

void setup() {
  dock.begin();
}

void loop() {
  dock.handleCycleStatus();
  delay(10000);
}
