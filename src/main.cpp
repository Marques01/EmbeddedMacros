#include <Arduino.h>
#include <TFT_eSPI.h>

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

// ILI9488 em SPI, usando a biblioteca TFT_eSPI.
// A configuração do driver e dos pinos fica no User_Setup.h da TFT_eSPI.
TFT_eSPI tft = TFT_eSPI();

static constexpr int16_t SCREEN_W = 480;
static constexpr int16_t SCREEN_H = 320;

// Mostra música e informações do sistema? (false = só o relógio, centralizado)
static constexpr bool SHOW_EXTRA_WIDGETS = false;

#define BUTTON_14 14
#define BUTTON_25 25
#define BUTTON_26 26
#define BUTTON_27 27
#define BUTTON_33 33

struct Button
{
    uint8_t pin;
    const char *name;
    bool lastState;
};

Button buttons[] = {
    {BUTTON_14, "B14", HIGH},
    {BUTTON_25, "B25", HIGH},
    {BUTTON_26, "B26", HIGH},
    {BUTTON_27, "B27", HIGH},
    {BUTTON_33, "B33", HIGH},
};

constexpr size_t BUTTON_COUNT = sizeof(buttons) / sizeof(buttons[0]);

// Serviços
MusicServices musicServices;
ClockServices clockServices;
SystemOSInformationServices systemServices;

// Widgets
ClockWidget clockWidget(tft, clockServices);
MusicWidget musicWidget(tft, musicServices);
SystemWidget systemWidget(tft, systemServices);

// Comunicação serial
SerialManager serialManager(Serial, musicServices, clockServices, systemServices);

// O background.h agora já é 480x320 RGB565 (BACKGROUND_WIDTH x BACKGROUND_HEIGHT),
// então basta enviar a imagem direto, sem duplicar pixels nem usar stride de 240.
void drawBackground()
{
    tft.pushImage(0, 0, BACKGROUND_WIDTH, BACKGROUND_HEIGHT, background);
}

void initializeDisplay()
{
    tft.init();
    tft.setRotation(3);     // Paisagem: 480x320
    tft.setSwapBytes(true); // OBRIGATÓRIO p/ pushImage com arrays RGB565 no ESP32 (little-endian)
    tft.fillScreen(TFT_BLACK);
    drawBackground();
}

void setup()
{

    for (size_t i = 0; i < BUTTON_COUNT; ++i)
    {

        pinMode(buttons[i].pin, INPUT_PULLUP);
    }

    Serial.begin(115200);
    initializeDisplay();
}

void loop()
{
    serialManager.update();
    clockServices.update();

    clockWidget.draw();

    if (SHOW_EXTRA_WIDGETS)
    {
        musicWidget.draw();
        musicWidget.update();
        systemWidget.update();
    }

    // Diagnóstico dos botões
    for (size_t i = 0; i < BUTTON_COUNT; ++i)
    {
        const bool state = digitalRead(buttons[i].pin);
        if (state != buttons[i].lastState)
        {
            Serial.print("Button ");
            Serial.print(buttons[i].name);
            Serial.print(": ");
            Serial.println(state == LOW ? "ON" : "OFF");
            buttons[i].lastState = state;
        }
    }
}