#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include "DHT.h"

// ---------- USER CONFIG ----------
#define WIFI_SSID "Sandy"
#define WIFI_PASSWORD "Sandyyyyy"

#define API_KEY "AIzaSyDnSV9a9mFSai41Yyo-tsddlxJTAmqDPAg"
#define DATABASE_URL "https://warehouse-security-syste-73dac-default-rtdb.asia-southeast1.firebasedatabase.app/"
// ----------------------------------

// --- DHT11 setup ---
#define DHTPIN1 32
#define DHTPIN2 33
#define DHTTYPE DHT11
DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);

// --- Servo setup ---
Servo servo1;
Servo servo2;
#define SERVO1_PIN 12
#define SERVO2_PIN 13

// --- RFID setup ---
#define SS_1 5
#define RST_1 21
#define SS_2 27
#define RST_2 22
MFRC522 rfid1(SS_1, RST_1);
MFRC522 rfid2(SS_2, RST_2);

// --- Known RFID tags ---
String knownUID1 = "14 0D C9 01";  
String knownUID2 = "AB B5 38 03";  

// --- Firebase setup ---
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// --- Buzzer setup ---
#define BUZZER_PIN 26   

// --- Environment limits ---
#define TEMP_LIMIT 30.0   
#define HUM_LIMIT 95.0    

// --- Timer variables ---
unsigned long lastUpdateTime = 0;
const unsigned long UPDATE_INTERVAL = 5000; // 10 seconds

// --- Helper function to convert UID ---
String getUID(MFRC522 &reader) {
  String uid = "";
  for (byte i = 0; i < reader.uid.size; i++) {
    if (reader.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(reader.uid.uidByte[i], HEX);
    if (i < reader.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();
  uid.trim();
  return uid;
}

// --- Servo open function ---
void openDoor(Servo &servo) {
  Serial.println("Opening door...");
  servo.write(0);      // wider open angle
  delay(2000);
  servo.write(90);
  Serial.println("Door closed.");
}

// --- Buzzer alert for access denied ---
void buzzerAlert() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(2000);
  digitalWrite(BUZZER_PIN, LOW);
}

// --- Continuous environment alert ---
void checkEnvironment(float t1, float h1, float t2, float h2) {
  bool alert = (t1 > TEMP_LIMIT || h1 > HUM_LIMIT ||
                t2 > TEMP_LIMIT || h2 > HUM_LIMIT);

  if (alert) {
    Serial.println("⚠️ Environmental Alert! Temperature or Humidity too high!");
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// --- Log to Firebase ---
void logToFirebase(String warehouse, String cardUID, String status, float temp, float hum) {
  if (isnan(temp)) temp = 0;
  if (isnan(hum)) hum = 0;
  cardUID.trim();

  String path = "/" + warehouse + "/logs";
  FirebaseJson json;

  json.clear();
  json.add("timestamp", String(millis()));
  json.add("card_uid", cardUID);
  json.add("status", status);
  json.add("temperature", temp);
  json.add("humidity", hum);

  Serial.println("📤 Sending JSON to Firebase (Log)...");
  if (Firebase.RTDB.pushJSON(&fbdo, path.c_str(), &json)) {
    Serial.println("✅ Log sent successfully!");
  } else {
    Serial.println("❌ Firebase push failed: " + fbdo.errorReason());
  }
}

// --- Send live status (every 10 seconds) ---
void updateStatusToFirebase(float t1, float h1, float t2, float h2) {
  FirebaseJson statusJson;
  statusJson.clear();

  // Warehouse 1
  statusJson.add("temperature", t1);
  statusJson.add("humidity", h1);
  Firebase.RTDB.setJSON(&fbdo, "/warehouse1/status", &statusJson);

  // Warehouse 2
  statusJson.clear();
  statusJson.add("temperature", t2);
  statusJson.add("humidity", h2);
  Firebase.RTDB.setJSON(&fbdo, "/warehouse2/status", &statusJson);

  Serial.println("📡 Live status updated to Firebase.");
}

// --- SETUP ---
void setup() {
  Serial.begin(115200);
  SPI.begin();

  rfid1.PCD_Init();
  rfid2.PCD_Init();

  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  servo1.write(90);
  servo2.write(90);

  dht1.begin();
  dht2.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Wi-Fi connected!");
  Serial.println(WiFi.localIP());

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  Firebase.reconnectWiFi(true);

  Serial.println("Signing in to Firebase...");
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("✅ Anonymous sign-in successful!");
  } else {
    Serial.printf("❌ Sign-up failed: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  fbdo.setResponseSize(4096);

  Serial.println("🔥 Firebase initialized successfully!");
  Serial.println("System Ready ✅");
}

// --- LOOP ---
void loop() {
  float t1 = dht1.readTemperature();
  float h1 = dht1.readHumidity();
  delay(200);
  float t2 = dht2.readTemperature();
  float h2 = dht2.readHumidity();

  Serial.print("Warehouse1 Temp: "); Serial.print(t1);
  Serial.print("  Hum: "); Serial.println(h1);
  Serial.print("Warehouse2 Temp: "); Serial.print(t2);
  Serial.print("  Hum: "); Serial.println(h2);

  // RFID Reader 1
  if (rfid1.PICC_IsNewCardPresent() && rfid1.PICC_ReadCardSerial()) {
    String uid1 = getUID(rfid1);
    Serial.println("Warehouse 1 Card UID: " + uid1);

    String status = (uid1 == knownUID1) ? "Access Granted" : "Access Denied";
    Serial.println("Status: " + status);

    if (status == "Access Granted") {
      openDoor(servo1);
    } else {
      buzzerAlert();
    }

    logToFirebase("warehouse1", uid1, status, t1, h1);

    rfid1.PICC_HaltA();
    rfid1.PCD_StopCrypto1();
  }

  // RFID Reader 2
  if (rfid2.PICC_IsNewCardPresent() && rfid2.PICC_ReadCardSerial()) {
    String uid2 = getUID(rfid2);
    Serial.println("Warehouse 2 Card UID: " + uid2);

    String status = (uid2 == knownUID2) ? "Access Granted" : "Access Denied";
    Serial.println("Status: " + status);

    if (status == "Access Granted") {
      openDoor(servo2);
    } else {
      buzzerAlert();
    }

    logToFirebase("warehouse2", uid2, status, t2, h2);

    rfid2.PICC_HaltA();
    rfid2.PCD_StopCrypto1();
  }

  // Environment check
  checkEnvironment(t1, h1, t2, h2);

  // 🔁 Every 10 seconds update live status
  if (millis() - lastUpdateTime > UPDATE_INTERVAL) {
    updateStatusToFirebase(t1, h1, t2, h2);
    lastUpdateTime = millis();
  }

  delay(300);
}
