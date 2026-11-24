#include "../Communication/SerialManager.h"
#include <ArduinoJson.h>
#include <cstring>

SerialManager::SerialManager(
    Stream& serial,
    MusicServices& music,
    ClockServices& clock,
    SystemOSInformationServices& system
)
    : serialPort(serial),
      musicServices(music),
      clockServices(clock),
      systemServices(system)
{
}

void SerialManager::update()
{
    while (serialPort.available() > 0)
    {
        char received = serialPort.read();

        if (received == '\r')
            continue;

        if (received == '\n')
        {
            if (!bufferOverflow && bufferIndex > 0)
            {
                buffer[bufferIndex] = '\0';
                processMessage();
            }

            bufferIndex = 0;
            bufferOverflow = false;
            continue;
        }

        if (bufferIndex < sizeof(buffer) - 1)
        {
            if (!bufferOverflow)
                buffer[bufferIndex++] = received;
        }
        else
        {
            bufferOverflow = true;
        }
    }
}

void SerialManager::processMessage()
{
    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, buffer);

    if (error)
        return;

    const char* type = doc["type"];

    if (type == nullptr)
        return;

    // IDENTIFICAÇÃO DO DISPOSITIVO
    if (strcmp(type, "identify") == 0)
    {
        serialPort.println(
            "{\"type\":\"device\",\"name\":\"StreamDeckESP32\"}"
        );

        return;
    }

    if (strcmp(type, "music") == 0)
        processMusic(doc);

    else if (strcmp(type, "clock") == 0)
        processClock(doc);

    else if (strcmp(type, "system") == 0)
        processSystem(doc);
}

void SerialManager::processMusic(JsonDocument& doc)
{
    if (doc["title"].is<const char*>())
        musicServices.setMusicTitle(doc["title"]);

    if (doc["artist"].is<const char*>())
        musicServices.setArtist(doc["artist"]);

    if (doc["volume"].is<int>())
    {
        int value = doc["volume"];

        if (value >= 0 && value <= 100)
            musicServices.setVolume(value);
    }

    if (doc["playing"].is<bool>())
        musicServices.setPlaying(doc["playing"]);
}

void SerialManager::processClock(JsonDocument& doc)
{
    if (doc["time"].is<const char*>())
        clockServices.setCurrentTimeBuffer(doc["time"]);
}

void SerialManager::processSystem(JsonDocument& doc)
{
    if (doc["cpu"].is<int>())
        systemServices.setCPUUsage(doc["cpu"]);

    if (doc["cpuTemp"].is<int>())
        systemServices.setCPUTemperature(doc["cpuTemp"]);

    if (doc["ram"].is<int>())
        systemServices.setRAMUsage(doc["ram"]);

    if (doc["gpu"].is<int>())
        systemServices.setGPUUsage(doc["gpu"]);

    if (doc["gpuTemp"].is<int>())
        systemServices.setGPUTemperature(doc["gpuTemp"]);

    if (doc["disk"].is<int>())
        systemServices.setDiskActivity(doc["disk"]);
}