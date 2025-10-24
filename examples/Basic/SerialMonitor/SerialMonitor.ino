#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Serial");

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
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 3000) {
    Serial.println("Hello from SmartOTA! Time: " + String(millis()));
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi Connected: " + WiFi.SSID());
      Serial.println("IP: " + WiFi.localIP().toString());
    } else {
      Serial.println("WiFi Disconnected - Setup Portal Active");
    }
    lastPrint = millis();
  }
}

