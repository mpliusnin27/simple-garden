#include "ScheduleManager.h"
#include <ArduinoJson.h>
#include <cstring>

static const char* NVS_NS  = "garden";
static const char* NVS_KEY = "schedule";
static const size_t MAX_EVENTS = 32;

ScheduleManager::ScheduleManager(ServoController& servo, RtcManager& rtc)
    : _servo(servo), _rtc(rtc) {}

void ScheduleManager::begin() {
    if (!_prefs.begin(NVS_NS, false)) {
        Serial.println("[Schedule] NVS не открылся");
        return;
    }
    _load();
    Serial.printf("[Schedule] загружено событий: %u\n", (unsigned)_events.size());
}

void ScheduleManager::loop() {
    if (millis() - _lastCheckMs < 1000) return;
    _lastCheckMs = millis();

    if (_activeEventId != 0 && millis() >= _wateringEndMs) {
        _servo.close();
        _activeEventId = 0;
    }

    if (_isAutopilotOn && !_isAutopilotOn()) return;

    DateTime now = _rtc.now();
    if (now.year() < 2024) return;

    uint32_t todayDate = (uint32_t)now.year() * 10000UL + now.month() * 100UL + now.day();
    int minuteOfDay = now.hour() * 60 + now.minute();
    if (minuteOfDay == _lastCheckedMinute) return;
    _lastCheckedMinute = minuteOfDay;

    for (const auto& e : _events) {
        if (!e.enabled) continue;
        if (e.date != todayDate) continue;
        if (e.hour != now.hour() || e.minute != now.minute()) continue;

        if (e.type == Type::OPEN) {
            if (e.mode == Mode::LOW_PRESSURE)    _servo.setMode(30);
            if (e.mode == Mode::MEDIUM_PRESSURE) _servo.setMode(60);
            if (e.mode == Mode::HIGH_PRESSURE)   _servo.setMode(90);
            _servo.open();
            if (e.duration > 0) {
                _activeEventId = e.id;
                _wateringEndMs = millis() + (e.duration * 60000UL);
            }
        } else {
            _servo.close();
            _activeEventId = 0;
        }
        break;
    }
}

bool ScheduleManager::add(uint32_t date, uint8_t hour, uint8_t minute, uint16_t duration,
                          const char* name, Mode mode, Type type) {
    if (date == 0 || hour > 23 || minute > 59) return false;
    if (_events.size() >= MAX_EVENTS) return false;

    for (const auto& e : _events) {
        if (e.date == date && e.hour == hour && e.minute == minute && e.type == type) return false;
    }

    Event ev{};
    ev.id = _nextId();
    ev.date = date;
    ev.hour = hour;
    ev.minute = minute;
    ev.duration = duration;
    strncpy(ev.name, name, sizeof(ev.name) - 1);
    ev.name[sizeof(ev.name) - 1] = '\0';
    ev.mode = mode;
    ev.type = type;
    ev.enabled = true;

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

String ScheduleManager::toJson(uint32_t filterDate) const {
    JsonDocument doc;
    JsonArray arr = doc.to<JsonArray>();
    for (const auto& e : _events) {
        if (filterDate != 0 && e.date != filterDate) continue;
        JsonObject o = arr.add<JsonObject>();
        o["id"]       = e.id;
        o["date"]     = e.date;
        o["hour"]     = e.hour;
        o["minute"]   = e.minute;
        o["duration"] = e.duration;
        o["name"]     = e.name;
        o["mode"]     = (int)e.mode;
        o["type"]     = (e.type == Type::OPEN) ? "open" : "close";
        o["enabled"]  = e.enabled;
    }
    String out;
    serializeJson(doc, out);
    return out;
}

bool ScheduleManager::_save() {
    return _prefs.putString(NVS_KEY, toJson(0)) > 0;
}

void ScheduleManager::_load() {
    _events.clear();
    String json = _prefs.getString(NVS_KEY, "[]");
    if (json.length() < 2) return;

    JsonDocument doc;
    if (deserializeJson(doc, json)) return;

    for (JsonObject o : doc.as<JsonArray>()) {
        Event e{};
        e.id       = o["id"]       | 0;
        e.date     = o["date"]     | 0;
        e.hour     = o["hour"]     | 255;
        e.minute   = o["minute"]   | 255;
        e.duration = o["duration"] | 45;
        e.mode     = (Mode)(o["mode"] | 2);
        e.enabled  = o["enabled"]  | false;

        String nameStr = o["name"] | "Полив";
        strncpy(e.name, nameStr.c_str(), sizeof(e.name) - 1);
        e.name[sizeof(e.name) - 1] = '\0';

        String t = o["type"] | "";
        if (t == "open") e.type = Type::OPEN;
        else if (t == "close") e.type = Type::CLOSE;
        else continue;

        if (e.date > 0 && e.hour <= 23 && e.minute <= 59 && _events.size() < MAX_EVENTS) {
            _events.push_back(e);
        }
    }
}