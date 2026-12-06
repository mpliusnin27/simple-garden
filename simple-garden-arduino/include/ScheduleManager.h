#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>
#include <vector>
#include <Preferences.h>
#include "ServoController.h"
#include "RtcManager.h"

class ScheduleManager {
public:
    enum class Type : uint8_t { OPEN = 0, CLOSE = 1 };

    struct Event {
        uint16_t id;
        uint8_t  hour;
        uint8_t  minute;
        Type     type;
        bool     enabled;
    };

    ScheduleManager(ServoController& servo, RtcManager& rtc);

    void begin();
    void loop();

    bool add(uint8_t hour, uint8_t minute, Type type);
    bool remove(uint16_t id);
    void clear();

    const std::vector<Event>& events() const { return _events; }
    String toJson() const;

private:
    ServoController& _servo;
    RtcManager&      _rtc;
    std::vector<Event> _events;
    Preferences      _prefs;

    int      _lastCheckedMinute = -1;
    uint32_t _lastCheckMs       = 0;

    uint16_t _nextId() const;
    bool     _save();
    void     _load();
};

#endif // SCHEDULE_MANAGER_H