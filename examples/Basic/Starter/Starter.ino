#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Device");

void setup() {
  // Simple WiFi manager credentials
  ota.setWiFiManagerCredentials("SmartOTA_Username", "SmartOTA_Advanced");
  ota.begin();
}

void loop() {
  ota.handle();
}

