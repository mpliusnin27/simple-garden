#include "WifiManager.h"

WifiManager::WifiManager(uint32_t timeoutPerNetworkMs, uint32_t retryCycleDelayMs)
    : _timeoutPerNetworkMs(timeoutPerNetworkMs),
      _retryCycleDelayMs(retryCycleDelayMs) {}

bool WifiManager::connect() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect(true);
    delay(100);

    for (size_t i = 0; i < WIFI_NETWORKS_COUNT; ++i) {
        if (_tryConnect(WIFI_NETWORKS[i])) {
            _printNetworkInfo();
            return true;
        }
    }
    return false;
}

void WifiManager::maintain() {
    if (millis() - _lastCheckMs < 10000) return;
    _lastCheckMs = millis();

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[WiFi] Связь потеряна, переподключение...");
        while (!connect()) {
            Serial.printf("[WiFi] Повтор через %lu c...\n",
                          (unsigned long)(_retryCycleDelayMs / 1000));
            delay(_retryCycleDelayMs);
        }
    }
}

bool WifiManager::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

IPAddress WifiManager::localIP() const {
    return WiFi.localIP();
}

String WifiManager::ssid() const {
    return WiFi.SSID();
}

bool WifiManager::_tryConnect(const WifiNetwork& net) {
    Serial.printf("[WiFi] Подключение к \"%s\"", net.ssid);
    WiFi.begin(net.ssid, net.password);

    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > _timeoutPerNetworkMs) {
            Serial.println(" таймаут");
            WiFi.disconnect(true);
            return false;
        }
        delay(300);
        Serial.print(".");
    }
    Serial.println(" OK");
    return true;
}

void WifiManager::_printNetworkInfo() const {
    Serial.printf("SSID: %s\n", WiFi.SSID().c_str());
    Serial.printf("IP: %s\n", WiFi.localIP().toString().c_str());
}