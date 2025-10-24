#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Reset");

void setup() {
  Serial.begin(115200);
  Serial.println("=== SmartOTA Factory Reset Example ===");
  
  // Simple WiFi manager credentials
  ota.setWiFiManagerCredentials("SmartOTA_Username", "SmartOTA_Advanced");
  ota.begin();
  
  Serial.println("Factory Reset Example initialized!");
  Serial.println("This example demonstrates how to reset ESP8266 to factory settings");
  Serial.println("Methods to reset:");
  Serial.println("1. Software: Call ota.reset() in code");
  Serial.println("2. Web Interface: Use reset button on dashboard");
  Serial.println("3. Direct OTA Reset: Call ota.reset() directly");
  
  // Demonstrate direct OTA reset functionality
  Serial.println("Direct OTA Reset functionality available!");
  Serial.println("This example will automatically reset after 30 seconds for demonstration");
}

void loop() {
  ota.handle();
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 10000) {
    Serial.println("Factory Reset Example running...");
    Serial.println("To reset: Use web interface or wait for auto-reset");
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("Web Dashboard: http://" + WiFi.localIP().toString());
    } else {
      Serial.println("Setup Portal: http://192.168.4.1");
    }
    
    lastPrint = millis();
  }
  
  // Direct OTA Reset Example - Auto reset after 30 seconds for demonstration
  static bool resetTriggered = false;
  if (!resetTriggered && millis() > 30000) { // Reset after 30 seconds
    Serial.println("=== DIRECT OTA RESET TRIGGERED ===");
    Serial.println("Resetting device using ota.reset()...");
    Serial.println("This will clear all settings and reboot!");
    resetTriggered = true;
    ota.reset(); // Direct reset function call
  }
  
  // Alternative: Manual reset trigger (uncomment to test immediately)
  /*
  static bool manualReset = false;
  if (!manualReset && millis() > 5000) { // Reset after 5 seconds
    Serial.println("Manual reset triggered...");
    manualReset = true;
    ota.reset();
  }
  */
  
  delay(100);
}

