#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>

class ServoController {
public:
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

    int currentAngle() const;
    bool isOpen() const;
    const Config& config() const { return _cfg; }

private:
    Config _cfg;
    Servo _servo;
    int _currentAngle;
};

#endif // SERVO_CONTROLLER_H