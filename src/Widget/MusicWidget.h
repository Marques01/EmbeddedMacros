
#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "../Services/MusicServices.h"

class MusicWidget
{
private:
    Adafruit_ILI9341& tft;
    MusicServices& musicServices;

    char lastTitle[32] = "";
    char lastArtist[32] = "";

    uint8_t lastVolume = 255;
    bool lastPlaying = false;
    bool firstDraw = true;

    unsigned long lastAnimation = 0;
    uint8_t animationFrame = 0;

    void restoreBackground(
        int16_t x,
        int16_t y,
        int16_t width,
        int16_t height
    );

    void drawTitle();
    void drawArtist();
    void drawVolume();
    void drawPlaying();
    void drawEqualizer();

public:
    MusicWidget(
        Adafruit_ILI9341& display,
        MusicServices& music
    );

    void draw();
    void update();
};
