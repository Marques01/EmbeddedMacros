
#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "../Services/ClockServices.h"

class ClockWidget
{
private:
    Adafruit_ILI9341& tft;
    ClockServices& clockServices;

    char lastTime[9] = "";

    void drawCharacter(uint8_t position, char character);

public:
    ClockWidget(
        Adafruit_ILI9341& display,
        ClockServices& clock
    );

    void draw();
};
