/*
  RFID Access Control System
  Board  : Arduino Uno
  Reader : RC522 (MFRC522 library)
*/

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN     10
#define RST_PIN    9
#define GREEN_LED  7
#define RED_LED    6
#define BUZZER     5

MFRC522 rfid(SS_PIN, RST_PIN);

// Add your authorized tag UIDs here (4-byte UIDs)
const byte AUTHORIZED_UIDS[][4] = {
  {0xA1, 0xB2, 0xC3, 0xD4},
  {0x11, 0x22, 0x33, 0x44}
};
const int NUM_AUTHORIZED = sizeof(AUTHORIZED_UIDS) / sizeof(AUTHORIZED_UIDS[0]);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Serial.println(F("RFID Access System ready. Scan a tag..."));
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print(F("Tag UID:"));
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
  }
  Serial.println();

  if (isAuthorized()) {
    Serial.println(F("ACCESS GRANTED"));
    signal(GREEN_LED, 150);
  } else {
    Serial.println(F("ACCESS DENIED"));
    signal(RED_LED, 800);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

bool isAuthorized() {
  if (rfid.uid.size != 4) return false;
  for (int i = 0; i < NUM_AUTHORIZED; i++) {
    bool match = true;
    for (byte j = 0; j < 4; j++) {
      if (rfid.uid.uidByte[j] != AUTHORIZED_UIDS[i][j]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

void signal(int ledPin, int durationMs) {
  digitalWrite(ledPin, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER, LOW);
  delay(500);
  digitalWrite(ledPin, LOW);
}
