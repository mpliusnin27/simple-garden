#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include "config.h"

class WifiManager {
public:
    WifiManager(uint32_t timeoutPerNetworkMs = 10000,
                uint32_t retryCycleDelayMs  = 5000);

    // Возвращает true, если подключились хотя бы к одной сети
    bool connect();

    // Проверяет связь и переподключается при потере
    // Вызывать из loop()
    void maintain();

    bool isConnected() const;
    IPAddress localIP() const;
    String ssid() const;

private:
    uint32_t _timeoutPerNetworkMs;
    uint32_t _retryCycleDelayMs;
    uint32_t _lastCheckMs = 0;

    bool _tryConnect(const WifiNetwork& net);
    void _printNetworkInfo() const;
};

#endif // WIFI_MANAGER_H