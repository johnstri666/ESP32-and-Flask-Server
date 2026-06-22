#include <WiFi.h>
#include <HTTPClient.h>

// ====== KONFIGURASI - SESUAIKAN DENGAN SETUP KAMU ======
const char* WIFI_SSID     = "mySSID";
const char* WIFI_PASSWORD = "MyPassword";
const char* SERVER_IP     = "yourIP"; 
const int   SERVER_PORT   = 5000;
// =========================================================

const int LED_PIN = 2;              // GPIO 2 (LED built-in di banyak board ESP32)
const unsigned long POLL_INTERVAL = 500; // polling tiap 2 detik

unsigned long lastPollTime = 0;

void connectToWiFi() {
  Serial.print("Menghubungkan ke WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Terhubung! IP ESP32: ");
  Serial.println(WiFi.localIP());
}

void checkLedStatus() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi terputus, mencoba sambungkan ulang...");
    connectToWiFi();
    return;
  }

  HTTPClient http;
  String url = "http://" + String(SERVER_IP) + ":" + String(SERVER_PORT) + "/status";

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    Serial.print("Respons server: ");
    Serial.println(payload);

    // Parsing sederhana tanpa library JSON, karena formatnya pasti
    // {"led": "on"} atau {"led": "off"}
    if (payload.indexOf("\"on\"") != -1) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("-> LED dinyalakan");
    } else {
      digitalWrite(LED_PIN, LOW);
      Serial.println("-> LED dimatikan");
    }
  } else {
    Serial.print("Gagal menghubungi server, kode HTTP: ");
    Serial.println(httpCode);
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  connectToWiFi();
}

void loop() {
  unsigned long now = millis();

  if (now - lastPollTime >= POLL_INTERVAL) {
    lastPollTime = now;
    checkLedStatus();
  }
}
