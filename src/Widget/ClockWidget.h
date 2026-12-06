#pragma once

#include <TFT_eSPI.h>
#include "../Services/ClockServices.h"

class ClockWidget
{
private:
    TFT_eSPI& tft;
    ClockServices& clockServices;
    char lastTime[9] = "";
    void drawCharacter(uint8_t position, char character);

public:
    ClockWidget(TFT_eSPI& display, ClockServices& clock);
    void draw();
};
