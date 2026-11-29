#include "ServoController.h"

ServoController::ServoController(const Config& cfg)
    : _cfg(cfg), _currentAngle(cfg.initialAngle) {}

void ServoController::begin() {
    _servo.attach(_cfg.pin);
    _servo.write(_cfg.initialAngle);
    _currentAngle = _cfg.initialAngle;
    Serial.printf("[Servo] pin=%d, initial=%d\n", _cfg.pin, _cfg.initialAngle);
}

void ServoController::open() {
    writeAngle(_cfg.angleOpen);
}

void ServoController::close() {
    writeAngle(_cfg.angleClose);
}

void ServoController::writeAngle(int angle) {
    if (angle < 0)   angle = 0;
    if (angle > 180) angle = 180;
    _servo.write(angle);
    _currentAngle = angle;
}

int ServoController::currentAngle() const {
    return _currentAngle;
}

bool ServoController::isOpen() const {
    return _currentAngle == _cfg.angleOpen;
}