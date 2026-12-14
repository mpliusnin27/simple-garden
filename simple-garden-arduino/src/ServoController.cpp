#include "ServoController.h"

ServoController::ServoController(const Config& cfg)
    : _cfg(cfg),
      _currentAngle(cfg.initialAngle),
      _isOpen(false),
      _currentMode(Mode::HIGH_PRESSURE)
{
    if (_cfg.angleOpen == 30)      _currentMode = Mode::LOW_PRESSURE;
    else if (_cfg.angleOpen == 60) _currentMode = Mode::MEDIUM_PRESSURE;
    else                           _currentMode = Mode::HIGH_PRESSURE;
}

void ServoController::begin() {
    _servo.attach(_cfg.pin);
    _servo.write(_cfg.angleClose);
    _isOpen = false;
    _currentAngle = _cfg.angleClose;
    Serial.println("[Servo] begin, close angle");
}

void ServoController::open() {
    if (_isOpen) return;
    _isOpen = true;
    int angle = _modeToAngle(_currentMode);
    _currentAngle = angle;
    _servo.write(angle);
    Serial.printf("[Servo] OPEN, mode=%d, angle=%d\n", (int)_currentMode, angle);
}

void ServoController::close() {
    if (!_isOpen) return;
    _isOpen = false;
    _currentAngle = _cfg.angleClose;
    _servo.write(_cfg.angleClose);
    Serial.println("[Servo] CLOSE");
}

void ServoController::writeAngle(int angle) {
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;
    _currentAngle = angle;
    _servo.write(angle);
}

void ServoController::setMode(Mode mode) {
    _currentMode = mode;
    _cfg.angleOpen = _modeToAngle(mode);
    if (_isOpen) {
        // Если кран уже открыт — сразу применяем новый угол
        _currentAngle = _cfg.angleOpen;
        _servo.write(_cfg.angleOpen);
    }
}

void ServoController::setMode(int angle) {
    if (angle <= 30)       setMode(Mode::LOW_PRESSURE);
    else if (angle <= 60)  setMode(Mode::MEDIUM_PRESSURE);
    else                   setMode(Mode::HIGH_PRESSURE);
}

ServoController::Mode ServoController::getMode() const {
    return _currentMode;
}

int ServoController::_modeToAngle(Mode mode) const {
    switch (mode) {
        case Mode::LOW_PRESSURE:    return 30;
        case Mode::MEDIUM_PRESSURE: return 60;
        case Mode::HIGH_PRESSURE:   return 90;
        default:                    return 90;
    }
}

int ServoController::currentAngle() const {
    return _currentAngle;
}

bool ServoController::isOpen() const {
    return _isOpen;
}