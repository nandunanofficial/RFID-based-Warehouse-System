# Warehouse IoT Security System

An intelligent warehouse security and monitoring system built with ESP32, featuring RFID-based access control, environmental monitoring, and real-time data logging to Firebase.

## 🚀 Features

- **Dual Warehouse Monitoring**: Manages two separate warehouses independently
- **RFID Access Control**: Secure entry system with authorized card detection
- **Environmental Monitoring**: Real-time temperature and humidity tracking
- **Automated Alerts**: Buzzer notifications for unauthorized access and environmental hazards
- **Cloud Integration**: Firebase real-time database for live status and access logs
- **Remote Door Control**: Servo-operated doors with automatic closing

## 🛠️ Hardware Components

### Main Controller
- ESP32 Development Board

### Sensors & Modules
- 2x DHT11 Temperature & Humidity Sensors
- 2x MFRC522 RFID Readers
- 2x SG90 Servo Motors
- 1x Buzzer (5V)
- RFID Cards/Tags

### Pin Configuration

| Component | ESP32 Pin | Description |
|-----------|-----------|-------------|
| DHT11 Sensor 1 | GPIO 32 | Temperature/Humidity Warehouse 1 |
| DHT11 Sensor 2 | GPIO 33 | Temperature/Humidity Warehouse 2 |
| Servo Motor 1 | GPIO 12 | Door Control Warehouse 1 |
| Servo Motor 2 | GPIO 13 | Door Control Warehouse 2 |
| RFID Reader 1 SS | GPIO 5 | SPI Slave Select |
| RFID Reader 1 RST | GPIO 21 | Reset Pin |
| RFID Reader 2 SS | GPIO 27 | SPI Slave Select |
| RFID Reader 2 RST | GPIO 22 | Reset Pin |
| Buzzer | GPIO 26 | Alert System |

## 📦 Software Dependencies

Install the following Arduino libraries:

1. **WiFi** (Built-in)
2. **Firebase ESP Client** by Mobizt
3. **SPI** (Built-in)
4. **MFRC522** by GithubCommunity
5. **ESP32Servo** by Kevin Harrington
6. **DHT sensor library** by Adafruit

```bash
# Install via Arduino Library Manager:
# Sketch > Include Library > Manage Libraries...
# Search and install each library mentioned above
```

## ⚙️ Configuration

### WiFi Settings
Update your WiFi credentials in the code:
```cpp
#define WIFI_SSID "Your_WiFi_Name"
#define WIFI_PASSWORD "Your_WiFi_Password"
```

### Firebase Configuration
1. Create a Firebase project at [Firebase Console](https://console.firebase.google.com/)
2. Enable Real-time Database
3. Get your API Key and Database URL
4. Update the configuration:
```cpp
#define API_KEY "Your_Firebase_API_Key"
#define DATABASE_URL "Your_Firebase_Database_URL"
```

### RFID Cards
Add your authorized RFID card UIDs:
```cpp
String knownUID1 = "14 0D C9 01";  // Warehouse 1 authorized card
String knownUID2 = "AB B5 38 03";  // Warehouse 2 authorized card
```

### Environmental Thresholds
Adjust temperature and humidity limits:
```cpp
#define TEMP_LIMIT 30.0   // Temperature alert threshold (°C)
#define HUM_LIMIT 95.0    // Humidity alert threshold (%)
```

## 🔧 Installation & Setup

1. **Hardware Setup**
   - Connect all components according to the pin configuration
   - Ensure proper power supply (5V for most components)
   - Verify wiring connections

2. **Software Setup**
   - Install Arduino IDE
   - Add ESP32 board support
   - Install required libraries
   - Configure WiFi and Firebase settings

3. **Upload Code**
   - Connect ESP32 to your computer
   - Select correct board and port
   - Upload the `Warehouse_Test.ino` sketch

4. **Testing**
   - Open Serial Monitor (115200 baud rate)
   - Verify WiFi connection
   - Test RFID cards
   - Check sensor readings
   - Verify Firebase data logging

## 📊 Firebase Database Structure

```
warehouse1/
├── status/
│   ├── temperature: number
│   └── humidity: number
└── logs/
    ├── timestamp: string
    ├── card_uid: string
    ├── status: string
    ├── temperature: number
    └── humidity: number

warehouse2/
├── status/
│   ├── temperature: number
│   └── humidity: number
└── logs/
    ├── timestamp: string
    ├── card_uid: string
    ├── status: string
    ├── temperature: number
    └── humidity: number
```

## 🚨 System Operation

### Normal Operation
- System continuously monitors temperature and humidity
- Environmental status updates every 5 seconds to Firebase
- RFID readers scan for authorized cards continuously

### Access Control
1. Present authorized RFID card to reader
2. System validates card UID
3. If authorized: Door opens for 2 seconds, then closes
4. If unauthorized: Buzzer sounds for 2 seconds
5. All access attempts are logged to Firebase

### Environmental Alerts
- Temperature or humidity exceeds limits → Continuous buzzer alert
- Alert persists until conditions return to normal range
- Real-time status available in Firebase

## 📈 Monitoring & Logs

- **Live Status**: Firebase real-time database shows current environmental conditions
- **Access Logs**: Complete history of all access attempts with timestamps
- **Environmental History**: Track temperature and humidity trends over time
- **Local Logs**: Excel file (`warehouse_logs.xlsx`) for offline analysis

## 🔒 Security Features

- Anonymous Firebase authentication
- Encrypted data transmission
- Access control with authorized RFID cards only
- Real-time monitoring and alerting
- Audit trail for all access attempts

## 🛠️ Troubleshooting

### Common Issues

1. **WiFi Connection Failed**
   - Check SSID and password
   - Verify network availability
   - Restart ESP32

2. **Firebase Connection Issues**
   - Verify API key and database URL
   - Check Firebase project settings
   - Ensure internet connectivity

3. **RFID Not Working**
   - Check SPI connections
   - Verify power supply to RFID module
   - Ensure proper card positioning

4. **Sensor Reading Issues**
   - Check DHT sensor connections
   - Verify 3.3V/5V power supply
   - Replace faulty sensors

5. **Servo Not Moving**
   - Check servo power supply
   - Verify PWM pin connections
   - Ensure servo is not mechanically blocked

## 📝 Project Structure

```
Warehouse_IoT_Project/
├── Warehouse_Test/
│   └── Warehouse_Test.ino    # Main Arduino sketch
├── Warehouse_DFD.png          # Data Flow Diagram
├── warehouse_logs.xlsx        # Local log file
├── README.md                  # This file
├── .gitignore                 # Git ignore file
└── LICENSE                    # MIT License
```

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👨‍💻 Authors

**Nanda Kumar**
- GitHub: [@nandunanofficial](https://github.com/nandunanofficial)
- Email: nandunan264@gmail.com

**Durga Prasad**
- GitHub: [@prasad.projects](https://github.com/nandunanofficial)
- Email: prasad.project2025@gmail.com


## 🙏 Acknowledgments

- Firebase for providing the real-time database service
- Arduino community for excellent libraries and support
- All contributors and users of this project

---

**Note**: This project is for educational and demonstration purposes. Please ensure proper security measures when deploying in production environments.
