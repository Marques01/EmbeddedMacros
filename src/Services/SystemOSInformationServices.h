#pragma once
#include <stdint.h>

class SystemOSInformationServices
{
private:
    uint8_t cpuUsage = 0;
    int16_t cpuTemperature = 0;

    uint8_t ramUsage = 0;

    uint8_t gpuUsage = 0;
    int16_t gpuTemperature = 0;

    uint8_t diskUsage = 0;
    uint8_t diskActivity = 0;

public:
    void setCPUUsage(uint8_t value);
    void setCPUTemperature(int16_t value);

    void setRAMUsage(uint8_t value);

    void setGPUUsage(uint8_t value);
    void setGPUTemperature(int16_t value);

    void setDiskUsage(uint8_t value);
    void setDiskActivity(uint8_t value);
    uint8_t getDiskActivity() const;

    uint8_t getCPUUsage() const;
    int16_t getCPUTemperature() const;

    uint8_t getRAMUsage() const;

    uint8_t getGPUUsage() const;
    int16_t getGPUTemperature() const;

    uint8_t getDiskUsage() const;
};