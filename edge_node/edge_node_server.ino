#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Servo.h>

const char* WIFI_SSID = "YOUR_WIFI";
const char* WIFI_PASS = "YOUR_PASSWORD";
const char* SHEET_URL = "YOUR_GOOGLE_SCRIPT_URL";

WebServer server(80);
Servo doorServo;

String ALLOWED_UIDS[] = {
  "33C02531",
  "377C8435",
  "C37CDA0D"
};

bool isAllowed(String uid) {
  uid.toUpperCase();
  for (String allowed : ALLOWED_UIDS) {
    if (uid == allowed) return true;
  }
  return false;
}

void logToSheet(String uid, String node, String result) {
  HTTPClient http;
  String url = String(SHEET_URL) +
               "?uid=" + uid +
               "&node=" + node +
               "&result=" + result;

  http.begin(url);
  http.GET();
  http.end();
}

void handleScan() {
  String uid = server.arg("uid");
  String node = server.arg("node");

  if (isAllowed(uid)) {
    doorServo.write(90);
    delay(1500);
    doorServo.write(0);
    logToSheet(uid, node, "GRANT");
    server.send(200, "application/json", "{\"result\":\"GRANT\"}");
  } else {
    logToSheet(uid, node, "DENY");
    server.send(200, "application/json", "{\"result\":\"DENY\"}");
  }
}

void setup() {
  Serial.begin(115200);
  doorServo.attach(4);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  server.on("/scan", HTTP_POST, handleScan);
  server.begin();
}

void loop() {
  server.handleClient();
}
