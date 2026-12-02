
/*
  ESP32 DevKit V1 + RC522 RFID
  + 16x2 I2C LCD
  + LED Indicator
  + Active Buzzer
  + PC Flask Dashboard
  + SQLite Database

  ==========================================
  RC522 WIRING
  ==========================================
  SDA/SS -> GPIO 4
  SCK    -> GPIO 18
  MOSI   -> GPIO 23
  MISO   -> GPIO 19
  RST    -> GPIO 2
  IRQ    -> Not connected
  GND    -> GND
  3.3V   -> 3.3V

  ==========================================
  LED WIRING
  ==========================================
  LED positive -> 220 ohm resistor -> GPIO 22
  LED negative -> GND

  LED ON  -> RFID card detected
  LED OFF -> After 2 seconds

  ==========================================
  LCD 16x2 I2C WIRING
  ==========================================
  SDA -> GPIO 32
  SCL -> GPIO 33
  VCC -> Appropriate LCD supply
  GND -> GND

  LCD ADDRESS: 0x27
  Change to 0x3F if required.

  ==========================================
  BUZZER WIRING
  ==========================================
  Buzzer positive -> GPIO 21
  Buzzer negative -> GND

  Direct connection is only suitable for
  a compatible low-current 3.3V active buzzer.

  ==========================================
  BUZZER SOUND SETTINGS
  ==========================================
  Power ON       -> 1 short beep
  New card       -> 1 short beep
  Upload success -> 2 short beeps
  Upload failed  -> 3 short beeps
  Duplicate card -> 1 short beep

  ==========================================
  FLASK SERVER
  ==========================================
  PC IP: 192.168.100.112
  PORT : 5000
  API  : /api/scan
*/


#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include <freertos/FreeRTOS.h>
#include <freertos/timers.h>


// ==========================================
// WIFI SETTINGS
// ==========================================

//zcentrio wifi password
const char* WIFI_SSID     = "Zcentrio_12345";
const char* WIFI_PASSWORD = "123456789";



// ==========================================
// FLASK SERVER SETTINGS
// ==========================================

const char* SERVER_URL =
  "http://192.168.100.112:5000/api/scan";


// ==========================================
// RC522 PIN SETTINGS
// ==========================================

#define SS_PIN   4
#define RST_PIN  2
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

MFRC522 rfid(SS_PIN, RST_PIN);


// ==========================================
// LED SETTINGS
// ==========================================

#define LED_PIN 22

const unsigned long LED_ON_TIME_MS = 2000;

TimerHandle_t ledTimer = NULL;


// ==========================================
// BUZZER SETTINGS
// ==========================================

#define BUZZER_PIN 21

const unsigned int BEEP_ON_MS = 150;
const unsigned int BEEP_GAP_MS = 150;


// ==========================================
// LCD SETTINGS
// ==========================================

#define LCD_SDA 32
#define LCD_SCL 33

#define LCD_ADDRESS 0x27

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);


// ==========================================
// TIMING SETTINGS
// ==========================================

const unsigned long WIFI_RETRY_INTERVAL_MS = 10000;

const unsigned long WIFI_CONNECT_TIMEOUT_MS = 20000;

const unsigned long SAME_CARD_COOLDOWN_MS = 2000;


unsigned long lastWiFiAttempt = 0;

unsigned long wifiAttemptStarted = 0;

unsigned long lastScanMillis = 0;


bool wifiAttemptActive = false;

bool wasConnected = false;


String lastUID = "";


// ==========================================
// BUZZER FUNCTION
// ==========================================

void beep(unsigned int durationMs)
{
  digitalWrite(BUZZER_PIN, HIGH);

  delay(durationMs);

  digitalWrite(BUZZER_PIN, LOW);
}


// ==========================================
// MULTIPLE BEEP FUNCTION
// ==========================================

void beepPattern(byte count)
{
  for (byte i = 0; i < count; i++)
  {
    beep(BEEP_ON_MS);

    if (i < count - 1)
    {
      delay(BEEP_GAP_MS);
    }
  }
}


// ==========================================
// LCD DISPLAY FUNCTION
// ==========================================

void showLCD(String line1, String line2)
{
  lcd.setCursor(0, 0);

  lcd.print("                ");

  lcd.setCursor(0, 0);

  lcd.print(line1.substring(0, 16));


  lcd.setCursor(0, 1);

  lcd.print("                ");

  lcd.setCursor(0, 1);

  lcd.print(line2.substring(0, 16));
}


// ==========================================
// LED AUTO OFF TIMER
// ==========================================

void turnOffLED(TimerHandle_t timer)
{
  digitalWrite(LED_PIN, LOW);
}


// ==========================================
// LED TRIGGER FUNCTION
// ==========================================

void triggerLED()
{
  digitalWrite(LED_PIN, HIGH);

  Serial.println("LED ON - RFID card detected.");

  if (ledTimer != NULL)
  {
    xTimerReset(ledTimer, 0);
  }
}


// ==========================================
// WIFI CONNECTION MANAGER
// ==========================================

void startWiFiConnection()
{
  Serial.println();

  Serial.print("Connecting to Wi-Fi: ");

  Serial.println(WIFI_SSID);


  showLCD("CONNECTING WIFI", "PLEASE WAIT...");


  WiFi.mode(WIFI_STA);

  WiFi.setSleep(false);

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


      showLCD("WIFI CONNECTED", "READY TO SCAN");
    }

    return;
  }


  if (wasConnected)
  {
    wasConnected = false;

    Serial.println("Wi-Fi connection lost.");

    showLCD("WIFI DISCONNECTED", "CHECK NETWORK");
  }


  if (wifiAttemptActive)
  {
    if (millis() - wifiAttemptStarted <
        WIFI_CONNECT_TIMEOUT_MS)
    {
      return;
    }


    Serial.print("Wi-Fi connection timed out. Status code: ");

    Serial.println((int)WiFi.status());


    wifiAttemptActive = false;

    showLCD("WIFI FAILED", "RETRYING...");
  }


  if (millis() - lastWiFiAttempt >=
      WIFI_RETRY_INTERVAL_MS)
  {
    startWiFiConnection();
  }
}


// ==========================================
// READ RFID UID
// ==========================================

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


// ==========================================
// READ RFID CARD TYPE
// ==========================================

String getCardType()
{
  MFRC522::PICC_Type type =
    rfid.PICC_GetType(rfid.uid.sak);

  return String(rfid.PICC_GetTypeName(type));
}


// ==========================================
// UPLOAD SCAN TO FLASK SERVER
// ==========================================

bool sendScanToServer(
  const String& uid,
  const String& cardType,
  byte uidSize
)
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Scan not uploaded: Wi-Fi unavailable.");

    showLCD("UPLOAD FAILED", "NO WIFI");

    beepPattern(3);

    return false;
  }


  WiFiClient client;

  HTTPClient http;

  http.setTimeout(5000);


  if (!http.begin(client, SERVER_URL))
  {
    Serial.println("Could not start HTTP connection.");

    showLCD("UPLOAD FAILED", "CONNECTION ERROR");

    beepPattern(3);

    return false;
  }


  http.addHeader("Content-Type", "application/json");


  String body = "{";

  body += "\"uid\":\"" + uid + "\",";

  body += "\"card_type\":\"" + cardType + "\",";

  body += "\"uid_size\":" + String(uidSize) + ",";

  body += "\"device\":\"ESP32-RFID-01\"";

  body += "}";


  Serial.println("Sending scan to PC dashboard...");


  showLCD("SENDING DATA...", uid);


  int httpCode = http.POST(body);

  bool success = false;


  if (httpCode > 0)
  {
    Serial.print("Server HTTP response: ");

    Serial.println(httpCode);


    if (httpCode >= 200 && httpCode < 300)
    {
      Serial.println(
        "SUCCESS: Scan saved in permanent database."
      );


      showLCD("UPLOAD SUCCESS", "DATA SAVED!");

      // Two short beeps for successful upload.

      beepPattern(2);

      success = true;
    }
    else
    {
      Serial.println("Server returned an error:");

      showLCD("SERVER ERROR", "HTTP " + String(httpCode));

      // Three short beeps for failed upload.

      beepPattern(3);
    }


    Serial.println(http.getString());
  }
  else
  {
    Serial.print("HTTP POST failed: ");

    Serial.println(http.errorToString(httpCode));

    Serial.println(
      "Check PC IP, Flask server and Windows Firewall."
    );


    showLCD("UPLOAD FAILED", "CHECK SERVER");

    // Three short beeps for failed upload.

    beepPattern(3);
  }


  http.end();

  return success;
}


// ==========================================
// SETUP
// ==========================================

void setup()
{
  Serial.begin(115200);

  delay(1000);


  // -------- INITIALIZE LED --------

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);


  ledTimer = xTimerCreate(
    "LED_Timer",
    pdMS_TO_TICKS(LED_ON_TIME_MS),
    pdFALSE,
    NULL,
    turnOffLED
  );


  if (ledTimer == NULL)
  {
    Serial.println("ERROR: LED timer creation failed!");
  }
  else
  {
    Serial.println("LED indicator initialized.");
  }


  // -------- INITIALIZE BUZZER --------

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Buzzer initialized.");


  // -------- INITIALIZE LCD --------

  Wire.begin(LCD_SDA, LCD_SCL);

  lcd.init();

  lcd.backlight();

  showLCD("RFID SYSTEM", "INITIALIZING...");


  Serial.println();

  Serial.println("==================================");

  Serial.println("ESP32 DEVKIT V1 + RC522 RFID");

  Serial.println("16x2 LCD INITIALIZED");

  Serial.println("LED INDICATOR ENABLED");

  Serial.println("ACTIVE BUZZER ENABLED");

  Serial.println("RFID WEB DASHBOARD CLIENT");

  Serial.println("==================================");


  // Power-on beep.

  beepPattern(1);

  delay(1500);


  // -------- INITIALIZE RC522 --------

  SPI.begin(
    SCK_PIN,
    MISO_PIN,
    MOSI_PIN,
    SS_PIN
  );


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


    showLCD("RC522 ERROR", "CHECK WIRING");


    while (true)
    {
      delay(1000);
    }
  }


  Serial.println("RC522 initialized successfully.");


  // -------- START WIFI --------

  startWiFiConnection();


  Serial.println("Present an RFID card to scan.");

  Serial.println("==================================");
}


// ==========================================
// MAIN LOOP
// ==========================================

void loop()
{
  // Maintain Wi-Fi connection.

  maintainWiFiConnection();


  // Check for new RFID card.

  if (!rfid.PICC_IsNewCardPresent())
  {
    delay(10);

    return;
  }


  // Read card serial number.

  if (!rfid.PICC_ReadCardSerial())
  {
    delay(10);

    return;
  }


  // -------- TRIGGER LED --------

  triggerLED();


  // -------- READ RFID INFORMATION --------

  String uid = getCardUID();

  String cardType = getCardType();


  Serial.println();

  Serial.println(
    "---------- RFID CARD DETECTED ----------"
  );


  Serial.print("UID: ");

  Serial.println(uid);


  Serial.print("Card type: ");

  Serial.println(cardType);


  Serial.print("UID size: ");

  Serial.println(rfid.uid.size);


  // -------- LCD CARD DISPLAY --------

  showLCD("CARD DETECTED", uid);


  // -------- DUPLICATE SCAN PREVENTION --------

  unsigned long now = millis();


  bool isDuplicateWithinCooldown =
    (uid == lastUID &&
     (now - lastScanMillis <
      SAME_CARD_COOLDOWN_MS));


  if (isDuplicateWithinCooldown)
  {
    Serial.println(
      "Duplicate scan ignored (2-second cooldown)."
    );


    showLCD("DUPLICATE CARD", "SCAN IGNORED");

    // One short beep for duplicate card.

    beepPattern(1);
  }
  else
  {
    lastUID = uid;

    lastScanMillis = now;


    // One short beep for new card detection.

    beepPattern(1);


    // -------- SEND DATA TO FLASK --------

    sendScanToServer(
      uid,
      cardType,
      rfid.uid.size
    );
  }


  // -------- FINISH RFID COMMUNICATION --------

  rfid.PICC_HaltA();

  rfid.PCD_StopCrypto1();


  delay(100);
}
