#pragma once
#include <stdint.h>

class MusicServices
{
private:
    char musicTitle[32] = "Nenhuma musica";
    char artist[32] = "Desconhecido";

    uint8_t volume = 0;
    bool isPlaying = false;

public:
    bool setMusicTitle(const char* title);
    bool setArtist(const char* name);

    const char* getMusicTitle() const;
    const char* getArtist() const;

    void setVolume(uint8_t value);
    uint8_t getVolume() const;

    void setPlaying(bool value);
    bool getPlaying() const;
};