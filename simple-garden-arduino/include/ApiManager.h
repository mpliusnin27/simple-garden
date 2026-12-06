#ifndef API_MANAGER_H
#define API_MANAGER_H

#include <Arduino.h>
#include <WebServer.h>
#include "ServoController.h"
#include "RtcManager.h"
#include "ScheduleManager.h"

class ApiManager {
public:
    ApiManager(uint16_t port, ServoController& servo, RtcManager& rtc, ScheduleManager& schedule);

    void begin();
    void handleClient();

    bool isAutopilotEnabled() const { return _autopilot; }

private:
    WebServer _server;
    ServoController& _servo;
    RtcManager&      _rtc;
    ScheduleManager& _schedule;
    uint32_t _bootMillis;
    bool _autopilot = false;

    void _registerRoutes();
    void _sendJson(int code, const String& body);

    void _handleStatus();
    void _handleServoOpen();
    void _handleServoClose();
    void _handleServoStatus();

    void _handleScheduleGet();
    void _handleScheduleAdd();
    void _handleScheduleDelete();

    void _handleAutopilotGet();
    void _handleAutopilotPost();

    void _handleStats();
};

#endif // API_MANAGER_H