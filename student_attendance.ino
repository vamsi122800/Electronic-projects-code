#include <SPI.h>
#include <MFRC522.h>

int SS_PIN = 5;
int RST_PIN = 22;

MFRC522 rfid(SS_PIN, RST_PIN);

byte vamsiUID[] = {0xA3, 0xA9, 0xEE, 0xE1};
byte deepikaUID[] = {0x53, 0x4F, 0xF7, 0xE1};

void setup()
{
  Serial.begin(115200);

  SPI.begin(18, 19, 23, 5);

  rfid.PCD_Init();

  delay(1000);

  Serial.println("RC522 READY");
  Serial.println("RFID ATTENDANCE SYSTEM");
  Serial.println("SCAN STUDENT CARD");
}

void loop()
{
  if (rfid.PICC_IsNewCardPresent())
  {
    if (rfid.PICC_ReadCardSerial())
    {
      Serial.println();
      Serial.println("CARD DETECTED");

      Serial.print("UID: ");

      for (byte i = 0; i < rfid.uid.size; i++)
      {
        if (rfid.uid.uidByte[i] < 0x10)
        {
          Serial.print("0");
        }

        Serial.print(rfid.uid.uidByte[i], HEX);
        Serial.print(" ");
      }

      Serial.println();

      bool vamsi = true;
      bool deepika = true;

      if (rfid.uid.size != 4)
      {
        vamsi = false;
        deepika = false;
      }

      if (vamsi)
      {
        for (byte i = 0; i < 4; i++)
        {
          if (rfid.uid.uidByte[i] != vamsiUID[i])
          {
            vamsi = false;
          }
        }
      }

      if (deepika)
      {
        for (byte i = 0; i < 4; i++)
        {
          if (rfid.uid.uidByte[i] != deepikaUID[i])
          {
            deepika = false;
          }
        }
      }

      if (vamsi)
      {
        Serial.println("STUDENT: VAMSI");
        Serial.println("ATTENDANCE MARKED");
      }
      else if (deepika)
      {
        Serial.println("STUDENT: DEEPIKA");
        Serial.println("ATTENDANCE MARKED");
      }
      else
      {
        Serial.println("UNKNOWN CARD");
        Serial.println("ATTENDANCE NOT MARKED");
      }

      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();

      delay(1500);

      Serial.println();
      Serial.println("RC522 READY");
      Serial.println("SCAN STUDENT CARD");
    }
  }

  delay(100);
}