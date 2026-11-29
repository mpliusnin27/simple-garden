#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include "Config.h"

// Настройки сервопривода
const int SERVO_PIN = 18;
const int ANGLE_OPEN  = 90; // Угол "открыто"
const int ANGLE_CLOSE = 0; // Угол "закрыто"

Servo gardenServo;
WebServer server(80);

// Обработчики HTTP
void handleServoOpen() {
  gardenServo.write(ANGLE_OPEN);
  Serial.println("Сервопрривод открыт (" + String(ANGLE_OPEN) + " градусов)");
  server.send(200, "application/json", "{\"status\":\"open\",\"angle\":" + String(ANGLE_OPEN) + "}");
}

void handleServoClose() {
  gardenServo.write(ANGLE_CLOSE);
  Serial.println("Сервопривод закрыт (" + String(ANGLE_CLOSE) + " градусов)");
  server.send(200, "application/json", "{\"status\":\"closed\",\"angle\":" + String(ANGLE_CLOSE) + "}");
}

void handleServoStatus() {
  // Последний установленный угол
  int angle = gardenServo.read();
  server.send(200, "application/json", "{\"angle\":" + String(angle) + "}");
}

// Wi-Fi
const uint32_t WIFI_TIMEOUT_MS = 15000;
const uint32_t WIFI_RETRY_DELAY = 5000;

bool connectWiFi() {
  for (size_t i = 0; i < WIFI_NETWORKS_COUNT; ++i) {
    const WifiNetwork& net = WIFI_NETWORKS[i];
    Serial.printf("Подключение к \"%s\"", net.ssid);
    WiFi.mode(WIFI_STA);
    WiFi.begin(net.ssid, net.password);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED) {
      if (millis() - start > WIFI_TIMEOUT_MS) {
        Serial.println("\n[!] Таймаут");
        WiFi.disconnect(true);
        break;
      }
      delay(500);
      Serial.print(".");
    }
    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\n[OK] Подключено");
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  // Инициализация сервопривода
  gardenServo.attach(SERVO_PIN);
  gardenServo.write(ANGLE_CLOSE);
  Serial.println("Инициализация сервопривода");

  // Wi-Fi
  Serial.println("\n=== ESP32 Wi-Fi ===");
  while (!connectWiFi()) {
    Serial.printf("Повтор через %lu c...\n", (unsigned long)(WIFI_RETRY_DELAY / 1000));
    delay(WIFI_RETRY_DELAY);
  }

  Serial.printf("IP: %s\n", WiFi.localIP().toString().c_str());

  // HTTP-сервер
  server.enableCORS(true);
  server.on("/api/servo/open",  HTTP_GET, handleServoOpen);
  server.on("/api/servo/close", HTTP_GET, handleServoClose);
  server.on("/api/servo/status", HTTP_GET, handleServoStatus);
  server.begin();
  Serial.println("HTTP-сервер запущен");
}

void loop() {
  server.handleClient();

  // Проверка потери Wi-Fi
  static uint32_t lastCheck = 0;
  if (millis() - lastCheck > 10000) {
    lastCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("[!] Wi-Fi потерян, переподключение");
      connectWiFi();
    }
  }
}