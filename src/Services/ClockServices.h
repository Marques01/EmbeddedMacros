#pragma once

#include <Arduino.h>

class ClockServices
{
private:
    uint8_t hours = 0;
    uint8_t minutes = 0;
    uint8_t seconds = 0;

    unsigned long lastUpdate = 0;
    bool initialized = false;

    void incrementSecond();

public:
    bool setCurrentTimeBuffer(const char* timeBuffer);

    void update();

    const char* getCurrentTimeBuffer() const;

    bool isValidTime(const char* timeBuffer);
};