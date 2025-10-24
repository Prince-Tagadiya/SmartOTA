#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Device");

void setup() {
  // Configure LED status pin (default is GPIO 2 - built-in LED)
  // You can change it to any GPIO pin you want
  ota.setStatusLED(2); // GPIO 2 is the built-in LED on most ESP8266 boards
  
  // Simple WiFi manager credentials
  ota.setWiFiManagerCredentials("SmartOTA_Username", "SmartOTA_Advanced");
  ota.begin();
}

void loop() {
  ota.handle();
}

