#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include <Arduino.h>
#include <RTClib.h>

class RtcManager {
public:
    RtcManager();
    bool begin();
    
    // Синхронизация с NTP
    void syncWithNtp(const char* ntpServer = "pool.ntp.org", long gmtOffset = 3 * 3600);
    
    // Получить текущее время как строку для JSON
    String getTimeString();
    String getDateString();

private:
    RTC_DS3231 _rtc;
    bool _isRunning;
};

#endif // RTC_MANAGER_H