#include "ApiManager.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include <uri/UriBraces.h>

ApiManager::ApiManager(uint16_t port, ServoController& servo, RtcManager& rtc, ScheduleManager& schedule)
    : _server(port), _servo(servo), _rtc(rtc), _schedule(schedule), _bootMillis(millis()) {}

void ApiManager::begin() {
    _server.enableCORS(true);
    _registerRoutes();
    _server.begin();
    Serial.println("[HTTP] Сервер запущен");
}

void ApiManager::handleClient() {
    _server.handleClient();
}

void ApiManager::_sendJson(int code, const String& body) {
    _server.send(code, "application/json", body);
}

void ApiManager::_handleStatus() {
    String json = "{";
    json += "\"device\":\"esp32-wroom\",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI()) + ",";
    json += "\"uptime\":" + String((millis() - _bootMillis) / 1000);
    json += "}";
    _sendJson(200, json);
}

void ApiManager::_handleServoOpen() {
    _servo.open();
    String json = "{\"status\":\"open\",\"angle\":" + String(_servo.currentAngle()) + "}";
    _sendJson(200, json);
}

void ApiManager::_handleServoClose() {
    _servo.close();
    String json = "{\"status\":\"closed\",\"angle\":" + String(_servo.currentAngle()) + "}";
    _sendJson(200, json);
}

void ApiManager::_handleServoStatus() {
    String status = _servo.isOpen() ? "open" : "closed";
    String json = "{";
    json += "\"status\":\"" + status + "\",";
    json += "\"angle\":" + String(_servo.currentAngle()) + ",";
    json += "\"time\":\"" + _rtc.getTimeString() + "\",";
    json += "\"date\":\"" + _rtc.getDateString() + "\"";
    json += "}";
    _sendJson(200, json);
}

void ApiManager::_handleScheduleGet() {
    uint8_t filterDay = 255;
    if (_server.hasArg("day")) {
        int d = _server.arg("day").toInt();
        if (d >= 0 && d <= 6) filterDay = (uint8_t)d;
    }
    _sendJson(200, _schedule.toJson(filterDay));
}

void ApiManager::_handleScheduleAdd() {
    if (!_server.hasArg("plain")) {
        _sendJson(400, "{\"error\":\"no body\"}");
        return;
    }

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, _server.arg("plain"));
    if (err) {
        _sendJson(400, "{\"error\":\"bad json\"}");
        return;
    }

    if (!doc["day"].is<int>() || !doc["hour"].is<int>() || !doc["minute"].is<int>() || !doc["type"].is<const char*>()) {
        _sendJson(400, "{\"error\":\"day, hour, minute, type required\"}");
        return;
    }

    int d = doc["day"].as<int>();
    int h = doc["hour"].as<int>();
    int m = doc["minute"].as<int>();
    String t = doc["type"].as<String>();

    ScheduleManager::Type type;
    if      (t == "open")  type = ScheduleManager::Type::OPEN;
    else if (t == "close") type = ScheduleManager::Type::CLOSE;
    else {
        _sendJson(400, "{\"error\":\"type must be open|close\"}");
        return;
    }

    int duration = doc["duration"] | 0;
    if (!_schedule.add((uint8_t)d, (uint8_t)h, (uint8_t)m, type, (uint16_t)duration)) {
        _sendJson(409, "{\"error\":\"duplicate or invalid\"}");
        return;
    }

    if (!_schedule.add((uint8_t)d, (uint8_t)h, (uint8_t)m, type)) {
        _sendJson(409, "{\"error\":\"duplicate or invalid\"}");
        return;
    }
    _sendJson(200, _schedule.toJson());
}

void ApiManager::_handleScheduleDelete() {
    String idStr = _server.pathArg(0);
    if (idStr.length() == 0) {
        _sendJson(400, "{\"error\":\"no id\"}");
        return;
    }

    uint16_t id = (uint16_t)idStr.toInt();
    if (!_schedule.remove(id)) {
        _sendJson(404, "{\"error\":\"not found\"}");
        return;
    }
    _sendJson(200, _schedule.toJson());
}

void ApiManager::_handleAutopilotGet() {
    String json = "{\"enabled\":" + String(_autopilot ? "true" : "false") + "}";
    _sendJson(200, json);
}

void ApiManager::_handleAutopilotPost() {
    if (!_server.hasArg("plain")) {
        _sendJson(400, "{\"error\":\"no body\"}");
        return;
    }

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, _server.arg("plain"));
    if (err) {
        _sendJson(400, "{\"error\":\"bad json\"}");
        return;
    }

    _autopilot = doc["enabled"] | false;
    
    Serial.printf("[API] Автопилот: %s\n", _autopilot ? "ВКЛ" : "ВЫКЛ");
    _sendJson(200, "{\"status\":\"ok\"}");
}

void ApiManager::_registerRoutes() {
    _server.on("/api/status",       HTTP_GET, [this]() { _handleStatus(); });
    _server.on("/api/servo/open",   HTTP_GET, [this]() { _handleServoOpen(); });
    _server.on("/api/servo/close",  HTTP_GET, [this]() { _handleServoClose(); });
    _server.on("/api/servo/status", HTTP_GET, [this]() { _handleServoStatus(); });

    _server.on("/api/schedule", HTTP_GET,  [this]() { _handleScheduleGet(); });
    _server.on("/api/schedule", HTTP_POST, [this]() { _handleScheduleAdd(); });
    _server.on(UriBraces("/api/schedule/{}"), HTTP_DELETE, [this]() { _handleScheduleDelete(); });

    _server.on("/api/autopilot", HTTP_GET,  [this]() { _handleAutopilotGet(); });
    _server.on("/api/autopilot", HTTP_POST, [this]() { _handleAutopilotPost(); });
    _server.on("/api/stats", HTTP_GET, [this]() { _handleStats(); });
}

void ApiManager::_handleStats() {
    unsigned long ms = _servo.getTodayWateringMs();
    unsigned long totalMinutes = ms / 60000;
    unsigned long hours = totalMinutes / 60;
    unsigned long mins = totalMinutes % 60;

    String json = "{";
    json += "\"todayMs\":" + String(ms) + ",";
    json += "\"todayMinutes\":" + String(totalMinutes) + ",";
    json += "\"hours\":" + String(hours) + ",";
    json += "\"minutes\":" + String(mins);
    json += "}";
    _sendJson(200, json);
}