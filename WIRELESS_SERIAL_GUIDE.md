# SmartOTA Wireless Serial Monitor Guide

## 🚫 **Common Error: "No monitor available for the port protocol network"**

This error occurs when trying to use Arduino IDE's built-in serial monitor with a network port. **The wireless serial monitor works differently!**

## ✅ **How to Use Wireless Serial Monitor**

### **Method 1: Web Browser (Recommended)**

1. **Upload your SmartOTA sketch** to ESP8266
2. **Connect to ESP8266's WiFi** (either setup portal or your configured WiFi)
3. **Open web browser** and go to:
   - Setup mode: `http://192.168.4.1`
   - Connected mode: `http://[ESP_IP_ADDRESS]`
4. **Click "📺 Serial Monitor" button**
5. **New window opens** with wireless serial monitor
6. **See real-time serial output** from your ESP8266

### **Method 2: Direct URL**

If you know the ESP8266's IP address:
- **Setup mode**: `http://192.168.4.1/serial-monitor`
- **Connected mode**: `http://[ESP_IP]/serial-monitor`

## 🔧 **Troubleshooting**

### **If you can't access the web interface:**

1. **Check WiFi connection**:
   - Setup mode: Connect to `SmartOTA_Setup_[DeviceName]`
   - Connected mode: Ensure you're on the same network as ESP8266

2. **Check IP address**:
   - Look at Arduino IDE serial monitor (USB connection) to see the IP
   - Or check your router's device list

3. **Reset if needed**:
   - Hold ESP8266 reset button for 1 second
   - Or use web interface reset button

### **If serial monitor shows no data:**

1. **Make sure your sketch is printing to Serial**:
   ```cpp
   void loop() {
     Serial.println("Hello from ESP8266!");
     delay(1000);
   }
   ```

2. **Check that SmartOTA.handle() is called**:
   ```cpp
   void loop() {
     ota.handle(); // This is required!
     // Your code here
   }
   ```

## 📱 **Features of Wireless Serial Monitor**

- ✅ **Real-time streaming** of Serial.println() output
- ✅ **Terminal-style interface** with monospace font
- ✅ **Auto-scroll** to latest messages
- ✅ **Clear button** to clear the terminal
- ✅ **Refresh button** to reconnect
- ✅ **Works on any device** (phone, tablet, computer)

## 🎯 **Example Usage**

```cpp
#include <SmartOTA.h>
SmartOTA ota("MyESP");

void setup() {
  Serial.begin(115200);
  ota.begin();
  Serial.println("SmartOTA started!");
}

void loop() {
  ota.handle(); // Required for wireless serial monitor
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 2000) {
    Serial.println("Hello from wireless serial monitor!");
    lastPrint = millis();
  }
}
```

## 💡 **Pro Tips**

1. **Use both monitors**: Keep Arduino IDE serial monitor open for initial setup, then switch to wireless
2. **Mobile debugging**: Access serial monitor from your phone while ESP8266 is deployed
3. **Remote monitoring**: Monitor ESP8266 from anywhere on your network
4. **Multiple devices**: Each ESP8266 has its own wireless serial monitor

## 🚀 **Advanced Features**

- **Multiple browser tabs**: Open multiple serial monitor windows
- **Bookmark the URL**: Save the serial monitor URL for quick access
- **Network debugging**: Debug ESP8266 devices that are far from your computer
- **Production monitoring**: Monitor deployed devices without physical access

The wireless serial monitor is perfect for remote debugging and production monitoring! 🎉

