#include "SystemOSInformationServices.h"

void SystemOSInformationServices::setCPUUsage(uint8_t value)
{
   cpuUsage = value > 100 ? 100 : value;
}

void SystemOSInformationServices::setCPUTemperature(int16_t value)
{
   cpuTemperature = value;
}

void SystemOSInformationServices::setRAMUsage(uint8_t value)
{
   ramUsage = value > 100 ? 100 : value;
}

void SystemOSInformationServices::setGPUUsage(uint8_t value)
{
   gpuUsage = value > 100 ? 100 : value;
}

void SystemOSInformationServices::setGPUTemperature(int16_t value)
{
   gpuTemperature = value;
}

void SystemOSInformationServices::setDiskUsage(uint8_t value)
{
   diskUsage = value > 100 ? 100 : value;
}

void SystemOSInformationServices::setDiskActivity(uint8_t value)
{
   diskActivity = value > 100 ? 100 : value;
}

uint8_t SystemOSInformationServices::getDiskActivity() const
{
   return diskActivity;
}

uint8_t SystemOSInformationServices::getCPUUsage() const
{
   return cpuUsage;
}

int16_t SystemOSInformationServices::getCPUTemperature() const
{
   return cpuTemperature;
}

uint8_t SystemOSInformationServices::getRAMUsage() const
{
   return ramUsage;
}

uint8_t SystemOSInformationServices::getGPUUsage() const
{
   return gpuUsage;
}

int16_t SystemOSInformationServices::getGPUTemperature() const
{
   return gpuTemperature;
}

uint8_t SystemOSInformationServices::getDiskUsage() const
{
   return diskUsage;
}