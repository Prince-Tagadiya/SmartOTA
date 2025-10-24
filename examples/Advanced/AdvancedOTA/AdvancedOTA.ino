#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Advanced");

void setup() {
  Serial.begin(115200);
  Serial.println("=== SmartOTA Advanced Example ===");
  
  // Configure LED status pin (default is GPIO 2 - built-in LED)
  // You can change it to any GPIO pin you want
  ota.setStatusLED(2); // GPIO 2 is the built-in LED on most ESP8266 boards
  
  // Configure WiFi manager with simple credentials
  ota.setWiFiManagerCredentials("SmartOTA_Username", "SmartOTA_Advanced");
  
  // Initialize SmartOTA
  ota.begin();
  
  Serial.println("Advanced SmartOTA initialized!");
  Serial.println("Features available:");
  Serial.println("- WiFi Manager: SmartOTA_Username (Password: SmartOTA_Advanced)");
  Serial.println("- Wireless Serial Monitor");
  Serial.println("- WiFi Network Scanner");
  Serial.println("- Password Management");
  Serial.println("- Factory Reset Options");
}

void loop() {
  // Handle SmartOTA operations
  ota.handle();
  
  // Your main application code
  static unsigned long lastPrint = 0;
  static int counter = 0;
  
  if (millis() - lastPrint > 5000) {
    counter++;
    Serial.println("Advanced SmartOTA running... Counter: " + String(counter));
    
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("WiFi Status: Connected");
      Serial.println("SSID: " + WiFi.SSID());
      Serial.println("IP Address: " + WiFi.localIP().toString());
      Serial.println("Signal Strength: " + String(WiFi.RSSI()) + " dBm");
      Serial.println("Web Dashboard: http://" + WiFi.localIP().toString());
      Serial.println("Serial Monitor: http://" + WiFi.localIP().toString() + "/serial-monitor");
    } else {
      Serial.println("WiFi Status: Disconnected - Setup Portal Active");
      Serial.println("Connect to: SmartOTA_Username");
      Serial.println("Password: SmartOTA_Advanced");
      Serial.println("Web Interface: http://192.168.4.1");
    }
    
    lastPrint = millis();
  }
  
  // Blink LED to show activity
  static unsigned long lastBlink = 0;
  static bool ledState = false;
  
  if (millis() - lastBlink > 1000) {
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
    lastBlink = millis();
  }
  
  delay(10);
}

