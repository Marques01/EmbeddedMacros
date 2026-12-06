#include "SystemWidget.h"
#include "BackgroundHelper.h"
#include <cstdio>

static constexpr uint16_t COLOR_BLUE = 0x5DDF;
static constexpr uint16_t COLOR_PURPLE = 0xB01F;
static constexpr uint16_t COLOR_GREEN = TFT_GREEN;
static constexpr uint16_t COLOR_TRACK = 0x3186;

SystemWidget::SystemWidget(TFT_eSPI& display, SystemOSInformationServices& system)
    : tft(display), systemServices(system) {}

void SystemWidget::drawMetric(const char* label, int16_t x, uint8_t usage,
                              int16_t temperature, bool showTemperature,
                              int& lastValue, int& lastTemp, int& lastBar,
                              uint16_t color)
{
    const bool firstDraw = lastValue < 0;
    const bool valueChanged = usage != lastValue ||
        (showTemperature && temperature != lastTemp);

    if (firstDraw)
    {
        tft.setTextSize(2);
        tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
        tft.setCursor(x, 214);
        tft.print(label);
    }

    if (valueChanged)
    {
        restoreBackground(tft, x, 239, 104, 22);
        char valueText[24];
        if (showTemperature)
            snprintf(valueText, sizeof(valueText), "%u%%  %dC",
                     static_cast<unsigned int>(usage), static_cast<int>(temperature));
        else
            snprintf(valueText, sizeof(valueText), "%u%%",
                     static_cast<unsigned int>(usage));

        tft.setTextSize(2);
        tft.setTextColor(color, TFT_BLACK);
        tft.setCursor(x, 239);
        tft.print(valueText);
        lastValue = usage;
        if (showTemperature) lastTemp = temperature;
    }

    const int barWidth = (static_cast<int>(usage) * 104) / 100;
    if (barWidth == lastBar) return;

    if (lastBar < 0)
    {
        tft.fillRoundRect(x, 273, 104, 9, 4, COLOR_TRACK);
        if (barWidth > 0)
            tft.fillRoundRect(x, 273, barWidth, 9, 4, color);
    }
    else if (barWidth > lastBar)
        tft.fillRect(x + lastBar, 273, barWidth - lastBar, 9, color);
    else
        tft.fillRect(x + barWidth, 273, lastBar - barWidth, 9, COLOR_TRACK);

    lastBar = barWidth;
}

void SystemWidget::update()
{
    drawMetric("CPU", 16, systemServices.getCPUUsage(),
               systemServices.getCPUTemperature(), true,
               lastCPU, lastCPUTemperature, lastCPUBar, COLOR_BLUE);

    drawMetric("RAM", 136, systemServices.getRAMUsage(), 0, false,
               lastRAM, lastRAM, lastRAMBar, COLOR_PURPLE);

    drawMetric("GPU", 256, systemServices.getGPUUsage(),
               systemServices.getGPUTemperature(), true,
               lastGPU, lastGPUTemperature, lastGPUBar, COLOR_GREEN);

    drawMetric("DISK", 376, systemServices.getDiskActivity(), 0, false,
               lastDisk, lastDisk, lastDiskBar, COLOR_BLUE);
}
