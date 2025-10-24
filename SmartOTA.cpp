#include "SmartOTA.h"

// Premium Professional Minimalist CSS
const char* CSS_STYLE = R"(
<style>
* {
    margin: 0;
    padding: 0;
    box-sizing: border-box;
}

body {
    font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
    background: #f8fafc;
    color: #1a202c;
    line-height: 1.6;
}

.header {
    background: white;
    border-bottom: 1px solid #e2e8f0;
    padding: 1rem 2rem;
    display: flex;
    justify-content: space-between;
    align-items: center;
}

.logo {
    font-size: 1.5rem;
    font-weight: 700;
    color: #2d3748;
}

.status-badge {
    padding: 0.5rem 1rem;
    border-radius: 20px;
    font-size: 0.875rem;
    font-weight: 500;
}

.status-connected {
    background: #c6f6d5;
    color: #22543d;
}

.status-disconnected {
    background: #fed7d7;
    color: #742a2a;
}

.container {
    max-width: 1200px;
    margin: 0 auto;
    padding: 2rem;
}

.dashboard-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 2rem;
    margin-bottom: 2rem;
}

.card {
    background: white;
    border-radius: 12px;
    padding: 1.5rem;
    box-shadow: 0 1px 3px rgba(0,0,0,0.1);
    border: 1px solid #e2e8f0;
}

.card-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 1rem;
}

.card-title {
    font-size: 1.125rem;
    font-weight: 600;
    color: #2d3748;
}

.wifi-info {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 1rem;
}

.info-item {
    padding: 0.75rem;
    background: #f7fafc;
    border-radius: 8px;
    border: 1px solid #e2e8f0;
}

.info-label {
    font-size: 0.75rem;
    color: #718096;
    text-transform: uppercase;
    font-weight: 500;
    margin-bottom: 0.25rem;
}

.info-value {
    font-size: 0.875rem;
    color: #2d3748;
    font-weight: 500;
}

.form-group {
    margin-bottom: 1rem;
}

.form-label {
    display: block;
    font-size: 0.875rem;
    font-weight: 500;
    color: #374151;
    margin-bottom: 0.5rem;
}

.form-input {
    width: 100%;
    padding: 0.75rem;
    border: 1px solid #d1d5db;
    border-radius: 8px;
    font-size: 0.875rem;
    transition: border-color 0.2s, box-shadow 0.2s;
}

.form-input:focus {
    outline: none;
    border-color: #3b82f6;
    box-shadow: 0 0 0 3px rgba(59, 130, 246, 0.1);
}

.btn {
    display: inline-flex;
    align-items: center;
    padding: 0.75rem 1.5rem;
    border-radius: 8px;
    font-size: 0.875rem;
    font-weight: 500;
    text-decoration: none;
    border: none;
    cursor: pointer;
    transition: all 0.2s;
    margin: 0.25rem;
}

.btn-primary {
    background: #3b82f6;
    color: white;
}

.btn-primary:hover {
    background: #2563eb;
}

.btn-secondary {
    background: #6b7280;
    color: white;
}

.btn-secondary:hover {
    background: #4b5563;
}

.btn-danger {
    background: #ef4444;
    color: white;
}

.btn-danger:hover {
    background: #dc2626;
}

.btn-success {
    background: #10b981;
    color: white;
}

.btn-success:hover {
    background: #059669;
}

.btn-warning {
    background: #f59e0b;
    color: white;
}

.btn-warning:hover {
    background: #d97706;
}

.btn-container {
    display: flex;
    flex-wrap: wrap;
    gap: 0.5rem;
    margin-top: 1.5rem;
}

.section {
    margin-bottom: 2rem;
}

.section-title {
    font-size: 1.25rem;
    font-weight: 600;
    color: #2d3748;
    margin-bottom: 1rem;
    padding-bottom: 0.5rem;
    border-bottom: 2px solid #e2e8f0;
}

.password-grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 1rem;
}

.terminal {
    background: #1a202c;
    color: #e2e8f0;
    padding: 1rem;
    border-radius: 8px;
    font-family: 'Monaco', 'Menlo', monospace;
    font-size: 0.875rem;
    height: 300px;
    overflow-y: auto;
    white-space: pre-wrap;
    display: none;
}

.terminal-controls {
    display: flex;
    gap: 0.5rem;
    margin-bottom: 1rem;
}

@media (max-width: 768px) {
    .dashboard-grid {
        grid-template-columns: 1fr;
    }
    
    .wifi-info {
        grid-template-columns: 1fr;
    }
    
    .password-grid {
        grid-template-columns: 1fr;
    }
    
    .btn-container {
        flex-direction: column;
    }
    
    .btn {
        width: 100%;
        justify-content: center;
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
}

void SmartOTA::begin() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("SmartOTA Library Starting...");
    Serial.println("Device: " + deviceName);
    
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
    String wifiStatus = (WiFi.status() == WL_CONNECTED) ? "Connected" : "Disconnected";
    String wifiSSID = (WiFi.status() == WL_CONNECTED) ? WiFi.SSID() : "Not Connected";
    String wifiIP = (WiFi.status() == WL_CONNECTED) ? WiFi.localIP().toString() : "N/A";
    String wifiRSSI = (WiFi.status() == WL_CONNECTED) ? String(WiFi.RSSI()) + " dBm" : "N/A";
    
    String html = "<!DOCTYPE html>"
                  "<html>"
                  "<head>"
                  "<meta charset=\"UTF-8\">"
                  "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">"
                  "<title>SmartOTA Dashboard - " + deviceName + "</title>"
                  + String(CSS_STYLE) +
                  "</head>"
                  "<body>"
                  "<div class=\"header\">"
                  "<div class=\"logo\">SmartOTA</div>"
                  "<div class=\"status-badge " + (WiFi.status() == WL_CONNECTED ? "status-connected" : "status-disconnected") + "\">"
                  + wifiStatus + "</div>"
                  "</div>"
                  "<div style=\"text-align: center; padding: 10px; background: #f1f5f9; border-bottom: 1px solid #e2e8f0; color: #64748b; font-size: 0.875rem; font-weight: 500;\">"
                  "Developed by Prince Tagadiya | SmartOTA Library v1.0"
                  "</div>"
                  "<div class=\"container\">"
                  "<div class=\"dashboard-grid\">"
                  "<div class=\"card\">"
                  "<div class=\"card-header\">"
                  "<div class=\"card-title\">📡 WiFi Information</div>"
                  "</div>"
                  "<div class=\"wifi-info\">"
                  "<div class=\"info-item\">"
                  "<div class=\"info-label\">SSID</div>"
                  "<div class=\"info-value\">" + wifiSSID + "</div>"
                  "</div>"
                  "<div class=\"info-item\">"
                  "<div class=\"info-label\">IP Address</div>"
                  "<div class=\"info-value\">" + wifiIP + "</div>"
                  "</div>"
                  "<div class=\"info-item\">"
                  "<div class=\"info-label\">Signal Strength</div>"
                  "<div class=\"info-value\">" + wifiRSSI + "</div>"
                  "</div>"
                  "<div class=\"info-item\">"
                  "<div class=\"info-label\">Device</div>"
                  "<div class=\"info-value\">" + deviceName + "</div>"
                  "</div>"
                  "<div class=\"info-item\">"
                  "<div class=\"info-label\">LED Status</div>"
                  "<div class=\"info-value\">" + (WiFi.status() == WL_CONNECTED ? "🟢 Connected (Solid)" : (setupMode ? "🟡 Setup Mode (Slow Blink)" : "🔴 Connecting (Fast Blink)")) + "</div>"
                  "</div>"
                  "</div>"
                  "</div>"
                  "<div class=\"card\">"
                  "<div class=\"card-header\">"
                  "<div class=\"card-title\">⚡ Quick Actions</div>"
                  "</div>"
                  "<div class=\"btn-container\">"
                  "<button class=\"btn btn-success\" onclick=\"openSerialMonitor()\">📺 Serial Monitor</button>"
                  "<button class=\"btn btn-warning\" onclick=\"scanWiFi()\">🔍 Scan Networks</button>"
                  "<button class=\"btn btn-secondary\" onclick=\"testLED()\">💡 Test LED</button>"
                  "<button class=\"btn btn-danger\" onclick=\"disconnectWiFi()\">📡 Disconnect WiFi</button>"
                  "<button class=\"btn btn-danger\" onclick=\"resetDevice()\">🔄 Factory Reset</button>"
                  "</div>"
                  "</div>"
                  "</div>"
                  "<div class=\"section\">"
                  "<div class=\"section-title\">🔧 WiFi Configuration</div>"
                  "<form id=\"wifiForm\">"
                  "<div class=\"card\">"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"ssid\">WiFi Network</label>"
                  "<div style=\"display: flex; gap: 0.5rem;\">"
                  "<input type=\"text\" id=\"ssid\" name=\"ssid\" class=\"form-input\" required placeholder=\"Enter WiFi network name\" style=\"flex: 1;\">"
                  "<button type=\"button\" class=\"btn btn-secondary\" onclick=\"scanWiFi()\">Scan</button>"
                  "</div>"
                  "<select id=\"wifiList\" onchange=\"selectWiFi()\" class=\"form-input\" style=\"margin-top: 0.5rem; display: none;\">"
                  "<option value=\"\">Select from scanned networks...</option>"
                  "</select>"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"password\">WiFi Password</label>"
                  "<input type=\"password\" id=\"password\" name=\"password\" class=\"form-input\" placeholder=\"Enter WiFi password\">"
                  "</div>"
                  "<div class=\"btn-container\">"
                  "<button type=\"submit\" class=\"btn btn-primary\">💾 Save WiFi Settings</button>"
                  "</div>"
                  "</div>"
                  "</form>"
                  "</div>"
                  "<div class=\"section\">"
                  "<div class=\"section-title\">🔐 Password Management</div>"
                  "<form id=\"passwordForm\">"
                  "<div class=\"card\">"
                  "<div class=\"password-grid\">"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"otaPassword\">OTA Password</label>"
                  "<input type=\"password\" id=\"otaPassword\" name=\"otaPassword\" class=\"form-input\" required placeholder=\"Set OTA update password\">"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"deviceName\">Device Name</label>"
                  "<input type=\"text\" id=\"deviceName\" name=\"deviceName\" class=\"form-input\" placeholder=\"Custom device name\">"
                  "</div>"
                  "</div>"
                  "<div class=\"btn-container\">"
                  "<button type=\"submit\" class=\"btn btn-primary\">💾 Save Passwords</button>"
                  "</div>"
                  "</div>"
                  "</form>"
                  "</div>"
                  "<div class=\"section\">"
                  "<div class=\"section-title\">⚙️ Advanced Settings</div>"
                  "<form id=\"advancedForm\">"
                  "<div class=\"card\">"
                  "<div class=\"password-grid\">"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"wifiManagerHostname\">Setup Portal Name</label>"
                  "<input type=\"text\" id=\"wifiManagerHostname\" name=\"wifiManagerHostname\" class=\"form-input\" placeholder=\"Custom setup portal name\">"
                  "</div>"
                  "<div class=\"form-group\">"
                  "<label class=\"form-label\" for=\"wifiManagerPassword\">Setup Portal Password</label>"
                  "<input type=\"password\" id=\"wifiManagerPassword\" name=\"wifiManagerPassword\" class=\"form-input\" placeholder=\"Password for setup portal\">"
                  "</div>"
                  "</div>"
                  "<div class=\"btn-container\">"
                  "<button type=\"submit\" class=\"btn btn-primary\">💾 Save Advanced Settings</button>"
                  "</div>"
                  "</div>"
                  "</form>"
                  "</div>"
                  "<div id=\"terminal\" class=\"terminal\"></div>"
                  "</div>"
                  "<script>"
                  "// Global function definitions"
                  "function showNotification(message, type) {"
                  "const notification = document.createElement('div');"
                  "notification.style.cssText = 'position: fixed; top: 20px; right: 20px; padding: 15px 20px; border-radius: 8px; color: white; font-weight: 500; z-index: 1000; max-width: 400px;';"
                  "notification.style.background = type === 'success' ? '#10b981' : '#ef4444';"
                  "notification.textContent = message;"
                  "document.body.appendChild(notification);"
                  "setTimeout(() => {"
                  "notification.remove();"
                  "}, 5000);"
                  "}"
                  ""
                  "function resetDevice() {"
                  "if (confirm('Are you sure you want to reset all settings? This will erase all saved credentials and reboot the device.')) {"
                  "fetch('/reset', { method: 'POST' })"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "alert('Device reset! Rebooting...');"
                  "setTimeout(() => {"
                  "window.location.reload();"
                  "}, 2000);"
                  "})"
                  ".catch(error => {"
                  "alert('Error resetting device: ' + error);"
                  "});"
                  "}"
                  "}"
                  ""
                  "function scanWiFi() {"
                  "document.getElementById('wifiList').style.display = 'block';"
                  "document.getElementById('wifiList').innerHTML = '<option value=\"\">Scanning networks...</option>';"
                  "fetch('/wifi-scan')"
                  ".then(response => {"
                  "if (!response.ok) {"
                  "throw new Error('Network response was not ok');"
                  "}"
                  "return response.json();"
                  "})"
                  ".then(data => {"
                  "if (data.error) {"
                  "document.getElementById('wifiList').innerHTML = '<option value=\"\">Error: ' + data.error + '</option>';"
                  "return;"
                  "}"
                  "let options = '<option value=\"\">Select from scanned networks...</option>';"
                  "if (data.length === 0) {"
                  "options = '<option value=\"\">No networks found</option>';"
                  "} else {"
                  "data.forEach(network => {"
                  "const encryption = network.encryption > 0 ? '🔒' : '🔓';"
                  "options += '<option value=\"' + network.ssid + '\">' + encryption + ' ' + network.ssid + ' (' + network.rssi + ' dBm)</option>';"
                  "});"
                  "}"
                  "document.getElementById('wifiList').innerHTML = options;"
                  "})"
                  ".catch(error => {"
                  "console.error('WiFi scan error:', error);"
                  "document.getElementById('wifiList').innerHTML = '<option value=\"\">Error scanning networks: ' + error.message + '</option>';"
                  "});"
                  "}"
                  ""
                  "function selectWiFi() {"
                  "const selectedSSID = document.getElementById('wifiList').value;"
                  "if (selectedSSID) {"
                  "document.getElementById('ssid').value = selectedSSID;"
                  "}"
                  "}"
                  ""
                  "function openSerialMonitor() {"
                  "window.open('/serial-monitor', '_blank', 'width=800,height=600');"
                  "}"
                  ""
                  "function testLED() {"
                  "fetch('/test-led')"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "showNotification('💡 LED Test: ' + data, 'success');"
                  "})"
                  ".catch(error => {"
                  "showNotification('❌ LED Test Error: ' + error, 'error');"
                  "});"
                  "}"
                  ""
                  "function disconnectWiFi() {"
                  "if (confirm('Are you sure you want to disconnect from WiFi?\\n\\nThis will start the setup portal.')) {"
                  "const setupPortalName = '" + (wifiManagerHostname.length() > 0 ? wifiManagerHostname : "SmartOTA_Setup_" + deviceName) + "';"
                  "const setupPortalPassword = '" + (wifiManagerPassword.length() > 0 ? wifiManagerPassword : "No password") + "';"
                  "fetch('/disconnect', { method: 'POST' })"
                  ".then(response => response.text())"
                  ".then(data => {"
                  "const message = '📡 WiFi Disconnected!\\n\\n' +"
                  "'✅ Setup Portal Starting...\\n' +"
                  "'📱 Connect to WiFi: ' + setupPortalName + '\\n' +"
                  "'🔐 Password: ' + setupPortalPassword + '\\n' +"
                  "'🌐 Web Interface: http://192.168.4.1\\n\\n' +"
                  "'Don\\'t panic! Your ESP8266 is working fine.\\n' +"
                  "'Just connect to the setup portal to reconfigure WiFi.';"
                  "alert(message);"
                  "setTimeout(() => {"
                  "window.location.href = 'http://192.168.4.1';"
                  "}, 3000);"
                  "})"
                  ".catch(error => {"
                  "alert('Error disconnecting WiFi: ' + error);"
                  "});"
                  "}"
                  "}"
                  ""
                  "// WiFi Configuration Form"
                  "document.getElementById('wifiForm').addEventListener('submit', function(e) {"
                  "e.preventDefault();"
                  "const formData = new FormData(this);"
                  "const data = {"
                  "ssid: formData.get('ssid'),"
                  "password: formData.get('password'),"
                  "otaPassword: '',"
                  "deviceName: '',"
                  "wifiManagerHostname: '',"
                  "wifiManagerPassword: ''"
                  "};"
                  "saveSettings(data, 'WiFi settings');"
                  "});"
                  ""
                  "// Password Management Form"
                  "document.getElementById('passwordForm').addEventListener('submit', function(e) {"
                  "e.preventDefault();"
                  "const formData = new FormData(this);"
                  "const data = {"
                  "ssid: '',"
                  "password: '',"
                  "otaPassword: formData.get('otaPassword'),"
                  "deviceName: formData.get('deviceName'),"
                  "wifiManagerHostname: '',"
                  "wifiManagerPassword: ''"
                  "};"
                  "saveSettings(data, 'Password settings');"
                  "});"
                  ""
                  "// Advanced Settings Form"
                  "document.getElementById('advancedForm').addEventListener('submit', function(e) {"
                  "e.preventDefault();"
                  "const formData = new FormData(this);"
                  "const data = {"
                  "ssid: '',"
                  "password: '',"
                  "otaPassword: '',"
                  "deviceName: '',"
                  "wifiManagerHostname: formData.get('wifiManagerHostname'),"
                  "wifiManagerPassword: formData.get('wifiManagerPassword')"
                  "};"
                  "saveSettings(data, 'Advanced settings');"
                  "});"
                  ""
                  "function saveSettings(data, sectionName) {"
                  "fetch('/save', {"
                  "method: 'POST',"
                  "headers: {"
                  "'Content-Type': 'application/json',"
                  "},"
                  "body: JSON.stringify(data)"
                  "})"
                  ".then(response => response.text())"
                  ".then(response => {"
                  "if (response.includes('success')) {"
                  "showNotification('✅ ' + sectionName + ' saved successfully!', 'success');"
                  "setTimeout(() => {"
                  "window.location.reload();"
                  "}, 2000);"
                  "} else {"
                  "showNotification('❌ Error saving ' + sectionName + ': ' + response, 'error');"
                  "}"
                  "})"
                  ".catch(error => {"
                  "showNotification('❌ Error saving ' + sectionName + ': ' + error, 'error');"
                  "});"
                  "}"
                  ""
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
            digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
            lastBlink = millis();
        }
    } else if (wifiConnected) {
        // Solid LED when WiFi is connected
        digitalWrite(LED_BUILTIN, LOW); // LED ON when connected
    } else {
        // Fast blink when trying to connect
        if (millis() - lastBlink > 100) {
            ledState = !ledState;
            digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);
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
                  "<div class=\"header\">"
                  "<div class=\"title\">📺 Serial Monitor</div>"
                  "<div class=\"status\">Connected</div>"
                  "</div>"
                  "<div style=\"text-align: center; padding: 8px; background: #2d3748; color: #a0aec0; font-size: 0.75rem; font-weight: 500; margin-bottom: 15px; border-radius: 6px;\">"
                  "Developed by Prince Tagadiya | SmartOTA Library v1.0"
                  "</div>"
                  "<div class=\"controls\">"
                  "<button class=\"btn btn-success\" onclick=\"clearTerminal()\">🗑️ Clear</button>"
                  "<button class=\"btn btn-secondary\" onclick=\"location.reload()\">🔄 Refresh</button>"
                  "<button class=\"btn\" onclick=\"window.open('/', '_self')\">🏠 Back to Dashboard</button>"
                  "<button class=\"btn btn-danger\" onclick=\"window.close()\">❌ Close</button>"
                  "</div>"
                  "<div id=\"terminal\">SmartOTA Serial Monitor - Connected\\n"
                  "Real-time serial output from your ESP8266\\n"
                  "Use the controls above to manage the terminal\\n\\n</div>"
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
        digitalWrite(LED_BUILTIN, LOW);  // LED ON
        delay(200);
        digitalWrite(LED_BUILTIN, HIGH); // LED OFF
        delay(200);
    }
    
    // Return LED to normal state
    if (wifiConnected) {
        digitalWrite(LED_BUILTIN, LOW); // Solid when connected
    } else if (setupMode) {
        // Will be handled by blinkLED() in next cycle
    } else {
        // Will be handled by blinkLED() in next cycle
    }
    
    String status = "LED blinked 5 times. Current status: ";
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
