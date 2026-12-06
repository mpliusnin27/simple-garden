#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include <Preferences.h>

class ServoController {
public:
    struct Config {
        uint8_t pin;
        uint8_t openAngle;
        uint8_t closeAngle;
        uint8_t defaultAngle;
        Config(uint8_t p, uint8_t oa, uint8_t ca, uint8_t da)
            : pin(p), openAngle(oa), closeAngle(ca), defaultAngle(da) {}
    };

    ServoController(const Config& cfg);
    void begin();

    void open();
    void close();
    bool isOpen() const { return _isOpen; }
    uint8_t currentAngle() const { return _currentAngle; }

    unsigned long getTodayWateringMs() const;
    void resetTodayStats();

private:
    Config _cfg;
    Servo _servo;
    bool _isOpen;
    uint8_t _currentAngle;

    Preferences _prefs;
    unsigned long _todayMs;
    unsigned long _sessionStartMs;
    uint32_t _lastSavedDay;

    void _saveStats();
    void _loadStats();
    void _checkDayChange();
};

#endif // SERVO_CONTROLLER_H