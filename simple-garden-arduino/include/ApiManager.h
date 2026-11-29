#ifndef API_MANAGER_H
#define API_MANAGER_H

#include <Arduino.h>
#include <WebServer.h>
#include "ServoController.h"
#include "RtcManager.h"

class ApiManager {
public:
    ApiManager(uint16_t port, ServoController& servo, RtcManager& rtc);

    void begin();
    void handleClient();

private:
    WebServer _server;
    ServoController& _servo;
    RtcManager& _rtc;

    void _registerRoutes();
    void _handleServoOpen();
    void _handleServoClose();
    void _handleServoStatus();
};

#endif // API_MANAGER_H