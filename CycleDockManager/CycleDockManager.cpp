#include "CycleDockManager.h"

CycleDockManager::CycleDockManager(
  const char* ssid,
  const char* password,
  const char* apiKey,
  const char* databaseURL,
  const char* statusPath,
  const char* messagePath,
  uint8_t relayPin,
  uint8_t hx711Dout,
  uint8_t hx711Sck,
  float weightThreshold
) :
  _ssid(ssid),
  _password(password),
  _apiKey(apiKey),
  _databaseURL(databaseURL),
  _statusPath(statusPath),
  _messagePath(messagePath),
  _relayPin(relayPin),
  _weightThreshold(weightThreshold)
{
  _scale.begin(hx711Dout, hx711Sck);
}

void CycleDockManager::begin() {
  Serial.begin(115200);
  pinMode(_relayPin, OUTPUT);
  _closeRelay();

  delay(1000);

  if (!_scale.is_ready()) {
    Serial.println("HX711 not found.");
    while (1);
  }

  _scale.set_scale(); // Set your scale factor here if known
  _scale.tare();

  _connectWiFi();
  _setupFirebase();
}

void CycleDockManager::_connectWiFi() {
  WiFi.begin(_ssid, _password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nConnected to WiFi");
}

void CycleDockManager::_setupFirebase() {
  _config.api_key = _apiKey;
  _config.database_url = _databaseURL;
  Firebase.begin(&_config, &_auth);
  Firebase.reconnectWiFi(true);
}

void CycleDockManager::_openRelay() {
  digitalWrite(_relayPin, HIGH);
}

void CycleDockManager::_closeRelay() {
  digitalWrite(_relayPin, LOW);
}

float CycleDockManager::_getWeight() {
  return _scale.get_units(5);
}

void CycleDockManager::handleCycleStatus() {
  if (Firebase.RTDB.getString(&_fbdo, _statusPath)) {
    String status = _fbdo.stringData();
    Serial.println("Firebase status: " + status);

    float initialWeight = _getWeight();
    bool weightPresent = initialWeight > _weightThreshold;

    if (status == "taken" && weightPresent) {
      Serial.println("Weight present. Unlocking...");
      _openRelay();
      delay(5000);
      _closeRelay();

      float afterWeight = _getWeight();
      if (afterWeight < _weightThreshold) {
        Firebase.RTDB.setString(&_fbdo, _messagePath, "Cycle taken successfully");
      } else {
        Firebase.RTDB.setString(&_fbdo, _messagePath, "Time is out");
      }
    } else if (status == "dock" && !weightPresent) {
      Serial.println("Dock empty. Unlocking...");
      _openRelay();
      delay(5000);
      _closeRelay();

      float afterWeight = _getWeight();
      if (afterWeight > _weightThreshold) {
        Firebase.RTDB.setString(&_fbdo, _messagePath, "Docked successfully");
      } else {
        Firebase.RTDB.setString(&_fbdo, _messagePath, "Time is out");
      }
    }
  } else {
    Serial.println("Firebase read failed: " + _fbdo.errorReason());
  }
}
