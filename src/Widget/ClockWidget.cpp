#include "ClockWidget.h"
#include "BackgroundHelper.h"

// Tamanho do texto (fonte 1 escalada). Cada caractere ocupa 6*SIZE x 8*SIZE pixels.
// Para um relógio menor/maior, mude só este valor (5 = menor, 8 = bem grande).
static constexpr uint8_t  CLOCK_TEXT_SIZE = 7;

static constexpr int16_t  CHAR_WIDTH   = 6 * CLOCK_TEXT_SIZE;
static constexpr int16_t  CHAR_HEIGHT  = 8 * CLOCK_TEXT_SIZE;
static constexpr uint8_t  CLOCK_CHARS  = 8;  // "HH:MM:SS"

// Centralizado na tela 480x320
static constexpr int16_t CLOCK_X = (BACKGROUND_WIDTH  - (CLOCK_CHARS * CHAR_WIDTH)) / 2;
static constexpr int16_t CLOCK_Y = (BACKGROUND_HEIGHT - CHAR_HEIGHT) / 2;

ClockWidget::ClockWidget(TFT_eSPI& display, ClockServices& clock)
    : tft(display), clockServices(clock) {}

void ClockWidget::drawCharacter(uint8_t position, char character)
{
    const int16_t x = CLOCK_X + (position * CHAR_WIDTH);

    // Apaga o caractere anterior redesenhando o pedaço do fundo
    restoreBackground(tft, x, CLOCK_Y, CHAR_WIDTH, CHAR_HEIGHT);

    // Sem cor de fundo no setTextColor => texto transparente (sem caixa preta)
    tft.setTextSize(CLOCK_TEXT_SIZE);
    tft.setTextColor(TFT_WHITE);
    tft.setCursor(x, CLOCK_Y);
    tft.print(character);
}

void ClockWidget::draw()
{
    const char* currentTime = clockServices.getCurrentTimeBuffer();
    if (!currentTime) return;

    for (uint8_t i = 0; i < CLOCK_CHARS; ++i)
    {
        if (currentTime[i] != lastTime[i])
        {
            drawCharacter(i, currentTime[i]);
            lastTime[i] = currentTime[i];
        }
    }
    lastTime[CLOCK_CHARS] = '\0';
}