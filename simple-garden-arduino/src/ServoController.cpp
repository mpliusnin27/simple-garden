#include "ServoController.h"

ServoController::ServoController(const Config& cfg)
    : _cfg(cfg), _currentAngle(cfg.initialAngle), _currentMode(Mode::HIGH_PRESSURE) 
{
    // По умолчанию считаем, что изначальный угол соответствует сильному напору,
    // если только в конфиге не задано иное.
    if (_cfg.angleOpen == 30) _currentMode = Mode::LOW_PRESSURE;
    else if (_cfg.angleOpen == 60) _currentMode = Mode::MEDIUM_PRESSURE;
    else _currentMode = Mode::HIGH_PRESSURE;
}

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

void ServoController::setMode(Mode mode) {
    _currentMode = mode;
    _cfg.angleOpen = _modeToAngle(mode);
    // Если кран уже открыт, сразу применяем новый угол
    if (isOpen()) {
        open();
    }
}

void ServoController::setMode(int angle) {
    if (angle <= 30)      setMode(Mode::LOW_PRESSURE);
    else if (angle <= 60) setMode(Mode::MEDIUM_PRESSURE);
    else                  setMode(Mode::HIGH_PRESSURE);
}

ServoController::Mode ServoController::getMode() const {
    return _currentMode;
}

int ServoController::_modeToAngle(Mode mode) const {
    switch (mode) {
        case Mode::LOW_PRESSURE:    return 30;
        case Mode::MEDIUM_PRESSURE: return 60;
        case Mode::HIGH_PRESSURE:   return 90;
        default:           return 90;
    }
}

int ServoController::currentAngle() const {
    return _currentAngle;
}

bool ServoController::isOpen() const {
    return _currentAngle == _cfg.angleOpen;
}