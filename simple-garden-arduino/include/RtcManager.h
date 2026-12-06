#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include <Arduino.h>
#include <RTClib.h>

class RtcManager {
public:
    RtcManager();
    bool begin();

    void syncWithNtp(const char* ntpServer = "pool.ntp.org", long gmtOffset = 3 * 3600);

    DateTime now();

    String getTimeString();
    String getDateString();

private:
    RTC_DS3231 _rtc;
    bool _isRunning;
};

#endif // RTC_MANAGER_H