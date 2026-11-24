#include "MusicServices.h"
#include <cstring>

bool MusicServices::setMusicTitle(const char* title)
{
    if (title == nullptr || strlen(title) >= sizeof(musicTitle))
        return false;

    strcpy(musicTitle, title);
    return true;
}

bool MusicServices::setArtist(const char* name)
{
    if (name == nullptr || strlen(name) >= sizeof(artist))
        return false;

    strcpy(artist, name);
    return true;
}

const char* MusicServices::getMusicTitle() const
{
    return musicTitle;
}

const char* MusicServices::getArtist() const
{
    return artist;
}

void MusicServices::setVolume(uint8_t value)
{
    volume = value > 100 ? 100 : value;
}

uint8_t MusicServices::getVolume() const
{
    return volume;
}

void MusicServices::setPlaying(bool value)
{
    isPlaying = value;
}

bool MusicServices::getPlaying() const
{
    return isPlaying;
}