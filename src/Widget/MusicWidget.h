#pragma once

#include <TFT_eSPI.h>
#include "../Services/MusicServices.h"

class MusicWidget
{
private:
    TFT_eSPI& tft;
    MusicServices& musicServices;
    char lastTitle[32] = "";
    char lastArtist[32] = "";
    uint8_t lastVolume = 255;
    bool lastPlaying = false;
    bool firstDraw = true;
    unsigned long lastAnimation = 0;
    uint8_t animationFrame = 0;

    void drawTitle();
    void drawArtist();
    void drawVolume();
    void drawPlaying();
    void drawEqualizer();

public:
    MusicWidget(TFT_eSPI& display, MusicServices& music);
    void draw();
    void update();
};
