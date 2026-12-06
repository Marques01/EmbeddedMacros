#pragma once

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "../Services/SystemOSInformationServices.h"

class SystemWidget
{
private:
    TFT_eSPI& tft;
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

    void drawMetric(const char* label, int16_t x, uint8_t usage,
                    int16_t temperature, bool showTemperature,
                    int& lastValue, int& lastTemp, int& lastBar,
                    uint16_t color);

public:
    SystemWidget(TFT_eSPI& display, SystemOSInformationServices& system);
    void update();
};
