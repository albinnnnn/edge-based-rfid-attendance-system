#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN  5
#define RST_PIN 4

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASSWORD";
const char* EDGE_IP   = "EDGE_NODE_IP";
const char* NODE_ID   = "Door1";

MFRC522 rfid(SS_PIN, RST_PIN);

bool sendScan(String uid) {
  String url  = String("http://") + EDGE_IP + "/scan";
  String body = "uid=" + uid + "&node=" + NODE_ID;

  for (int i = 1; i <= 3; i++) {
    if (WiFi.status() != WL_CONNECTED) {
      WiFi.reconnect();
      unsigned long t = millis();
      while (WiFi.status() != WL_CONNECTED && millis() - t < 5000) delay(200);
    }

    HTTPClient http;
    http.begin(url);
    http.setTimeout(3000);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");
    int code = http.POST(body);
    http.end();

    if (code == 200) return true;
    if (i < 3) delay(400 * i);
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial())   return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  sendScan(uid);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1200);
}
