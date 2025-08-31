#ifndef CYCLE_DOCK_MANAGER_H
#define CYCLE_DOCK_MANAGER_H

#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <HX711.h>

class CycleDockManager {
  public:
    CycleDockManager(
      const char* ssid,
      const char* password,
      const char* apiKey,
      const char* databaseURL,
      const char* statusPath,
      const char* messagePath,
      uint8_t relayPin,
      uint8_t hx711Dout,
      uint8_t hx711Sck,
      float weightThreshold = 200.0
    );

    void begin();
    void handleCycleStatus();

  private:
    const char* _ssid;
    const char* _password;
    const char* _apiKey;
    const char* _databaseURL;
    const char* _statusPath;
    const char* _messagePath;

    uint8_t _relayPin;
    float _weightThreshold;

    HX711 _scale;

    FirebaseData _fbdo;
    FirebaseAuth _auth;
    FirebaseConfig _config;

    void _connectWiFi();
    void _setupFirebase();
    void _openRelay();
    void _closeRelay();
    float _getWeight();
};

#endif
