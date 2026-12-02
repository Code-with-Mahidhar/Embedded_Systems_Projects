
//My important project file esp32 devkit v1+Rc522 RDID ->PC FLASK local dashboard and DB file

/*
  ESP32 DevKit V1 + RC522 RFID -> PC Flask localhost dashboard

  RC522 wiring:
    SDA/SS -> GPIO 4
    SCK    -> GPIO 18
    MOSI   -> GPIO 23
    MISO   -> GPIO 19
    RST    -> GPIO 2
    IRQ    -> Not connected
    GND    -> GND
    3.3V   -> 3V3

  IMPORTANT:
  1. ESP32 and PC must use the same Wi-Fi network.
  2. Enter your NEW Wi-Fi password below.
  3. SERVER_URL must use your PC's LAN IPv4 address, NOT localhost.
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>


//TP Hydra wifi password 
// -------- Wi-Fi settings --------
const char* WIFI_SSID     = "TP Hydra";
const char* WIFI_PASSWORD = "Talentpace@1234";


/*
//PG-wifi password
// -------- Wi-Fi settings --------
const char* WIFI_SSID     = "Eswar";
const char* WIFI_PASSWORD = "9642182661";
*/

// Your PC's IPv4 address and Flask port
const char* SERVER_URL = "http://192.168.1.14:5000/api/scan";

// -------- RC522 pins (preserved) --------
#define SS_PIN   4
#define RST_PIN  2
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

MFRC522 rfid(SS_PIN, RST_PIN);

// -------- Timing settings --------
const unsigned long WIFI_RETRY_INTERVAL_MS = 10000;
const unsigned long WIFI_CONNECT_TIMEOUT_MS = 20000;
const unsigned long SAME_CARD_COOLDOWN_MS = 2000;

unsigned long lastWiFiAttempt = 0;
unsigned long wifiAttemptStarted = 0;
unsigned long lastScanMillis = 0;

bool wifiAttemptActive = false;
bool wasConnected = false;

String lastUID = "";

// -------- Wi-Fi connection manager --------
void startWiFiConnection()
{
  Serial.println();
  Serial.print("Connecting to Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);

  // Stop an old attempt before starting a fresh one.
  WiFi.disconnect(false, false);
  delay(300);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lastWiFiAttempt = millis();
  wifiAttemptStarted = millis();
  wifiAttemptActive = true;

  Serial.println("Wi-Fi connection attempt started...");
}

void maintainWiFiConnection()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    wifiAttemptActive = false;

    if (!wasConnected)
    {
      wasConnected = true;

      Serial.println();
      Serial.println("==================================");
      Serial.println("WI-FI CONNECTED SUCCESSFULLY!");
      Serial.print("ESP32 IP address: ");
      Serial.println(WiFi.localIP());
      Serial.print("Signal strength: ");
      Serial.print(WiFi.RSSI());
      Serial.println(" dBm");
      Serial.println("==================================");
    }

    return;
  }

  if (wasConnected)
  {
    wasConnected = false;
    Serial.println("Wi-Fi connection lost.");
  }

  // Wait for the current connection attempt to finish or time out.
  if (wifiAttemptActive)
  {
    if (millis() - wifiAttemptStarted < WIFI_CONNECT_TIMEOUT_MS)
    {
      return;
    }

    Serial.print("Wi-Fi connection timed out. Status code: ");
    Serial.println((int)WiFi.status());

    wifiAttemptActive = false;
  }

  // Start another attempt only after the retry interval.
  if (millis() - lastWiFiAttempt >= WIFI_RETRY_INTERVAL_MS)
  {
    startWiFiConnection();
  }
}

// -------- Read RFID UID --------
String getCardUID()
{
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++)
  {
    if (rfid.uid.uidByte[i] < 0x10)
    {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1)
    {
      uid += ":";
    }
  }

  uid.toUpperCase();
  return uid;
}

// -------- Read RFID card type --------
String getCardType()
{
  MFRC522::PICC_Type type =
    rfid.PICC_GetType(rfid.uid.sak);

  return String(rfid.PICC_GetTypeName(type));
}

// -------- Upload scan to Flask server --------
void sendScanToServer(
  const String& uid,
  const String& cardType,
  byte uidSize
)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Scan not uploaded: Wi-Fi unavailable.");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  http.setTimeout(5000);

  if (!http.begin(client, SERVER_URL))
  {
    Serial.println("Could not start HTTP connection.");
    return;
  }

  http.addHeader("Content-Type", "application/json");

  String body = "{";
  body += "\"uid\":\"" + uid + "\",";
  body += "\"card_type\":\"" + cardType + "\",";
  body += "\"uid_size\":" + String(uidSize) + ",";
  body += "\"device\":\"ESP32-RFID-01\"";
  body += "}";

  Serial.println("Sending scan to PC dashboard...");

  int httpCode = http.POST(body);

  if (httpCode > 0)
  {
    Serial.print("Server HTTP response: ");
    Serial.println(httpCode);

    if (httpCode >= 200 && httpCode < 300)
    {
      Serial.println("SUCCESS: Scan saved in permanent database.");
    }
    else
    {
      Serial.println("Server returned an error:");
    }

    Serial.println(http.getString());
  }
  else
  {
    Serial.print("HTTP POST failed: ");
    Serial.println(http.errorToString(httpCode));
    Serial.println("Check PC IP, Flask server and Windows Firewall.");
  }

  http.end();
}

// -------- Setup --------
void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==================================");
  Serial.println("ESP32 DEVKIT V1 + RC522 RFID");
  Serial.println("RFID WEB DASHBOARD CLIENT");
  Serial.println("==================================");

  // Initialize SPI using your original pins.
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);

  rfid.PCD_Init();
  delay(100);

  byte version =
    rfid.PCD_ReadRegister(MFRC522::VersionReg);

  Serial.print("RC522 version: 0x");
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF)
  {
    Serial.println("ERROR: RC522 not detected.");
    Serial.println("Check wiring and 3.3V power.");

    while (true)
    {
      delay(1000);
    }
  }

  Serial.println("RC522 initialized successfully.");

  // Start the first Wi-Fi attempt.
  startWiFiConnection();

  Serial.println("Present an RFID card to scan.");
  Serial.println("==================================");
}

// -------- Main loop --------
void loop()
{
  // Maintain Wi-Fi without blocking RFID scanning.
  maintainWiFiConnection();

  if (!rfid.PICC_IsNewCardPresent())
  {
    delay(10);
    return;
  }

  if (!rfid.PICC_ReadCardSerial())
  {
    delay(10);
    return;
  }

  String uid = getCardUID();
  String cardType = getCardType();

  Serial.println();
  Serial.println("---------- RFID CARD DETECTED ----------");

  Serial.print("UID: ");
  Serial.println(uid);

  Serial.print("Card type: ");
  Serial.println(cardType);

  Serial.print("UID size: ");
  Serial.println(rfid.uid.size);

  // Ignore the same card if scanned again within 2 seconds.
  unsigned long now = millis();

  bool isDuplicateWithinCooldown =
    (uid == lastUID &&
     (now - lastScanMillis < SAME_CARD_COOLDOWN_MS));

  if (isDuplicateWithinCooldown)
  {
    Serial.println("Duplicate scan ignored (2-second cooldown).");
  }
  else
  {
    lastUID = uid;
    lastScanMillis = now;

    sendScanToServer(uid, cardType, rfid.uid.size);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(100);
}
