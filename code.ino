#include <ESP8266WiFi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <KiwisIoT.h>

// Wi-Fi credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "dash_1796218841832";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// RFID pins
#define RFID_SS_PIN  D2
#define RFID_RST_PIN D1

// Output pins
#define GREEN_LED D0
#define RED_LED   D3
#define BUZZER    D4

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// Replace these with your authorized card UIDs
const String authorizedUIDs[] = {
  "A1B2C3D4",
  "11223344"
};

const int authorizedCount = 2;

// Dashboard counters
int totalScans = 0;
int authorizedScans = 0;
int unauthorizedScans = 0;

// Indicator timing
unsigned long indicatorStart = 0;
const unsigned long indicatorDuration = 1000;

bool indicatorActive = false;

// Buzzer pattern
bool buzzerActive = false;
int beepCount = 0;
int currentBeep = 0;
bool buzzerState = false;
unsigned long buzzerTimer = 0;

const unsigned long beepOnTime = 200;
const unsigned long beepOffTime = 150;

// --------------------------------------------------
// Check whether scanned UID is authorized
// --------------------------------------------------
bool isAuthorized(String uid) {
  for (int i = 0; i < authorizedCount; i++) {
    if (uid == authorizedUIDs[i]) {
      return true;
    }
  }
  return false;
}

// --------------------------------------------------
// Start LED and buzzer indication
// --------------------------------------------------
void showAccessResult(bool authorized) {

  digitalWrite(GREEN_LED, authorized ? HIGH : LOW);
  digitalWrite(RED_LED, authorized ? LOW : HIGH);

  indicatorStart = millis();
  indicatorActive = true;

  // Authorized: one beep
  // Unauthorized: two beeps
  beepCount = authorized ? 1 : 2;
  currentBeep = 0;

  buzzerState = true;
  buzzerActive = true;

  digitalWrite(BUZZER, HIGH);
  buzzerTimer = millis();
}

// --------------------------------------------------
// Update LED indication without blocking cloud updates
// --------------------------------------------------
void updateIndicators() {
  if (indicatorActive &&
      millis() - indicatorStart >= indicatorDuration) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);

    indicatorActive = false;
  }
}

// --------------------------------------------------
// Update buzzer without using delay()
// --------------------------------------------------
void updateBuzzer() {
  if (!buzzerActive) return;

  unsigned long now = millis();

  if (buzzerState && now - buzzerTimer >= beepOnTime) {

    digitalWrite(BUZZER, LOW);
    buzzerState = false;
    buzzerTimer = now;
    currentBeep++;

    if (currentBeep >= beepCount) {
      buzzerActive = false;
    }

  } else if (!buzzerState &&
             currentBeep < beepCount &&
             now - buzzerTimer >= beepOffTime) {

    digitalWrite(BUZZER, HIGH);
    buzzerState = true;
    buzzerTimer = now;
  }
}

// --------------------------------------------------
// Send data to KiwisIoT
// --------------------------------------------------
void sendDashboardData(int accessStatus) {

  kiwisiot.send("1", String(accessStatus));
  kiwisiot.send("2", String(totalScans));
  kiwisiot.send("3", String(authorizedScans));
  kiwisiot.send("4", String(unauthorizedScans));

}

// --------------------------------------------------
// Process RFID card
// --------------------------------------------------
void processRFID() {

  if (!rfid.PICC_IsNewCardPresent()) return;

  if (!rfid.PICC_ReadCardSerial()) return;

  // Convert scanned UID to hexadecimal string
  String scannedUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      scannedUID += "0";
    }

    scannedUID += String(rfid.uid.uidByte[i], HEX);
  }

  scannedUID.toUpperCase();

  Serial.print("Scanned RFID UID: ");
  Serial.println(scannedUID);

  totalScans++;

  bool accessGranted = isAuthorized(scannedUID);

  if (accessGranted) {

    authorizedScans++;

    Serial.println("ACCESS GRANTED");

    showAccessResult(true);
    sendDashboardData(1);

  } else {

    unauthorizedScans++;

    Serial.println("ACCESS DENIED");

    showAccessResult(false);
    sendDashboardData(0);
  }

  Serial.println("-------------------------");

  // Stop communication with the scanned card
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// --------------------------------------------------
// Setup
// --------------------------------------------------
void setup() {

  Serial.begin(115200);

  // Initialize output pins
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // Initialize SPI and RFID
  SPI.begin();
  rfid.PCD_Init();

  Serial.println();
  Serial.println("Smart RFID Access Control");
  Serial.println("RFID Reader Initialized");
  Serial.println("Scan your RFID card...");

  // Initialize KiwisIoT
  kiwisiot.begin();
}

// --------------------------------------------------
// Main loop
// --------------------------------------------------
void loop() {

  // Keep KiwisIoT connection running
  kiwisiot.run();

  // Read RFID card
  processRFID();

  // Update LED and buzzer
  updateIndicators();
  updateBuzzer();

}
