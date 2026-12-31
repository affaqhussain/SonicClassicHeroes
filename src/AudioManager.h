#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H
#include <string>
#include <SFML/Audio.hpp>
#include "Assets.h"

class Settings;

// Background music plus a small pool of sound effect channels.
class AudioManager
{
private:
    static const int CHANNELS = 12;
    const Assets& assets;
    const Settings& settings;
    sf::Sound channels[CHANNELS];
    sf::Music music;
    int next;
    std::string current;

public:
    AudioManager(const Assets& a, const Settings& s);
    void play(SoundId id);
    void playMusic(const std::string& file);
    void refresh();   // re-apply volume settings
};

#endif
