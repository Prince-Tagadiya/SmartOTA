#ifndef SmartOTA_h
#define SmartOTA_h

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoOTA.h>
#include <EEPROM.h>

class SmartOTA {
private:
    String deviceName;
    int otaPort;
    bool setupMode;
    bool wifiConnected;
    ESP8266WebServer* server;
    String wifiManagerHostname;
    String wifiManagerPassword;
    int ledPin;
    
    // EEPROM addresses
    static const int EEPROM_SIZE = 256; // Increased for WiFi manager settings
    static const int SSID_ADDR = 0;
    static const int PASS_ADDR = 32;
    static const int OTA_PASS_ADDR = 96;
    static const int WIFI_MGR_HOSTNAME_ADDR = 128;
    static const int WIFI_MGR_PASS_ADDR = 160;
    
    // Internal methods
    void loadCredentials();
    void saveCredentials(const char* ssid, const char* pass, const char* otaPass);
    void resetCredentials();
    void startSetupPortal();
    void startWebServer();
    void handleRoot();
    void handleSave();
    void handleReset();
    void handleOTAProgress();
    void handleWiFiScan();
    void handleSerialMonitor();
    void handleTestLED();
    void setupOTA();
    void blinkLED();
    
public:
    SmartOTA(const char* deviceName, int otaPort = 8266);
    void begin();
    void handle();
    void reset();
    void disconnectWiFi();
    void setWiFiManagerCredentials(const char* hostname, const char* password);
    void setWiFiManagerHostname(const char* hostname);
    void setWiFiManagerPassword(const char* password);
    void setLEDPin(int pin);
    void setStatusLED(int pin);
};

#endif
