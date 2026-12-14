#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>

class ServoController {
public:
    // Режимы напора
    enum class Mode : uint8_t {
        LOW_PRESSURE = 0,     // Слабый
        MEDIUM_PRESSURE = 1,  // Средний
        HIGH_PRESSURE = 2     // Сильный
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

    void begin(); // attach + начальное положение
    void open();
    void close();
    void writeAngle(int angle);

    // Управление режимом (углом открытия)
    void setMode(Mode mode);
    void setMode(int angle); // Альтернативный вариант, если передают сразу угол
    Mode getMode() const;

    int currentAngle() const;
    bool isOpen() const;
    const Config& config() const { return _cfg; }

private:
    Config _cfg;
    Servo _servo;
    int _currentAngle;
    Mode _currentMode;
    
    // Вспомогательный метод для перевода Mode в угол
    int _modeToAngle(Mode mode) const;
};

#endif // SERVO_CONTROLLER_H