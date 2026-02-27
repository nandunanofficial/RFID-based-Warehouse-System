# Required Libraries

This document lists all the required Arduino libraries for the Warehouse IoT Security System.

## Installation Instructions

1. Open Arduino IDE
2. Go to **Sketch** → **Include Library** → **Manage Libraries...**
3. Search for each library below and click **Install**

## Required Libraries

### 1. Firebase ESP Client
- **Library Name**: Firebase ESP Client
- **Author**: Mobizt
- **Version**: Latest stable version
- **Purpose**: Firebase Realtime Database integration
- **Install Command**: `FirebaseESP32`

### 2. MFRC522
- **Library Name**: MFRC522
- **Author**: GithubCommunity
- **Version**: Latest stable version
- **Purpose**: RFID reader communication
- **Install Command**: `MFRC522`

### 3. ESP32Servo
- **Library Name**: ESP32Servo
- **Author**: Kevin Harrington
- **Version**: Latest stable version
- **Purpose**: Servo motor control for ESP32
- **Install Command**: `ESP32Servo`

### 4. DHT sensor library
- **Library Name**: DHT sensor library
- **Author**: Adafruit
- **Version**: Latest stable version
- **Purpose**: DHT11 temperature and humidity sensor
- **Install Command**: `DHT sensor library`

### 5. Adafruit Unified Sensor
- **Library Name**: Adafruit Unified Sensor
- **Author**: Adafruit
- **Version**: Latest stable version
- **Purpose**: Dependency for DHT sensor library
- **Install Command**: `Adafruit Unified Sensor`

## Built-in Libraries (No installation needed)

- **WiFi.h** - WiFi connectivity (built-in with ESP32 core)
- **SPI.h** - SPI communication (built-in)
- **Firebase_ESP_Client.h** - Main Firebase client (installed with Firebase ESP Client)

## ESP32 Board Support

If you haven't added ESP32 board support to Arduino IDE:

1. **File** → **Preferences**
2. Add this URL to "Additional Board Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. **Tools** → **Board** → **Boards Manager...**
4. Search for "ESP32" and install "ESP32 by Espressif Systems"

## Verification

After installation, verify all libraries by:
1. Opening the `Warehouse_Test.ino` sketch
2. Click **Sketch** → **Verify/Compile**
3. Ensure no compilation errors related to missing libraries

## Library Versions (as of project creation)

- Firebase ESP Client: v4.3.8+
- MFRC522: v1.4.10+
- ESP32Servo: v1.1.1+
- DHT sensor library: v1.4.4+
- Adafruit Unified Sensor: v1.1.9+

## Troubleshooting Library Issues

### Common Problems:

1. **Compilation Errors**: Ensure all libraries are installed and up to date
2. **Conflicting Libraries**: Remove duplicate or older versions
3. **ESP32 Core Issues**: Update ESP32 board package to latest version
4. **Firebase Connection**: Verify Firebase library version compatibility

### Solutions:

```bash
# In Arduino IDE Library Manager, you can also:
# 1. Remove old versions
# 2. Install latest versions
# 3. Restart Arduino IDE
```

## Alternative Installation (Manual)

If Library Manager fails, you can install manually:

1. Download library ZIP files from GitHub
2. **Sketch** → **Include Library** → **Add .ZIP Library...**
3. Select downloaded ZIP files

## Library Documentation Links

- [Firebase ESP Client Documentation](https://github.com/mobizt/Firebase-ESP-Client)
- [MFRC522 Library](https://github.com/miguelbalboa/rfid)
- [ESP32Servo Library](https://github.com/RoboticsBrno/ESP32Servo)
- [DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)
- [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor)
