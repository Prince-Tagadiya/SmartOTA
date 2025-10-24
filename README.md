# 🔥 SmartOTA Library

<div align="center">

![SmartOTA Logo](https://img.shields.io/badge/SmartOTA-v1.0-blue?style=for-the-badge&logo=arduino)
![ESP8266](https://img.shields.io/badge/ESP8266-Compatible-green?style=for-the-badge&logo=espressif)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Arduino-orange?style=for-the-badge&logo=arduino)

**Professional WiFi Management & OTA Updates for ESP8266**

*Developed by [Prince Tagadiya](https://github.com/princetagadiya11)*

[![GitHub stars](https://img.shields.io/github/stars/princetagadiya11/SmartOTA?style=social)](https://github.com/princetagadiya11/SmartOTA)
[![GitHub forks](https://img.shields.io/github/forks/princetagadiya11/SmartOTA?style=social)](https://github.com/princetagadiya11/SmartOTA)
[![GitHub issues](https://img.shields.io/github/issues/princetagadiya11/SmartOTA)](https://github.com/princetagadiya11/SmartOTA/issues)

</div>

---

## 📋 Table of Contents

- [🌟 Features](#-features)
- [🚀 Quick Start](#-quick-start)
- [📖 Documentation](#-documentation)
- [💡 Examples](#-examples)
- [🔧 API Reference](#-api-reference)
- [🎨 Web Dashboard](#-web-dashboard)
- [📱 WiFi Manager](#-wifi-manager)
- [🔒 Security](#-security)
- [🛠️ Installation](#️-installation)
- [📝 License](#-license)
- [🤝 Contributing](#-contributing)
- [📞 Support](#-support)

---

## 🌟 Features

### 🎯 **Core Functionality**
- ✅ **Smart WiFi Management** - Automatic WiFi configuration and reconnection
- ✅ **Professional Web Dashboard** - Beautiful, responsive web interface
- ✅ **OTA Updates** - Over-the-air firmware updates with progress tracking
- ✅ **Serial Monitor** - Wireless serial communication
- ✅ **WiFi Scanner** - Built-in network discovery
- ✅ **Factory Reset** - Multiple reset methods with confirmation
- ✅ **LED Status Indicators** - Visual connection status feedback
- ✅ **Password Management** - Secure credential storage

### 🎨 **Web Dashboard Features**
- 📱 **Responsive Design** - Works on desktop, tablet, and mobile
- 🔍 **WiFi Network Scanner** - Real-time network discovery with encryption status
- 📺 **Serial Monitor** - Live serial output in web browser
- 💡 **LED Control** - Test and monitor LED status
- 🔄 **Factory Reset** - Web-based device reset
- 📊 **Connection Status** - Real-time WiFi information display
- 🎯 **Quick Actions** - One-click access to all features

### 🔒 **Security Features**
- 🔐 **Password Protection** - Secure OTA updates
- 🛡️ **Credential Encryption** - Safe storage of WiFi credentials
- 🔑 **Custom Setup Portal** - Configurable access point credentials
- 🚫 **No Hardcoded Passwords** - All credentials user-configurable

---

## 🚀 Quick Start

### 1. **Installation**

#### **Arduino IDE Library Manager**
```
Tools → Manage Libraries → Search "SmartOTA" → Install
```

#### **Manual Installation**
1. Download the latest release
2. Extract to your Arduino libraries folder
3. Restart Arduino IDE

### 2. **Basic Usage**

```cpp
#include <SmartOTA.h>

SmartOTA ota("MyDevice");

void setup() {
  ota.setWiFiManagerCredentials("SmartOTA_Username", "SmartOTA_Advanced");
  ota.begin();
}

void loop() {
  ota.handle();
}
```

### 3. **First Run**
1. Upload the code to your ESP8266
2. Connect to WiFi network: `SmartOTA_Username`
3. Password: `SmartOTA_Advanced`
4. Open web browser: `http://192.168.4.1`
5. Configure your WiFi settings
6. Set OTA password
7. Save and reboot

---

## 📖 Documentation

### 🎯 **Getting Started**

#### **Basic Example**
```cpp
#include <SmartOTA.h>

SmartOTA ota("MyESP8266");

void setup() {
  // Configure setup portal credentials
  ota.setWiFiManagerCredentials("MyESP_Setup", "password123");
  
  // Initialize SmartOTA
  ota.begin();
}

void loop() {
  // Handle all SmartOTA operations
  ota.handle();
  
  // Your application code here
}
```

#### **Advanced Configuration**
```cpp
#include <SmartOTA.h>

SmartOTA ota("IndustrialDevice");

void setup() {
  Serial.begin(115200);
  
  // Custom setup portal credentials
  ota.setWiFiManagerCredentials("IndustrialESP_Setup", "secure123");
  
  // Initialize with custom settings
  ota.begin();
  
  Serial.println("SmartOTA initialized!");
  Serial.println("Setup Portal: IndustrialESP_Setup");
  Serial.println("Password: secure123");
}

void loop() {
  ota.handle();
  
  // Your main application logic
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    Serial.println("Device running...");
    lastPrint = millis();
  }
}
```

---

## 💡 Examples

### 📁 **Example Structure**
```
examples/
├── Basic/
│   ├── Starter/           # Basic implementation
│   └── SerialMonitor/     # Serial communication example
├── Advanced/
│   └── AdvancedOTA/       # Full-featured example
└── Utilities/
    └── FactoryReset/      # Reset functionality demo
```

### 🎯 **Starter Example**
```cpp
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
```

### 🔧 **Advanced Example**
```cpp
#include <SmartOTA.h>

SmartOTA ota("SmartOTA_Advanced");

void setup() {
  Serial.begin(115200);
  Serial.println("=== SmartOTA Advanced Example ===");
  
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
```

---

## 🔧 API Reference

### 🎯 **Constructor**
```cpp
SmartOTA(const char* deviceName, int otaPort = 8266)
```
- `deviceName`: Name for your device (appears in web dashboard)
- `otaPort`: Port for OTA updates (default: 8266)

### 🚀 **Core Methods**

#### **begin()**
```cpp
void begin()
```
Initializes SmartOTA, attempts WiFi connection, starts setup portal if needed.

#### **handle()**
```cpp
void handle()
```
Must be called in loop(). Handles all SmartOTA operations.

#### **reset()**
```cpp
void reset()
```
Resets all settings and reboots device.

#### **disconnectWiFi()**
```cpp
void disconnectWiFi()
```
Disconnects from WiFi and starts setup portal.

### 🔧 **Configuration Methods**

#### **setWiFiManagerCredentials()**
```cpp
void setWiFiManagerCredentials(const char* hostname, const char* password)
```
- `hostname`: Name for setup portal WiFi network
- `password`: Password for setup portal (empty string for open network)

#### **setWiFiManagerHostname()**
```cpp
void setWiFiManagerHostname(const char* hostname)
```
Sets only the setup portal hostname.

#### **setWiFiManagerPassword()**
```cpp
void setWiFiManagerPassword(const char* password)
```
Sets only the setup portal password.

---

## 🎨 Web Dashboard

### 🌐 **Access Methods**
- **Connected**: `http://[ESP8266_IP]`
- **Setup Portal**: `http://192.168.4.1`

### 📱 **Dashboard Features**

#### **📊 WiFi Information Panel**
- Current SSID and connection status
- IP address and signal strength
- Device name and LED status
- Real-time connection monitoring

#### **⚡ Quick Actions**
- **📺 Serial Monitor**: Live serial output in web browser
- **🔍 Scan Networks**: Discover available WiFi networks
- **💡 Test LED**: Test LED functionality with visual feedback
- **📡 Disconnect WiFi**: Start setup portal
- **🔄 Factory Reset**: Reset all settings

#### **🔧 WiFi Configuration**
- Manual SSID and password entry
- Network scanner with encryption indicators
- Real-time network discovery
- Secure credential storage

#### **🔐 Password Management**
- OTA update password configuration
- Device name customization
- Secure credential management

#### **⚙️ Advanced Settings**
- Setup portal name configuration
- Setup portal password settings
- Custom access point credentials

---

## 📱 WiFi Manager

### 🎯 **Setup Portal Features**
- **Automatic Detection**: Starts when WiFi connection fails
- **Custom Credentials**: Configurable network name and password
- **Web Interface**: Easy configuration through browser
- **Network Scanner**: Built-in WiFi network discovery
- **Secure Storage**: Encrypted credential storage

### 🔧 **Configuration Process**
1. **First Boot**: Device starts setup portal
2. **Connect**: Join the setup portal WiFi network
3. **Configure**: Open web browser to configure settings
4. **Save**: Device saves credentials and reboots
5. **Connected**: Device connects to your WiFi network

### 📊 **LED Status Indicators**
- **🟢 Solid**: WiFi connected successfully
- **🟡 Slow Blink**: Setup portal active
- **🔴 Fast Blink**: Attempting to connect

---

## 🔒 Security

### 🛡️ **Security Features**
- **Password Protection**: Secure OTA updates
- **Credential Encryption**: Safe storage of WiFi passwords
- **Custom Setup Portal**: Configurable access point credentials
- **No Hardcoded Passwords**: All credentials user-configurable
- **Secure Web Interface**: HTTPS-ready dashboard

### 🔐 **Best Practices**
1. **Use Strong Passwords**: Set secure OTA and setup portal passwords
2. **Regular Updates**: Keep firmware updated via OTA
3. **Network Security**: Use WPA2/WPA3 for WiFi networks
4. **Access Control**: Limit dashboard access to trusted networks

---

## 🛠️ Installation

### 📦 **Arduino IDE Library Manager**
1. Open Arduino IDE
2. Go to `Tools → Manage Libraries`
3. Search for "SmartOTA"
4. Click Install

### 📁 **Manual Installation**
1. Download the latest release from GitHub
2. Extract to your Arduino libraries folder:
   - **Windows**: `Documents\Arduino\libraries\`
   - **Mac**: `~/Documents/Arduino/libraries/`
   - **Linux**: `~/Arduino/libraries/`
3. Restart Arduino IDE

### 🔧 **Dependencies**
- **ESP8266 Core**: Arduino ESP8266 Core
- **ArduinoOTA**: Built-in OTA library
- **ESP8266WiFi**: WiFi functionality
- **ESP8266WebServer**: Web server functionality
- **EEPROM**: Credential storage

---

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2024 Prince Tagadiya

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 🤝 Contributing

We welcome contributions! Please see our [Contributing Guidelines](CONTRIBUTING.md) for details.

### 🎯 **How to Contribute**
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### 🐛 **Bug Reports**
Please use the [GitHub Issues](https://github.com/princetagadiya11/SmartOTA/issues) to report bugs.

### 💡 **Feature Requests**
We welcome feature requests! Please open an issue with the "enhancement" label.

---

## 📞 Support

### 🆘 **Getting Help**
- **GitHub Issues**: [Open an issue](https://github.com/princetagadiya11/SmartOTA/issues)
- **Discussions**: [GitHub Discussions](https://github.com/princetagadiya11/SmartOTA/discussions)
- **Email**: princetagadiya11@gmail.com

### 📚 **Documentation**
- **Wiki**: [SmartOTA Wiki](https://github.com/princetagadiya11/SmartOTA/wiki)
- **Examples**: Check the `examples/` folder
- **API Reference**: See the [API Reference](#-api-reference) section

### 🏆 **Show Your Support**
- ⭐ Star this repository
- 🍴 Fork the project
- 📢 Share with others
- 🐛 Report bugs
- 💡 Suggest features

---

<div align="center">

**Made with ❤️ by [Prince Tagadiya](https://github.com/princetagadiya11)**

[![GitHub](https://img.shields.io/badge/GitHub-princetagadiya11-black?style=for-the-badge&logo=github)](https://github.com/princetagadiya11)
[![Email](https://img.shields.io/badge/Email-princetagadiya11@gmail.com-red?style=for-the-badge&logo=gmail)](mailto:princetagadiya11@gmail.com)

*If you find this project helpful, please give it a ⭐ star!*

</div>