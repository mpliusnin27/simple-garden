#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include <Preferences.h>

class ServoController {
public:
    enum class Mode : uint8_t {
        LOW_PRESSURE = 0,
        MEDIUM_PRESSURE = 1,
        HIGH_PRESSURE = 2
    };

    struct Config {
        int pin;
        int angleOpen;
        int angleClose;
        int initialAngle;

        Config(int p = 18, int open = 90, int close = 0, int initial = 0)
            : pin(p), angleOpen(open), angleClose(close), initialAngle(initial) {}
    };

    explicit ServoController(const Config& cfg);

    void begin();
    void open();
    void close();
    void writeAngle(int angle);

    void setMode(Mode mode);
    void setMode(int angle);
    Mode getMode() const;

    int currentAngle() const;
    bool isOpen() const;
    const Config& config() const { return _cfg; }

    // Статистика полива
    unsigned long getTodayWateringMs() const;
    void resetTodayStats();

private:
    Config _cfg;
    Servo _servo;
    int _currentAngle;
    Mode _currentMode;
    bool _isOpen;

    Preferences _prefs;
    unsigned long _todayMs;
    unsigned long _sessionStartMs;
    uint32_t _lastSavedDay;

    int _modeToAngle(Mode mode) const;

    void _saveStats();
    void _loadStats();
    void _checkDayChange();
};

#endif // SERVO_CONTROLLER_H