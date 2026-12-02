
// ESP32 DevKit V1 + RC522 RFID
// SPI communication
//
// RC522 SDA/SS -> GPIO 4
// RC522 SCK    -> GPIO 18
// RC522 MOSI   -> GPIO 23
// RC522 MISO   -> GPIO 19
// RC522 RST    -> GPIO 2
// RC522 IRQ    -> Not connected
// RC522 GND    -> GND
// RC522 3.3V   -> 3V3


#include <SPI.h>
#include <MFRC522.h>

// =====================================
// ESP32 DEVKIT V1 + RC522 RFID
// SPI COMMUNICATION
// =====================================

// RC522 pin connections
#define SS_PIN    4
#define RST_PIN   2

// Create RFID object
MFRC522 rfid(SS_PIN, RST_PIN);

// =====================================
// SETUP
// =====================================

void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("================================");
  Serial.println("ESP32 DEVKIT V1 + RC522 RFID");
  Serial.println("================================");

  // Initialize SPI
  // SPI.begin(SCK, MISO, MOSI, SS)
  SPI.begin(18, 19, 23, 4);

  // Initialize RC522
  rfid.PCD_Init();

  delay(100);

  // Check RC522 connection
  byte version = rfid.PCD_ReadRegister(MFRC522::VersionReg);

  Serial.print("RC522 Version: 0x");
  Serial.println(version, HEX);

  if (version == 0x00 || version == 0xFF)
  {
    Serial.println("ERROR: RC522 NOT DETECTED!");
    Serial.println("Check wiring and power supply.");

    while (true)
    {
      delay(1000);
    }
  }

  Serial.println("RC522 Initialized Successfully!");
  Serial.println("Place RFID card near reader.");
  Serial.println("================================");
}

// =====================================
// LOOP
// =====================================

void loop()
{
  // Check for RFID card
  if (!rfid.PICC_IsNewCardPresent())
  {
    return;
  }

  // Read RFID card
  if (!rfid.PICC_ReadCardSerial())
  {
    return;
  }

  Serial.println();
  Serial.println("================================");
  Serial.println("RFID CARD DETECTED");
  Serial.println("================================");

  // Print card UID
  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++)
  {
    if (rfid.uid.uidByte[i] < 0x10)
    {
      Serial.print("0");
    }

    Serial.print(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1)
    {
      Serial.print(":");
    }
  }

  Serial.println();

  // Print UID size
  Serial.print("UID Size: ");
  Serial.print(rfid.uid.size);
  Serial.println(" bytes");

  // Identify card type
  MFRC522::PICC_Type cardType;

  cardType = rfid.PICC_GetType(rfid.uid.sak);

  Serial.print("Card Type: ");
  Serial.println(rfid.PICC_GetTypeName(cardType));

  Serial.println("================================");

  // Stop card communication
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}
