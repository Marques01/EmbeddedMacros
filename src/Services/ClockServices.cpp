#include "ClockServices.h"
#include <cstdio>
#include <cstring>

bool ClockServices::isValidTime(const char* timeBuffer)
{
    if (timeBuffer == nullptr || strlen(timeBuffer) != 8)
        return false;

    if (timeBuffer[2] != ':' || timeBuffer[5] != ':')
        return false;

    for (int i = 0; i < 8; i++)
    {
        if (i == 2 || i == 5)
            continue;

        if (timeBuffer[i] < '0' || timeBuffer[i] > '9')
            return false;
    }

    int h = (timeBuffer[0] - '0') * 10 +
            (timeBuffer[1] - '0');

    int m = (timeBuffer[3] - '0') * 10 +
            (timeBuffer[4] - '0');

    int s = (timeBuffer[6] - '0') * 10 +
            (timeBuffer[7] - '0');

    return h <= 23 && m <= 59 && s <= 59;
}

bool ClockServices::setCurrentTimeBuffer(const char* timeBuffer)
{
    if (!isValidTime(timeBuffer))
        return false;

    hours = (timeBuffer[0] - '0') * 10 +
            (timeBuffer[1] - '0');

    minutes = (timeBuffer[3] - '0') * 10 +
              (timeBuffer[4] - '0');

    seconds = (timeBuffer[6] - '0') * 10 +
              (timeBuffer[7] - '0');

    lastUpdate = millis();
    initialized = true;

    return true;
}

void ClockServices::incrementSecond()
{
    seconds++;

    if (seconds >= 60)
    {
        seconds = 0;
        minutes++;
    }

    if (minutes >= 60)
    {
        minutes = 0;
        hours++;
    }

    if (hours >= 24)
        hours = 0;
}

void ClockServices::update()
{
    if (!initialized)
        return;

    unsigned long now = millis();

    while (now - lastUpdate >= 1000)
    {
        lastUpdate += 1000;
        incrementSecond();
    }
}

const char* ClockServices::getCurrentTimeBuffer() const
{
    static char timeBuffer[9];

    snprintf(
        timeBuffer,
        sizeof(timeBuffer),
        "%02u:%02u:%02u",
        (unsigned int)hours,
        (unsigned int)minutes,
        (unsigned int)seconds
    );

    return timeBuffer;
}