#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Servo.h>
#include <SPIFFS.h>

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

bool sendToSheet(String uid, String node, String result) {
  String url = String(SHEET_URL) +
               "?uid=" + uid +
               "&node=" + node +
               "&result=" + result;

  for (int i = 1; i <= 3; i++) {
    HTTPClient http;
    http.begin(url);
    http.setTimeout(3000);
    int code = http.GET();
    http.end();
    if (code == 200) return true;
    if (i < 3) delay(500);
  }
  return false;
}

void queueRecord(String uid, String node, String result) {
  File f = SPIFFS.open("/queue.txt", FILE_APPEND);
  if (!f) return;
  f.printf("%s,%s,%s\n", uid.c_str(), node.c_str(), result.c_str());
  f.close();
}

void flushQueue() {
  if (!SPIFFS.exists("/queue.txt")) return;

  File f = SPIFFS.open("/queue.txt", FILE_READ);
  if (!f || f.size() == 0) { f.close(); return; }

  std::vector<String> failed;

  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;

    int c1 = line.indexOf(',');
    int c2 = line.lastIndexOf(',');
    if (c1 < 0 || c2 <= c1) { failed.push_back(line); continue; }

    String uid    = line.substring(0, c1);
    String node   = line.substring(c1 + 1, c2);
    String result = line.substring(c2 + 1);

    if (!sendToSheet(uid, node, result)) {
      failed.push_back(line);
    }
  }
  f.close();

  SPIFFS.remove("/queue.txt");
  if (!failed.empty()) {
    File fw = SPIFFS.open("/queue.txt", FILE_WRITE);
    for (String& line : failed) fw.println(line);
    fw.close();
  }
}

void logToSheet(String uid, String node, String result) {
  if (!sendToSheet(uid, node, result)) {
    queueRecord(uid, node, result);
  }
  flushQueue();
}

void handleScan() {
  String uid  = server.arg("uid");
  String node = server.arg("node");

  if (uid.isEmpty()) {
    server.send(400, "application/json", "{\"error\":\"missing uid\"}");
    return;
  }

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

  SPIFFS.begin(true);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  server.on("/scan", HTTP_POST, handleScan);
  server.begin();
}

void loop() {
  server.handleClient();
}
