#pragma once

#include <Arduino.h>

// Gerado a partir de "Paisagem Synthwave Sob a Lua Neon.png".
// Formato: RGB565, 480 x 320, armazenado na flash.
// Os dados ficam em background.cpp (uma única cópia no firmware).
constexpr uint16_t BACKGROUND_WIDTH = 480;
constexpr uint16_t BACKGROUND_HEIGHT = 320;

extern const uint16_t background[BACKGROUND_WIDTH * BACKGROUND_HEIGHT];
