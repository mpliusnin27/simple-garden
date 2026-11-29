#include "ApiManager.h"

ApiManager::ApiManager(uint16_t port, ServoController& servo, RtcManager& rtc)
    : _server(port), _servo(servo), _rtc(rtc) {}

void ApiManager::begin() {
    _server.enableCORS(true);
    _registerRoutes();
    _server.begin();
    Serial.println("[HTTP] Сервер запущен");
}

void ApiManager::handleClient() {
    _server.handleClient();
}

void ApiManager::_registerRoutes() {
    _server.on("/api/servo/open",   HTTP_GET, [this]() { _handleServoOpen(); });
    _server.on("/api/servo/close",  HTTP_GET, [this]() { _handleServoClose(); });
    _server.on("/api/servo/status", HTTP_GET, [this]() { _handleServoStatus(); });
}

void ApiManager::_handleServoOpen() {
    _servo.open();
    String json = "{\"status\":\"open\",\"angle\":" + String(_servo.currentAngle()) + "}";
    _server.send(200, "application/json", json);
}

void ApiManager::_handleServoClose() {
    _servo.close();
    String json = "{\"status\":\"closed\",\"angle\":" + String(_servo.currentAngle()) + "}";
    _server.send(200, "application/json", json);
}

void ApiManager::_handleServoStatus() {
    String status = _servo.isOpen() ? "open" : "closed";
    String json = "{";
    json += "\"status\":\"" + status + "\",";
    json += "\"angle\":" + String(_servo.currentAngle()) + ",";
    json += "\"time\":\"" + _rtc.getTimeString() + "\",";
    json += "\"date\":\"" + _rtc.getDateString() + "\"";
    json += "}";
    _server.send(200, "application/json", json);
}