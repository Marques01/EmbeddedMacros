
#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "../Services/SystemOSInformationServices.h"
#include "background.h"

class SystemWidget
{
private:
    Adafruit_ILI9341& tft;
    SystemOSInformationServices& systemServices;

    int lastCPU = -1;
    int lastCPUTemperature = -999;

    int lastRAM = -1;

    int lastGPU = -1;
    int lastGPUTemperature = -999;

    int lastDisk = -1;

    int lastCPUBar = -1;
    int lastRAMBar = -1;
    int lastGPUBar = -1;
    int lastDiskBar = -1;

    void restoreBackgroundRect(
        int16_t x,
        int16_t y,
        int16_t w,
        int16_t h
    );

    void drawMetric(
        const char* label,
        int16_t y,
        uint8_t usage,
        int16_t temperature,
        bool showTemperature,
        int& lastValue,
        int& lastTemp,
        int& lastBar,
        uint16_t color
    );

public:
    SystemWidget(
        Adafruit_ILI9341& display,
        SystemOSInformationServices& system
    );

    void update();
};
