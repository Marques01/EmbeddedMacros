#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include "../Services/MusicServices.h"
#include "../Services/ClockServices.h"
#include "../Services/SystemOSInformationServices.h"

class SerialManager
{
private:
    Stream& serialPort;

    MusicServices& musicServices;
    ClockServices& clockServices;
    SystemOSInformationServices& systemServices;

    char buffer[256];
    size_t bufferIndex = 0;
    bool bufferOverflow = false;

    void processMessage();
    void processMusic(JsonDocument& doc);
    void processClock(JsonDocument& doc);
    void processSystem(JsonDocument& doc);

public:
    SerialManager(
        Stream& serial,
        MusicServices& music,
        ClockServices& clock,
        SystemOSInformationServices& system
    );

    void update();
};