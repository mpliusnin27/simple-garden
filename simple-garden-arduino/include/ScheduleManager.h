#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>
#include <vector>
#include <Preferences.h>
#include "ServoController.h"
#include "RtcManager.h"
#include <functional>

class ScheduleManager {
public:
    enum class Type : uint8_t { OPEN = 0, CLOSE = 1 };

struct Event {
    uint16_t id;
    uint8_t  day;
    uint8_t  hour;
    uint8_t  minute;
    Type     type;
    uint16_t duration;
    bool     enabled;
};

    ScheduleManager(ServoController& servo, RtcManager& rtc);

    void setAutopilotCallback(std::function<bool()> cb) { _isAutopilotOn = cb; }

    void begin();
    void loop();

    bool add(uint8_t day, uint8_t hour, uint8_t minute, Type type, uint16_t duration = 0);
    bool remove(uint16_t id);
    void clear();

    const std::vector<Event>& events() const { return _events; }
    String toJson(uint8_t filterDay = 255) const;

private:
    ServoController& _servo;
    RtcManager&      _rtc;
    std::vector<Event> _events;
    Preferences      _prefs;

    std::function<bool()> _isAutopilotOn = nullptr;
    int      _lastCheckedMinute = -1;
    uint32_t _lastCheckMs       = 0;

    uint16_t _nextId() const;
    bool     _save();
    void     _load();

    uint32_t _wateringEndMs = 0;
    uint16_t _activeEventId = 0;
};

#endif // SCHEDULE_MANAGER_H