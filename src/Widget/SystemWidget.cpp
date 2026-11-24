
#include "SystemWidget.h"
#include <cstdio>

#define SCREEN_W 240
#define SCREEN_H 320

// Cores RGB565
#define GRAY 0x8410
#define BLUE 0x5DDF
#define PURPLE 0xB01F
#define GREEN 0x07E0
#define DARKGRAY 0x3186

SystemWidget::SystemWidget(
    Adafruit_ILI9341 &display,
    SystemOSInformationServices &system)
    : tft(display),
      systemServices(system)
{
}

// ==========================================
// RESTAURA BACKGROUND
// ==========================================

void SystemWidget::restoreBackgroundRect(
    int16_t x,
    int16_t y,
    int16_t w,
    int16_t h)
{
    if (x < 0)
    {
        w += x;
        x = 0;
    }

    if (y < 0)
    {
        h += y;
        y = 0;
    }

    if (x + w > SCREEN_W)
        w = SCREEN_W - x;

    if (y + h > SCREEN_H)
        h = SCREEN_H - y;

    if (w <= 0 || h <= 0)
        return;

    for (int16_t row = 0; row < h; row++)
    {
        tft.drawRGBBitmap(
            x,
            y + row,
            space_background_240x320 +
                ((y + row) * SCREEN_W) + x,
            w,
            1);
    }
}

// ==========================================
// DESENHA MÉTRICA
// ==========================================

void SystemWidget::drawMetric(
    const char *label,
    int16_t y,
    uint8_t usage,
    int16_t temperature,
    bool showTemperature,
    int &lastValue,
    int &lastTemp,
    int &lastBar,
    uint16_t color)
{
    bool firstDraw = lastValue < 0;

    bool valueChanged =
        usage != lastValue ||
        (showTemperature && temperature != lastTemp);

    // ======================================
    // TEXTO
    // ======================================

    if (firstDraw)
    {
        tft.setTextSize(1);
        tft.setTextColor(GRAY);
        tft.setCursor(16, y + 1);
        tft.print(label);
    }

    if (valueChanged)
    {
        restoreBackgroundRect(170, y, 64, 10);

        char valueText[20];

        if (showTemperature)
        {
            snprintf(
                valueText,
                sizeof(valueText),
                "%u%%  %dC",
                static_cast<unsigned int>(usage),
                static_cast<int>(temperature));
        }
        else
        {
            snprintf(
                valueText,
                sizeof(valueText),
                "%u%%",
                static_cast<unsigned int>(usage));
        }

        tft.setTextSize(1);
        tft.setTextColor(color);
        tft.setCursor(175, y + 1);
        tft.print(valueText);

        lastValue = usage;

        if (showTemperature)
            lastTemp = temperature;
    }

    // ======================================
    // BARRA DE PROGRESSO
    // ======================================

    int barWidth = (usage * 208) / 100;

    if (barWidth == lastBar)
        return;

    if (lastBar < 0)
    {
        tft.fillRect(
            16,
            y + 13,
            208,
            4,
            DARKGRAY);

        if (barWidth > 0)
        {
            tft.fillRect(
                16,
                y + 13,
                barWidth,
                4,
                color);
        }
    }
    else if (barWidth > lastBar)
    {
        tft.fillRect(
            16 + lastBar,
            y + 13,
            barWidth - lastBar,
            4,
            color);
    }
    else
    {
        tft.fillRect(
            16 + barWidth,
            y + 13,
            lastBar - barWidth,
            4,
            DARKGRAY);
    }

    lastBar = barWidth;
}

// ==========================================
// ATUALIZA INDICADORES
// ==========================================

void SystemWidget::update()
{
    drawMetric(
        "CPU",
        226,
        systemServices.getCPUUsage(),
        systemServices.getCPUTemperature(),
        true,
        lastCPU,
        lastCPUTemperature,
        lastCPUBar,
        BLUE);

    drawMetric(
        "RAM",
        245,
        systemServices.getRAMUsage(),
        0,
        false,
        lastRAM,
        lastRAM,
        lastRAMBar,
        PURPLE);

    drawMetric(
        "GPU",
        264,
        systemServices.getGPUUsage(),
        systemServices.getGPUTemperature(),
        true,
        lastGPU,
        lastGPUTemperature,
        lastGPUBar,
        GREEN);

    drawMetric(
        "DISK",
        283,
        systemServices.getDiskActivity(),
        0,
        false,
        lastDisk,
        lastDisk,
        lastDiskBar,
        BLUE);
}