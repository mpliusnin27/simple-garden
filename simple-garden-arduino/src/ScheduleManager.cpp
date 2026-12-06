#include "ScheduleManager.h"
#include <ArduinoJson.h>

static const char* NVS_NS  = "garden";
static const char* NVS_KEY = "schedule";
static const size_t MAX_EVENTS = 32;

ScheduleManager::ScheduleManager(ServoController& servo, RtcManager& rtc)
    : _servo(servo), _rtc(rtc) {}

void ScheduleManager::begin() {
    if (!_prefs.begin(NVS_NS, false)) {
        Serial.println("[Schedule] NVS не открылся, работаем без сохранения");
        return;
    }
    _load();
    Serial.printf("[Schedule] загружено событий: %u\n", (unsigned)_events.size());
}

void ScheduleManager::loop() {
    if (millis() - _lastCheckMs < 1000) return;
    _lastCheckMs = millis();

    if (_activeEventId != 0 && millis() >= _wateringEndMs) {
        Serial.printf("[Schedule] AUTO CLOSE (id=%u)\n", _activeEventId);
        _servo.close();
        _activeEventId = 0;
    }

    if (_isAutopilotOn && !_isAutopilotOn()) return;

    DateTime now = _rtc.now();
    if (now.year() < 2024) return;

    int currentDay = (now.dayOfTheWeek() == 0) ? 6 : (now.dayOfTheWeek() - 1);
    int minuteOfDay = now.hour() * 60 + now.minute();
    if (minuteOfDay == _lastCheckedMinute) return;
    _lastCheckedMinute = minuteOfDay;

    for (const auto& e : _events) {
        if (!e.enabled) continue;
        if (e.day != currentDay) continue;
        if (e.hour != now.hour() || e.minute != now.minute()) continue;

        if (e.type == Type::OPEN) {
            Serial.printf("[Schedule] OPEN (id=%u)\n", e.id);
            _servo.open();
            if (e.duration > 0) {
                _activeEventId = e.id;
                _wateringEndMs = millis() + (e.duration * 60000UL);
            }
        } else {
            Serial.printf("[Schedule] CLOSE (id=%u)\n", e.id);
            _servo.close();
            _activeEventId = 0;
        }
        break;
    }
}

bool ScheduleManager::add(uint8_t day, uint8_t hour, uint8_t minute, Type type, uint16_t duration) {
    if (day > 6 || hour > 23 || minute > 59) return false;
    if (_events.size() >= MAX_EVENTS) return false;

    for (const auto& e : _events) {
        if (e.day == day && e.hour == hour && e.minute == minute && e.type == type) return false;
    }

    Event ev{ _nextId(), day, hour, minute, type, duration, true };
    _events.push_back(ev);
    if (!_save()) {
        _events.pop_back();
        return false;
    }
    return true;
}

bool ScheduleManager::remove(uint16_t id) {
    for (auto it = _events.begin(); it != _events.end(); ++it) {
        if (it->id == id) {
            Event backup = *it;
            size_t idx = (size_t)(it - _events.begin());
            _events.erase(it);
            if (!_save()) {
                _events.insert(_events.begin() + idx, backup);
                return false;
            }
            return true;
        }
    }
    return false;
}

void ScheduleManager::clear() {
    _events.clear();
    _save();
}

uint16_t ScheduleManager::_nextId() const {
    uint16_t maxId = 0;
    for (const auto& e : _events) if (e.id > maxId) maxId = e.id;
    return maxId + 1;
}

String ScheduleManager::toJson(uint8_t filterDay) const {
    JsonDocument doc;
    JsonArray arr = doc.to<JsonArray>();
    for (const auto& e : _events) {
        if (filterDay != 255 && e.day != filterDay) continue;
        JsonObject o = arr.add<JsonObject>();
        o["id"]      = e.id;
        o["day"]     = e.day;
        o["hour"]    = e.hour;
        o["minute"]  = e.minute;
        o["type"]    = (e.type == Type::OPEN) ? "open" : "close";
        o["duration"] = e.duration;
        o["enabled"] = e.enabled;
    }
    String out;
    serializeJson(doc, out);
    return out;
}

bool ScheduleManager::_save() {
    String json = toJson(255);
    size_t written = _prefs.putString(NVS_KEY, json);
    if (written == 0) {
        Serial.println("[Schedule] ошибка записи в NVS");
        return false;
    }
    return true;
}

void ScheduleManager::_load() {
    _events.clear();
    String json = _prefs.getString(NVS_KEY, "[]");
    if (json.length() < 2) return;

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, json);
    if (err) {
        Serial.printf("[Schedule] NVS JSON ошибка: %s\n", err.c_str());
        return;
    }

    JsonArray arr = doc.as<JsonArray>();
    for (JsonObject o : arr) {
        Event e{};
        e.id      = o["id"]      | 0;
        e.day     = o["day"]     | 0;
        e.hour    = o["hour"]    | 255;
        e.minute  = o["minute"]  | 255;
        e.duration = o["duration"] | 0;
        e.enabled = o["enabled"] | false;

        String t = o["type"] | "";
        if (t != "open" && t != "close") continue;
        e.type = (t == "open") ? Type::OPEN : Type::CLOSE;

        if (e.day <= 6 && e.hour <= 23 && e.minute <= 59 && _events.size() < MAX_EVENTS) {
            _events.push_back(e);
        }
    }
}