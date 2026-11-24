
#include "MusicWidget.h"
#include "background.h"

#include <cstring>

#define SCREEN_W 240

MusicWidget::MusicWidget(
    Adafruit_ILI9341 &display,
    MusicServices &music)
    : tft(display),
      musicServices(music)
{
}

// ==========================================
// RESTAURA BACKGROUND
// ==========================================

void MusicWidget::restoreBackground(
    int16_t x,
    int16_t y,
    int16_t width,
    int16_t height)
{
    if (x < 0 || y < 0 ||
        x + width > SCREEN_W ||
        y + height > 320)
        return;

    for (int16_t row = 0; row < height; row++)
    {
        tft.drawRGBBitmap(
            x,
            y + row,
            space_background_240x320 +
                ((y + row) * SCREEN_W) + x,
            width,
            1);
    }
}

// ==========================================
// TÍTULO DA MÚSICA
// ==========================================

void MusicWidget::drawTitle()
{
    const char *title = musicServices.getMusicTitle();

    if (!firstDraw && strcmp(title, lastTitle) == 0)
        return;

    restoreBackground(8, 136, 224, 20);

    tft.setTextSize(2);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(10, 139);
    tft.print(title);

    strncpy(lastTitle, title, sizeof(lastTitle) - 1);
    lastTitle[sizeof(lastTitle) - 1] = '\0';
}

// ==========================================
// ARTISTA
// ==========================================

void MusicWidget::drawArtist()
{
    const char *artist = musicServices.getArtist();

    if (!firstDraw && strcmp(artist, lastArtist) == 0)
        return;

    restoreBackground(8, 161, 224, 13);

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_LIGHTGREY);
    tft.setCursor(10, 164);
    tft.print(artist);

    strncpy(lastArtist, artist, sizeof(lastArtist) - 1);
    lastArtist[sizeof(lastArtist) - 1] = '\0';
}

// ==========================================
// VOLUME
// ==========================================

void MusicWidget::drawVolume()
{
    uint8_t volume = musicServices.getVolume();

    if (!firstDraw && volume == lastVolume)
        return;

    restoreBackground(8, 186, 110, 13);

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(10, 189);

    tft.print("Volume: ");
    tft.print(volume);
    tft.print("%");

    lastVolume = volume;
}

// ==========================================
// STATUS DA REPRODUÇÃO
// ==========================================

void MusicWidget::drawPlaying()
{
    bool playing = musicServices.getPlaying();

    if (!firstDraw && playing == lastPlaying)
        return;

    restoreBackground(8, 206, 120, 13);

    tft.setTextSize(1);
    tft.setTextColor(ILI9341_WHITE);
    tft.setCursor(10, 209);

    if (playing)
        tft.print("Reproduzindo");
    else
        tft.print("Pausado");

    lastPlaying = playing;
}

// ==========================================
// EQUALIZADOR ANIMADO
// ==========================================

void MusicWidget::drawEqualizer()
{
    restoreBackground(198, 174, 30, 32);

    if (!musicServices.getPlaying())
        return;

    const int heights[3] =
        {
            (animationFrame % 3) * 4 + 5,
            ((animationFrame + 1) % 3) * 4 + 5,
            ((animationFrame + 2) % 3) * 4 + 5};

    for (uint8_t i = 0; i < 3; i++)
    {
        const uint8_t barHeight = static_cast<uint8_t>(heights[i]);

        tft.fillRect(
            202 + (i * 8),
            204 - barHeight,
            5,
            barHeight,
            ILI9341_CYAN);
    }
}

// ==========================================
// DESENHO INICIAL
// ==========================================

void MusicWidget::draw()
{
    drawTitle();
    drawArtist();
    drawVolume();
    drawPlaying();

    if (firstDraw)
    {
        drawEqualizer();
        firstDraw = false;
    }
}

// ==========================================
// ATUALIZAÇÃO DA ANIMAÇÃO
// ==========================================

void MusicWidget::update()
{
    if (!musicServices.getPlaying())
        return;

    unsigned long now = millis();

    if (now - lastAnimation < 150)
        return;

    lastAnimation = now;

    animationFrame++;

    drawEqualizer();
}
