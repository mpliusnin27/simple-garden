#include <Arduino.h>
#include "WifiManager.h"
#include "ServoController.h"
#include "ApiManager.h"
#include "RtcManager.h"

// Железо
static const ServoController::Config SERVO_CFG = ServoController::Config(18, 90, 0, 0);

// Глобальные объекты
WifiManager wifi;
ServoController servo(SERVO_CFG);
RtcManager rtc;
ApiManager api(80, servo, rtc);

void setup() {
    Serial.begin(115200);
    delay(300);
    Serial.println("\n=== Simple Garden ===");

    servo.begin();
    rtc.begin();

    while (!wifi.connect()) {
        Serial.println("[WiFi] Нет сети, повтор через 5 с...");
        delay(5000);
    }

    rtc.syncWithNtp();
    api.begin();
}

void loop() {
    wifi.maintain();
    api.handleClient();
}