#ifndef SCHEDULE_MANAGER_H
#define SCHEDULE_MANAGER_H

#include <Arduino.h>
#include <vector>
#include <Preferences.h>
#include <functional>
#include "ServoController.h"
#include "RtcManager.h"

class ScheduleManager {
public:
    enum class Type : uint8_t { OPEN = 0, CLOSE = 1 };
    enum class Mode : uint8_t {
        LOW_PRESSURE = 0,
        MEDIUM_PRESSURE = 1,
        HIGH_PRESSURE = 2
    };

    struct Event {
        uint16_t id;
        uint32_t date;     // YYYYMMDD (например, 20261214)
        uint8_t  hour;
        uint8_t  minute;
        uint16_t duration;
        char     name[32];
        Mode     mode;
        Type     type;
        bool     enabled;
    };

    ScheduleManager(ServoController& servo, RtcManager& rtc);

    void setAutopilotCallback(std::function<bool()> cb) { _isAutopilotOn = cb; }

    void begin();
    void loop();

    bool add(uint32_t date, uint8_t hour, uint8_t minute, uint16_t duration,
             const char* name, Mode mode, Type type);
    bool remove(uint16_t id);
    void clear();

    const std::vector<Event>& events() const { return _events; }
    String toJson(uint32_t filterDate = 0) const;

private:
    ServoController& _servo;
    RtcManager&      _rtc;
    std::vector<Event> _events;
    Preferences      _prefs;

    std::function<bool()> _isAutopilotOn = nullptr;
    int      _lastCheckedMinute = -1;
    uint32_t _lastCheckMs       = 0;

    uint32_t _wateringEndMs = 0;
    uint16_t _activeEventId = 0;

    uint16_t _nextId() const;
    bool     _save();
    void     _load();
};

#endif // SCHEDULE_MANAGER_H