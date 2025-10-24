#include "SmartOTA.h"

// Modern Responsive CSS with Gradients and Animations
const char* CSS_STYLE = R"(
<style>
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    min-height: 100vh;
    display: flex;
    align-items: center;
    justify-content: center;
    padding: 20px;
}

.container {
    background: white;
    border-radius: 15px;
    box-shadow: 0 20px 40px rgba(0,0,0,0.1);
    padding: 40px;
    width: 100%;
    max-width: 500px;
    animation: slideUp 0.5s ease-out;
}

@keyframes slideUp {
    from {
        opacity: 0;
        transform: translateY(30px);
    }
    to {
        opacity: 1;
        transform: translateY(0);
    }
}

h1 {
    color: #333;
    text-align: center;
    margin-bottom: 30px;
    font-size: 2em;
    font-weight: 300;
}

.form-group {
    margin-bottom: 20px;
}

label {
    display: block;
    margin-bottom: 8px;
    color: #555;
    font-weight: 500;
}

input[type="text"], input[type="password"] {
    width: 100%;
    padding: 12px 15px;
    border: 2px solid #e1e5e9;
    border-radius: 8px;
    font-size: 16px;
    transition: border-color 0.3s ease;
    background: #f8f9fa;
}

input[type="text"]:focus, input[type="password"]:focus {
    outline: none;
    border-color: #667eea;
    background: white;
}

.btn {
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    color: white;
    border: none;
    padding: 12px 30px;
    border-radius: 8px;
    font-size: 16px;
    font-weight: 500;
    cursor: pointer;
    transition: transform 0.2s ease, box-shadow 0.2s ease;
    margin: 5px;
    min-width: 120px;
}

.btn:hover {
    transform: translateY(-2px);
    box-shadow: 0 5px 15px rgba(102, 126, 234, 0.4);
}

.btn-danger {
    background: linear-gradient(135deg, #ff6b6b 0%, #ee5a52 100%);
}

.btn-danger:hover {
    box-shadow: 0 5px 15px rgba(255, 107, 107, 0.4);
}

.btn-container {
    text-align: center;
    margin-top: 30px;
}

.status {
    padding: 15px;
    border-radius: 8px;
    margin-bottom: 20px;
    text-align: center;
    font-weight: 500;
}

.status.success {
    background: #d4edda;
    color: #155724;
    border: 1px solid #c3e6cb;
}

.status.error {
    background: #f8d7da;
    color: #721c24;
    border: 1px solid #f5c6cb;
}

.status.info {
    background: #d1ecf1;
    color: #0c5460;
    border: 1px solid #bee5eb;
}

.terminal {
    background: #1e1e1e;
    color: #00ff00;
    padding: 15px;
    border-radius: 8px;
    font-family: 'Courier New', monospace;
    font-size: 14px;
    height: 200px;
    overflow-y: auto;
    margin-top: 20px;
    display: none;
}

.watermark {
    text-align: center;
    margin-top: 30px;
    color: #999;
    font-size: 12px;
}

@media (max-width: 600px) {
    .container {
        padding: 20px;
        margin: 10px;
    }
    
    h1 {
        font-size: 1.5em;
    }
    
    .btn {
        width: 100%;
        margin: 5px 0;
    }
}
</style>
)";

SmartOTA::SmartOTA(const char* deviceName, int otaPort) {
    this->deviceName = String(deviceName);
    this->otaPort = otaPort;
    this->setupMode = false;
    this->wifiConnected = false;
    this->server = nullptr;
    this->wifiManagerHostname = "";
    this->wifiManagerPassword = "";
    this->ledPin = 2; // Default to GPIO 2 (built-in LED)
}

void SmartOTA::begin() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("SmartOTA Library Starting...");
    Serial.println("Device: " + deviceName);
    
    // Initialize LED pin
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, HIGH); // Turn off LED initially (HIGH = OFF for most ESP8266 boards)
    
    // Initialize EEPROM
    EEPROM.begin(EEPROM_SIZE);
    
    // Load credentials
    loadCredentials();
    
    // Try to connect to WiFi
    String ssid = "";
    String password = "";
    
    // Read SSID and password from EEPROM
    for (int i = 0; i < 32; i++) {
        char c = EEPROM.read(SSID_ADDR + i);
        if (c != 0) ssid += c;
    }
    
    for (int i = 0; i < 64; i++) {
        char c = EEPROM.read(PASS_ADDR + i);
        if (c != 0) password += c;
    }
    
    if (ssid.length() > 0) {
        Serial.println("Found saved credentials. Connecting to: " + ssid);
        WiFi.begin(ssid.c_str(), password.c_str());
        
        // Wait for connection with timeout
        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            Serial.print(".");
            attempts++;
        }
        
    if (WiFi.status() == WL_CONNECTED) {
        wifiConnected = true;
        Serial.println();
        Serial.println("WiFi connected!");
        Serial.println("IP address: " + WiFi.localIP().toString());
        setupOTA();
        startWebServer(); // Start web server even when connected
        Serial.println("Web interface available at: http://" + WiFi.localIP().toString());
        Serial.println("Serial monitor: http://" + WiFi.localIP().toString() + "/serial-monitor");
    } else {
        Serial.println();
        Serial.println("Failed to connect to WiFi. Starting setup portal...");
        startSetupPortal();
    }
    } else {
        Serial.println("No saved credentials found. Starting setup portal...");
        startSetupPortal();
    }
}

void SmartOTA::handle() {
    // Always handle LED status
    blinkLED();
    
    if (setupMode && server) {
        server->handleClient();
    } else if (wifiConnected) {
        ArduinoOTA.handle();
        if (server) {
            server->handleClient(); // Handle web server even when connected
        }
    }
}

void SmartOTA::reset() {
    resetCredentials();
    Serial.println("Credentials reset. Rebooting...");
    delay(1000);
    ESP.restart();
}

void SmartOTA::disconnectWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("Disconnecting from WiFi...");
        WiFi.disconnect();
        delay(1000);
        Serial.println("Starting setup portal...");
        startSetupPortal();
    } else {
        Serial.println("Not connected to WiFi");
    }
}

void SmartOTA::loadCredentials() {
    // This method is called in begin(), credentials are loaded there
}

void SmartOTA::saveCredentials(const char* ssid, const char* pass, const char* otaPass) {
    // Clear EEPROM
    for (int i = 0; i < EEPROM_SIZE; i++) {
        EEPROM.write(i, 0);
    }
    
    // Save SSID
    for (int i = 0; i < 32 && ssid[i] != 0; i++) {
        EEPROM.write(SSID_ADDR + i, ssid[i]);
    }
    
    // Save password
    for (int i = 0; i < 64 && pass[i] != 0; i++) {
        EEPROM.write(PASS_ADDR + i, pass[i]);
    }
    
    // Save OTA password
    for (int i = 0; i < 32 && otaPass[i] != 0; i++) {
        EEPROM.write(OTA_PASS_ADDR + i, otaPass[i]);
    }
    
    EEPROM.commit();
    Serial.println("Credentials saved to EEPROM");
}

void SmartOTA::resetCredentials() {
    for (int i = 0; i < EEPROM_SIZE; i++) {
        EEPROM.write(i, 0);
    }
    EEPROM.commit();
    Serial.println("Credentials cleared from EEPROM");
}

void SmartOTA::startSetupPortal() {
    setupMode = true;
    Serial.println("Starting setup portal...");
    
    // Create access point with custom or default credentials
    String apName;
    String apPassword = "";
    
    if (wifiManagerHostname.length() > 0) {
        apName = wifiManagerHostname;
    } else {
        apName = "SmartOTA_Setup_" + deviceName;
    }
    
    if (wifiManagerPassword.length() > 0) {
        apPassword = wifiManagerPassword;
    }
    
    WiFi.mode(WIFI_AP);
    if (apPassword.length() > 0) {
        WiFi.softAP(apName.c_str(), apPassword.c_str());
        Serial.println("AP started: " + apName + " (Password protected)");
    } else {
        WiFi.softAP(apName.c_str());
        Serial.println("AP started: " + apName + " (Open network)");
    }
    
    IPAddress apIP = WiFi.softAPIP();
    Serial.println("AP IP: " + apIP.toString());
    
    startWebServer();
}

void SmartOTA::startWebServer() {
    // Start web server
    if (!server) {
        server = new ESP8266WebServer(80);
    }
    
    server->on("/", [this]() { handleRoot(); });
    server->on("/save", HTTP_POST, [this]() { handleSave(); });
    server->on("/reset", HTTP_POST, [this]() { handleReset(); });
    server->on("/disconnect", HTTP_POST, [this]() { disconnectWiFi(); server->send(200, "text/plain", "disconnected"); });
    server->on("/ota-progress", [this]() { handleOTAProgress(); });
    server->on("/serial-monitor", [this]() { handleSerialMonitor(); });
    server->on("/wifi-scan", [this]() { handleWiFiScan(); });
    server->on("/test-led", [this]() { handleTestLED(); });
    server->on("/test", [this]() { server->send(200, "text/plain", "SmartOTA Web Server is working!"); });
    server->begin();
    
    if (setupMode) {
        Serial.println("Web server started on http://192.168.4.1");
    } else {
        Serial.println("Web server started on http://" + WiFi.localIP().toString());
        Serial.println("Serial Monitor: http://" + WiFi.localIP().toString() + "/serial-monitor");
    }
}

void SmartOTA::handleRoot() {
    String html = "<!DOCTYPE html>"
                  "<html>"
                  "<head>"
                  "<meta charset=\"UTF-8\">"
                  "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">"
                  "<title>SmartOTA Setup - " + deviceName + "</title>"
                  + String(CSS_STYLE) +
                  "</head>"
                  "<body>"
                  "<div class=\"container\">"
                  "<h1>🔧 SmartOTA Setup</h1>"
                  "<div class=\"status info\">"
                  "Device: " + deviceName + "<br>"
                  "Connect to WiFi: " + (wifiManagerHostname.length() > 0 ? wifiManagerHostname : "SmartOTA_Setup_" + deviceName) + "<br>"
                  "Status: " + (wifiManagerPassword.length() > 0 ? "Password Protected" : "Open Network") +
                  "</div>"
                  "<form id=\"configForm\">"
                  "<div class=\"form-group\">"
                  "<label for=\"ssid\">WiFi SSID:</label>"
                  "<div style=\"display: flex; gap: 10px;\">"
                  "<input type=\"text\" id=\"ssid\" name=\"ssid\" required placeholder=\"Enter your WiFi network name\" style=\"flex: 1;\">"
                  "<button type=\"button\" class=\"btn\" onclick=\"scanWiFi()\" style=\"min-width: 80px;\">🔍 Scan</button>"
                  "</div>"
                  "<select id=\"wifiList\" onchange=\"selectWiFi()\" style=\"width: 100%; margin-top: 10px; padding: 8px; border: 1px solid #ddd; border-radius: 4px; display: none;\">"
                  "<option value=\"\">Select from scanned networks...</option>"
                  "</select>"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label for=\"password\">WiFi Password:</label>"
                  "<input type=\"password\" id=\"password\" name=\"password\" placeholder=\"Enter your WiFi password\">"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label for=\"otaPassword\">OTA Password:</label>"
                  "<input type=\"password\" id=\"otaPassword\" name=\"otaPassword\" required placeholder=\"Set a password for OTA updates\">"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label for=\"deviceName\">Device Name (Optional):</label>"
                  "<input type=\"text\" id=\"deviceName\" name=\"deviceName\" placeholder=\"Custom device name (default: current name)\">"
                  "</div>"
                  "<hr style=\"margin: 20px 0; border: 1px solid #eee;\">"
                  "<h3 style=\"color: #333; margin-bottom: 15px;\">WiFi Manager Settings (Advanced)</h3>"
                  "<div class=\"form-group\">"
                  "<label for=\"wifiManagerHostname\">WiFi Manager Hostname (Optional):</label>"
                  "<input type=\"text\" id=\"wifiManagerHostname\" name=\"wifiManagerHostname\" placeholder=\"Custom WiFi manager name (default: SmartOTA_Setup_DeviceName)\">"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label for=\"wifiManagerPassword\">WiFi Manager Password (Optional):</label>"
                  "<input type=\"password\" id=\"wifiManagerPassword\" name=\"wifiManagerPassword\" placeholder=\"Password for WiFi manager (leave empty for open network)\">"
                  "</div>"
                  "<div class=\"btn-container\">"
                  "<button type=\"submit\" class=\"btn\">💾 Save & Reboot</button>"
                  "<button type=\"button\" class=\"btn btn-danger\" onclick=\"resetDevice()\">🔄 Reset</button>"
                  "<button type=\"button\" class=\"btn\" onclick=\"openSerialMonitor()\" style=\"background: linear-gradient(135deg, #28a745 0%, #20c997 100%);\">📺 Serial Monitor</button>"
                  "</div>"
                  "</form>"
                  "<div id=\"terminal\" class=\"terminal\"></div>"
                  "<div class=\"watermark\">"
                  "SmartOTA by Prince Tagadiya"
                  "</div>"
                  "</div>"
                  "<script>"
                  "document.getElementById('configForm').addEventListener('submit', function(e) {"
                  "e.preventDefault();"
                  "const formData = new FormData(this);"
                  "const data = {"
                  "ssid: formData.get('ssid'),"
                  "password: formData.get('password'),"
                  "otaPassword: formData.get('otaPassword'),"
                  "deviceName: formData.get('deviceName'),"
                  "wifiManagerHostname: formData.get('wifiManagerHostname'),"
                  "wifiManagerPassword: formData.get('wifiManagerPassword')"
                  "};"
                  "fetch('/save', {"
                  "method: 'POST',"
                  "headers: {"
                  "'Content-Type': 'application/json',"
                  "},"
                  "body: JSON.stringify(data)"
                  "})"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "if (data.includes('success')) {"
                  "document.querySelector('.status').innerHTML = '✅ Saved! Rebooting...';"
                  "document.querySelector('.status').className = 'status success';"
                  "setTimeout(() => {"
                  "window.location.reload();"
                  "}, 3000);"
                  "} else {"
                  "document.querySelector('.status').innerHTML = '❌ Error: ' + data;"
                  "document.querySelector('.status').className = 'status error';"
                  "}"
                  "})"
                  ".catch(error => {"
                  "document.querySelector('.status').innerHTML = '❌ Error: ' + error;"
                  "document.querySelector('.status').className = 'status error';"
                  "});"
                  "});"
                  "function resetDevice() {"
                  "if (confirm('Are you sure you want to reset all settings? This will erase all saved credentials.')) {"
                  "fetch('/reset', { method: 'POST' })"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "alert('Device reset! Rebooting...');"
                  "setTimeout(() => {"
                  "window.location.reload();"
                  "}, 2000);"
                  "});"
                  "}"
                  "}"
                  "function checkOTAProgress() {"
                  "fetch('/ota-progress')"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "if (data && data !== 'null') {"
                  "document.getElementById('terminal').style.display = 'block';"
                  "document.getElementById('terminal').innerHTML = data;"
                  "}"
                  "});"
                  "}"
                  "setInterval(checkOTAProgress, 2000);"
                  "function scanWiFi() {"
                  "document.getElementById('wifiList').style.display = 'block';"
                  "document.getElementById('wifiList').innerHTML = '<option value=\"\">Scanning networks...</option>';"
                  "fetch('/wifi-scan')"
                  ".then(response => response.json())"
                  ".then(data => {"
                  "let options = '<option value=\"\">Select from scanned networks...</option>';"
                  "data.forEach(network => {"
                  "options += '<option value=\"' + network.ssid + '\">' + network.ssid + ' (' + network.rssi + ' dBm)</option>';"
                  "});"
                  "document.getElementById('wifiList').innerHTML = options;"
                  "})"
                  ".catch(error => {"
                  "document.getElementById('wifiList').innerHTML = '<option value=\"\">Error scanning networks</option>';"
                  "});"
                  "}"
                  "function selectWiFi() {"
                  "const selectedSSID = document.getElementById('wifiList').value;"
                  "if (selectedSSID) {"
                  "document.getElementById('ssid').value = selectedSSID;"
                  "}"
                  "}"
                  "function openSerialMonitor() {"
                  "window.open('/serial-monitor', '_blank', 'width=800,height=600');"
                  "}"
                  "</script>"
                  "</body>"
                  "</html>";
    
    server->send(200, "text/html", html);
}

void SmartOTA::handleSave() {
    if (server->hasArg("plain")) {
        String body = server->arg("plain");
        Serial.println("Received data: " + body);
        
        // Parse JSON manually (simple approach)
        String ssid = "";
        String password = "";
        String otaPassword = "";
        String newDeviceName = "";
        String wifiManagerHostname = "";
        String wifiManagerPassword = "";
        
        // Extract values from JSON string with better error handling
        int ssidStart = body.indexOf("\"ssid\":\"");
        if (ssidStart >= 0) {
            ssidStart += 8; // Length of "\"ssid\":\""
            int ssidEnd = body.indexOf("\"", ssidStart);
            if (ssidEnd > ssidStart) {
                ssid = body.substring(ssidStart, ssidEnd);
            }
        }
        
        int passStart = body.indexOf("\"password\":\"");
        if (passStart >= 0) {
            passStart += 12; // Length of "\"password\":\""
            int passEnd = body.indexOf("\"", passStart);
            if (passEnd > passStart) {
                password = body.substring(passStart, passEnd);
            }
        }
        
        int otaStart = body.indexOf("\"otaPassword\":\"");
        if (otaStart >= 0) {
            otaStart += 15; // Length of "\"otaPassword\":\""
            int otaEnd = body.indexOf("\"", otaStart);
            if (otaEnd > otaStart) {
                otaPassword = body.substring(otaStart, otaEnd);
            }
        }
        
        int deviceStart = body.indexOf("\"deviceName\":\"");
        if (deviceStart >= 0) {
            deviceStart += 15; // Length of "\"deviceName\":\""
            int deviceEnd = body.indexOf("\"", deviceStart);
            if (deviceEnd > deviceStart) {
                newDeviceName = body.substring(deviceStart, deviceEnd);
            }
        }
        
        int wifiMgrHostStart = body.indexOf("\"wifiManagerHostname\":\"");
        if (wifiMgrHostStart >= 0) {
            wifiMgrHostStart += 24; // Length of "\"wifiManagerHostname\":\""
            int wifiMgrHostEnd = body.indexOf("\"", wifiMgrHostStart);
            if (wifiMgrHostEnd > wifiMgrHostStart) {
                wifiManagerHostname = body.substring(wifiMgrHostStart, wifiMgrHostEnd);
            }
        }
        
        int wifiMgrPassStart = body.indexOf("\"wifiManagerPassword\":\"");
        if (wifiMgrPassStart >= 0) {
            wifiMgrPassStart += 24; // Length of "\"wifiManagerPassword\":\""
            int wifiMgrPassEnd = body.indexOf("\"", wifiMgrPassStart);
            if (wifiMgrPassEnd > wifiMgrPassStart) {
                wifiManagerPassword = body.substring(wifiMgrPassStart, wifiMgrPassEnd);
            }
        }
        
        Serial.println("Parsed values:");
        Serial.println("SSID: " + ssid);
        Serial.println("Password: " + String(password.length() > 0 ? "[SET]" : "[EMPTY]"));
        Serial.println("OTA Password: " + String(otaPassword.length() > 0 ? "[SET]" : "[EMPTY]"));
        Serial.println("Device Name: " + newDeviceName);
        Serial.println("WiFi Manager Hostname: " + wifiManagerHostname);
        Serial.println("WiFi Manager Password: " + String(wifiManagerPassword.length() > 0 ? "[SET]" : "[EMPTY]"));
        
        if (ssid.length() > 0 && otaPassword.length() > 0) {
            saveCredentials(ssid.c_str(), password.c_str(), otaPassword.c_str());
            
            // Update device name if provided
            if (newDeviceName.length() > 0) {
                deviceName = newDeviceName;
                Serial.println("Device name updated to: " + deviceName);
            }
            
            // Update WiFi manager settings if provided
            if (wifiManagerHostname.length() > 0) {
                this->wifiManagerHostname = wifiManagerHostname;
                Serial.println("WiFi Manager hostname updated to: " + wifiManagerHostname);
            }
            
            if (wifiManagerPassword.length() > 0) {
                this->wifiManagerPassword = wifiManagerPassword;
                Serial.println("WiFi Manager password updated");
            } else if (wifiManagerPassword.length() == 0 && wifiManagerHostname.length() > 0) {
                // Clear password if hostname is set but password is empty
                this->wifiManagerPassword = "";
                Serial.println("WiFi Manager password cleared");
            }
            
            server->send(200, "text/plain", "success");
            Serial.println("Credentials saved successfully");
            delay(500);
            ESP.restart();
        } else {
            Serial.println("Validation failed - missing required fields");
            server->send(400, "text/plain", "Missing required fields: SSID and OTA Password are required");
        }
    } else {
        Serial.println("No data received");
        server->send(400, "text/plain", "No data received");
    }
}

void SmartOTA::handleReset() {
    resetCredentials();
    server->send(200, "text/plain", "reset");
    delay(1000);
    ESP.restart();
}

void SmartOTA::handleOTAProgress() {
    // This would show OTA progress in a real implementation
    // For now, return empty
    server->send(200, "text/plain", "");
}

void SmartOTA::setupOTA() {
    ArduinoOTA.setHostname(deviceName.c_str());
    ArduinoOTA.setPort(otaPort);
    
    // Get OTA password from EEPROM
    String otaPassword = "";
    for (int i = 0; i < 32; i++) {
        char c = EEPROM.read(OTA_PASS_ADDR + i);
        if (c != 0) otaPassword += c;
    }
    
    if (otaPassword.length() > 0) {
        ArduinoOTA.setPassword(otaPassword.c_str());
    }
    
    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
        Serial.println("OTA Update Start: " + type);
    });
    
    ArduinoOTA.onEnd([]() {
        Serial.println("\nUpdate Complete!");
    });
    
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    });
    
    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("Error[%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
        else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });
    
    ArduinoOTA.begin();
    Serial.println("OTA Ready");
    Serial.println("IP address: " + WiFi.localIP().toString());
    Serial.println("OTA Port: " + String(otaPort));
}

void SmartOTA::blinkLED() {
    static unsigned long lastBlink = 0;
    static bool ledState = false;
    static int blinkCount = 0;
    static int maxBlinks = 0;
    
    if (setupMode) {
        // Blink LED while in setup mode (slow blink)
        if (millis() - lastBlink > 500) {
            ledState = !ledState;
            digitalWrite(ledPin, ledState ? LOW : HIGH);
            lastBlink = millis();
        }
    } else if (wifiConnected) {
        // Solid LED when WiFi is connected
        digitalWrite(ledPin, LOW); // LED ON when connected
    } else {
        // Fast blink when trying to connect
        if (millis() - lastBlink > 100) {
            ledState = !ledState;
            digitalWrite(ledPin, ledState ? LOW : HIGH);
            lastBlink = millis();
        }
    }
}

void SmartOTA::setWiFiManagerCredentials(const char* hostname, const char* password) {
    this->wifiManagerHostname = String(hostname);
    this->wifiManagerPassword = String(password);
    Serial.println("WiFi Manager credentials set:");
    Serial.println("Hostname: " + this->wifiManagerHostname);
    Serial.println("Password: " + String(this->wifiManagerPassword.length() > 0 ? "[SET]" : "[EMPTY]"));
}

void SmartOTA::setWiFiManagerHostname(const char* hostname) {
    this->wifiManagerHostname = String(hostname);
    Serial.println("WiFi Manager hostname set to: " + this->wifiManagerHostname);
}

void SmartOTA::setWiFiManagerPassword(const char* password) {
    this->wifiManagerPassword = String(password);
    Serial.println("WiFi Manager password " + String(this->wifiManagerPassword.length() > 0 ? "set" : "cleared"));
}

void SmartOTA::handleWiFiScan() {
    Serial.println("WiFi scan requested");
    
    // Start scan in async mode to avoid blocking
    int n = WiFi.scanNetworks(true);
    
    if (n == WIFI_SCAN_FAILED) {
        Serial.println("WiFi scan failed");
        server->send(500, "application/json", "{\"error\":\"Scan failed\"}");
        return;
    }
    
    // Wait for scan to complete with timeout
    int attempts = 0;
    while (WiFi.scanComplete() == WIFI_SCAN_RUNNING && attempts < 20) {
        delay(100);
        attempts++;
    }
    
    n = WiFi.scanComplete();
    
    if (n == WIFI_SCAN_FAILED) {
        Serial.println("WiFi scan failed");
        server->send(500, "application/json", "{\"error\":\"Scan failed\"}");
        return;
    }
    
    String json = "[";
    
    for (int i = 0; i < n; i++) {
        if (i > 0) json += ",";
        String ssid = WiFi.SSID(i);
        // Escape quotes in SSID
        ssid.replace("\"", "\\\"");
        json += "{\"ssid\":\"" + ssid + "\",\"rssi\":" + String(WiFi.RSSI(i)) + ",\"encryption\":" + String(WiFi.encryptionType(i)) + "}";
    }
    
    json += "]";
    
    server->send(200, "application/json", json);
    Serial.println("WiFi scan completed, found " + String(n) + " networks");
}

void SmartOTA::handleSerialMonitor() {
    String html = "<!DOCTYPE html>"
                  "<html><head>"
                  "<title>SmartOTA Serial Monitor</title>"
                  "<meta charset=\"UTF-8\">"
                  "<style>"
                  "body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; background: #1a202c; color: #e2e8f0; margin: 0; padding: 20px; }"
                  "#terminal { background: #000; padding: 15px; border-radius: 8px; height: 75vh; overflow-y: auto; white-space: pre-wrap; font-family: 'Monaco', 'Menlo', monospace; font-size: 14px; }"
                  ".controls { margin-bottom: 15px; display: flex; gap: 10px; flex-wrap: wrap; }"
                  ".btn { background: #3b82f6; color: #fff; border: none; padding: 10px 20px; cursor: pointer; border-radius: 6px; font-size: 14px; font-weight: 500; transition: background 0.2s; }"
                  ".btn:hover { background: #2563eb; }"
                  ".btn-secondary { background: #6b7280; }"
                  ".btn-secondary:hover { background: #4b5563; }"
                  ".btn-danger { background: #ef4444; }"
                  ".btn-danger:hover { background: #dc2626; }"
                  ".btn-success { background: #10b981; }"
                  ".btn-success:hover { background: #059669; }"
                  ".header { display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px; }"
                  ".title { font-size: 24px; font-weight: 700; color: #f7fafc; }"
                  ".status { background: #10b981; color: #fff; padding: 8px 16px; border-radius: 20px; font-size: 12px; font-weight: 500; }"
                  "</style>"
                  "</head><body>"
                  "<div class=\"controls\">"
                  "<button class=\"btn\" onclick=\"clearTerminal()\">Clear</button>"
                  "<button class=\"btn\" onclick=\"location.reload()\">Refresh</button>"
                  "<button class=\"btn\" onclick=\"window.close()\">Close</button>"
                  "</div>"
                  "<div id=\"terminal\">SmartOTA Serial Monitor - Connected\\n</div>"
                  "<script>"
                  "function clearTerminal() { document.getElementById('terminal').innerHTML = 'Terminal cleared\\n\\n'; }"
                  "function updateTerminal() {"
                  "fetch('/serial-monitor')"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "if (data && data !== 'null') {"
                  "document.getElementById('terminal').innerHTML += data;"
                  "document.getElementById('terminal').scrollTop = document.getElementById('terminal').scrollHeight;"
                  "}"
                  "});"
                  "}"
                  "setInterval(updateTerminal, 1000);"
                  "</script>"
                  "</body></html>";
    
    server->send(200, "text/html", html);
}


void SmartOTA::handleTestLED() {
    Serial.println("LED test requested");
    
    // Test LED by blinking it 5 times
    for (int i = 0; i < 5; i++) {
        digitalWrite(ledPin, LOW);  // LED ON
        delay(200);
        digitalWrite(ledPin, HIGH); // LED OFF
        delay(200);
    }
    
    // Return LED to normal state
    if (wifiConnected) {
        digitalWrite(ledPin, LOW); // Solid when connected
    } else if (setupMode) {
        // Will be handled by blinkLED() in next cycle
    } else {
        // Will be handled by blinkLED() in next cycle
    }
    
    String status = "LED blinked 5 times on GPIO " + String(ledPin) + ". Current status: ";
    if (wifiConnected) {
        status += "Connected (Solid)";
    } else if (setupMode) {
        status += "Setup Mode (Slow Blink)";
    } else {
        status += "Connecting (Fast Blink)";
    }
    
    server->send(200, "text/plain", status);
    Serial.println("LED test completed");
}

void SmartOTA::setLEDPin(int pin) {
    this->ledPin = pin;
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, HIGH); // Turn off LED initially
    Serial.println("LED pin set to GPIO " + String(ledPin));
}

void SmartOTA::setStatusLED(int pin) {
    setLEDPin(pin); // Alias for setLEDPin
}
