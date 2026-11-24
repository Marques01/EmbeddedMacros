
#include "ClockWidget.h"
#include "background.h"

#include <cstring>

#define SCREEN_W 240

#define CLOCK_X 35
#define CLOCK_Y 15

#define CHAR_WIDTH 18
#define CHAR_HEIGHT 24

ClockWidget::ClockWidget(
    Adafruit_ILI9341& display,
    ClockServices& clock
)
    : tft(display),
      clockServices(clock)
{
}

void ClockWidget::drawCharacter(
    uint8_t position,
    char character
)
{
    int16_t x = CLOCK_X + (position * CHAR_WIDTH);

    // Restaura somente o fundo atrás do caractere.
    for (int row = 0; row < CHAR_HEIGHT; row++)
    {
        tft.drawRGBBitmap(
            x,
            CLOCK_Y + row,
            space_background_240x320 +
                ((CLOCK_Y + row) * SCREEN_W) + x,
            CHAR_WIDTH,
            1
        );
    }

    tft.setTextSize(3);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(x, CLOCK_Y);

    tft.print(character);
}

void ClockWidget::draw()
{
    const char* currentTime =
        clockServices.getCurrentTimeBuffer();

    for (uint8_t i = 0; i < 8; i++)
    {
        if (currentTime[i] != lastTime[i])
        {
            drawCharacter(i, currentTime[i]);

            lastTime[i] = currentTime[i];
        }
    }

    lastTime[8] = '\0';
}
