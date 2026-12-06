#include "ServoController.h"
#include <time.h>

ServoController::ServoController(const Config& cfg)
    : _cfg(cfg), _isOpen(false), _currentAngle(cfg.defaultAngle),
      _todayMs(0), _sessionStartMs(0), _lastSavedDay(0) {}

void ServoController::begin() {
    _servo.attach(_cfg.pin);
    _servo.write(_cfg.closeAngle);
    _isOpen = false;
    _currentAngle = _cfg.closeAngle;

    _prefs.begin("servo_stats", false);
    _loadStats();
}

void ServoController::open() {
    if (_isOpen) return;
    _checkDayChange();
    _isOpen = true;
    _sessionStartMs = millis();
    _servo.write(_cfg.openAngle);
    _currentAngle = _cfg.openAngle;
    Serial.println("[Servo] OPEN");
}

void ServoController::close() {
    if (!_isOpen) return;
    _isOpen = false;
    unsigned long sessionMs = millis() - _sessionStartMs;
    _todayMs += sessionMs;
    _servo.write(_cfg.closeAngle);
    _currentAngle = _cfg.closeAngle;
    _saveStats();
    Serial.printf("[Servo] CLOSE, +%lu ms, total today: %lu ms\n", sessionMs, _todayMs);
}

unsigned long ServoController::getTodayWateringMs() const {
    unsigned long total = _todayMs;
    if (_isOpen) {
        total += (millis() - _sessionStartMs);
    }
    return total;
}

void ServoController::resetTodayStats() {
    _todayMs = 0;
    _sessionStartMs = millis();
    _saveStats();
}

void ServoController::_saveStats() {
    _prefs.putULong("todayMs", _todayMs);
    _prefs.putUInt("lastDay", _lastSavedDay);
}

void ServoController::_loadStats() {
    _todayMs = _prefs.getULong("todayMs", 0);
    _lastSavedDay = _prefs.getUInt("lastDay", 0);
}

void ServoController::_checkDayChange() {
    time_t now = time(nullptr);
    struct tm* timeinfo = localtime(&now);
    uint32_t today = timeinfo->tm_yday;

    if (_lastSavedDay != today) {
        _todayMs = 0;
        _lastSavedDay = today;
        _saveStats();
        Serial.println("[Servo] Новый день, статистика сброшена");
    }
}