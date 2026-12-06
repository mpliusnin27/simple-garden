#include "RtcManager.h"
#include <time.h>

RtcManager::RtcManager() : _isRunning(false) {}

bool RtcManager::begin() {
    if (!_rtc.begin()) {
        Serial.println("[RTC] DS3231 не найден!");
        _isRunning = false;
        return false;
    }
    _isRunning = true;

    if (_rtc.lostPower()) {
        Serial.println("[RTC] Потеря питания, время сброшено (нужна синхронизация NTP)");
        _rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    Serial.println("[RTC] DS3231 готов");
    return true;
}

void RtcManager::syncWithNtp(const char* ntpServer, long gmtOffset) {
    if (!_isRunning) return;

    configTime(gmtOffset, 0, ntpServer);

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 10000)) {
        Serial.println("[RTC] Не удалось получить время NTP");
        return;
    }

    _rtc.adjust(DateTime(
        timeinfo.tm_year + 1900,
        timeinfo.tm_mon + 1,
        timeinfo.tm_mday,
        timeinfo.tm_hour,
        timeinfo.tm_min,
        timeinfo.tm_sec
    ));
    Serial.println("[RTC] Время синхронизировано с NTP");
}

DateTime RtcManager::now() {
    return _rtc.now();
}

String RtcManager::getTimeString() {
    if (!_isRunning) return "--:--:--";
    DateTime t = _rtc.now();
    char buf[9];
    sprintf(buf, "%02d:%02d:%02d", t.hour(), t.minute(), t.second());
    return String(buf);
}

String RtcManager::getDateString() {
    if (!_isRunning) return "----.--.--";
    DateTime t = _rtc.now();
    char buf[11];
    sprintf(buf, "%04d-%02d-%02d", t.year(), t.month(), t.day());
    return String(buf);
}