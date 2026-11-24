
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// Comunicação
#include "Communication/SerialManager.h"

// Serviços
#include "Services/MusicServices.h"
#include "Services/ClockServices.h"
#include "Services/SystemOSInformationServices.h"

// Widgets
#include "Widget/ClockWidget.h"
#include "Widget/MusicWidget.h"
#include "Widget/SystemWidget.h"

// Background
#include "Widget/background.h"

// ==========================================
// CONFIGURAÇÕES DA TELA
// ==========================================

#define TFT_CS 15
#define TFT_RST 4
#define TFT_DC 2

#define TFT_MOSI 23
#define TFT_MISO 19
#define TFT_SCLK 18

#define SCREEN_W 240
#define SCREEN_H 320

// ==========================================
// HARDWARE
// ==========================================

SPIClass spi = SPIClass(VSPI);

Adafruit_ILI9341 tft =
    Adafruit_ILI9341(&spi, TFT_DC, TFT_CS, TFT_RST);

// ==========================================
// SERVICES
// ==========================================

MusicServices musicServices;
ClockServices clockServices;
SystemOSInformationServices systemServices;

// ==========================================
// WIDGETS
// ==========================================

ClockWidget clockWidget(tft, clockServices);
MusicWidget musicWidget(tft, musicServices);
SystemWidget systemWidget(tft, systemServices);

// ==========================================
// COMUNICAÇÃO
// ==========================================

SerialManager serialManager(
    Serial,
    musicServices,
    clockServices,
    systemServices);

// ==========================================
// INICIALIZAÇÃO DA TELA
// ==========================================

void initializeDisplay()
{
    spi.begin(
        TFT_SCLK,
        TFT_MISO,
        TFT_MOSI,
        TFT_CS);

    tft.begin(10000000);
    tft.setRotation(0);

    tft.fillScreen(ILI9341_BLACK);

    tft.drawRGBBitmap(
        0,
        0,
        space_background_240x320,
        SCREEN_W,
        SCREEN_H);
}

// ==========================================
// SETUP
// ==========================================

void setup()
{
    Serial.begin(115200);

    initializeDisplay();
}

// ==========================================
// LOOP
// ==========================================

void loop()
{
    serialManager.update();

    clockServices.update();

    clockWidget.draw();

    // Verifica alterações recebidas da comunicação serial.
    musicWidget.draw();

    // Controla a animação do equalizador.
    musicWidget.update();

    systemWidget.update();
}