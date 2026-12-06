#include "MusicWidget.h"
#include "BackgroundHelper.h"
#include <cstring>

static constexpr int16_t MUSIC_X = 278;

MusicWidget::MusicWidget(TFT_eSPI& display, MusicServices& music)
    : tft(display), musicServices(music) {}

void MusicWidget::drawTitle()
{
    const char* title = musicServices.getMusicTitle();
    if (!title) title = "";
    if (!firstDraw && strcmp(title, lastTitle) == 0) return;

    restoreBackground(tft, MUSIC_X, 58, 190, 32);
    tft.setTextSize(2);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(MUSIC_X, 62);
    tft.print(title);

    strncpy(lastTitle, title, sizeof(lastTitle) - 1);
    lastTitle[sizeof(lastTitle) - 1] = '\0';
}

void MusicWidget::drawArtist()
{
    const char* artist = musicServices.getArtist();
    if (!artist) artist = "";
    if (!firstDraw && strcmp(artist, lastArtist) == 0) return;

    restoreBackground(tft, MUSIC_X, 96, 190, 20);
    tft.setTextSize(1);
    tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    tft.setCursor(MUSIC_X, 100);
    tft.print(artist);

    strncpy(lastArtist, artist, sizeof(lastArtist) - 1);
    lastArtist[sizeof(lastArtist) - 1] = '\0';
}

void MusicWidget::drawVolume()
{
    const uint8_t volume = musicServices.getVolume();
    if (!firstDraw && volume == lastVolume) return;

    restoreBackground(tft, MUSIC_X, 130, 150, 18);
    tft.setTextSize(2);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(MUSIC_X, 130);
    tft.printf("Volume: %u%%", volume);
    lastVolume = volume;
}

void MusicWidget::drawPlaying()
{
    const bool playing = musicServices.getPlaying();
    if (!firstDraw && playing == lastPlaying) return;

    restoreBackground(tft, MUSIC_X, 158, 150, 18);
    tft.setTextSize(2);
    tft.setTextColor(playing ? TFT_GREEN : TFT_ORANGE, TFT_BLACK);
    tft.setCursor(MUSIC_X, 158);
    tft.print(playing ? "Playing" : "Paused");
    lastPlaying = playing;
}

void MusicWidget::drawEqualizer()
{
    restoreBackground(tft, 425, 112, 42, 64);
    if (!musicServices.getPlaying()) return;

    const int heights[4] = {
        (animationFrame % 4) * 7 + 8,
        ((animationFrame + 1) % 4) * 7 + 8,
        ((animationFrame + 2) % 4) * 7 + 8,
        ((animationFrame + 3) % 4) * 7 + 8
    };

    for (uint8_t i = 0; i < 4; ++i)
        tft.fillRect(427 + (i * 9), 174 - heights[i], 6, heights[i], TFT_CYAN);
}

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

void MusicWidget::update()
{
    if (!musicServices.getPlaying()) return;
    const unsigned long now = millis();
    if (now - lastAnimation < 150) return;
    lastAnimation = now;
    ++animationFrame;
    drawEqualizer();
}
