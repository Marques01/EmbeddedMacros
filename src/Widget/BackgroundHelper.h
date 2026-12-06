#pragma once

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "background.h"

// background.h é RGB565 480x320 (BACKGROUND_WIDTH x BACKGROUND_HEIGHT).
// Requer tft.setSwapBytes(true) (feito em initializeDisplay no main.cpp).

// Restaura uma região do fundo original. O recorte é limitado à tela
// para evitar leitura/escrita fora dos limites.
inline void restoreBackground(TFT_eSPI& tft, int16_t x, int16_t y, int16_t w, int16_t h)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > (int16_t)BACKGROUND_WIDTH)  w = BACKGROUND_WIDTH - x;
    if (y + h > (int16_t)BACKGROUND_HEIGHT) h = BACKGROUND_HEIGHT - y;
    if (w <= 0 || h <= 0) return;

    for (int16_t yy = y; yy < y + h; ++yy)
        tft.pushImage(x, yy, w, 1, background + (yy * BACKGROUND_WIDTH) + x);
}
