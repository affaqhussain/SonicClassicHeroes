#include "AudioManager.h"
#include "Settings.h"

AudioManager::AudioManager(const Assets& a, const Settings& s) : assets(a), settings(s), next(0) {}

void AudioManager::play(SoundId id)
{
    if (!settings.sfxOn) return;
    sf::Sound& channel = channels[next];
    next = (next + 1) % CHANNELS;
    channel.setBuffer(assets.buffer(id));
    channel.setVolume(static_cast<float>(settings.sfxVolume));
    channel.play();
}

void AudioManager::playMusic(const std::string& file)
{
    if (file != current)
    {
        current = file;
        if (!music.openFromFile(assets.path(file))) return;
        music.setLoop(true);
        music.play();
    }
    refresh();
}

void AudioManager::refresh()
{
    music.setVolume(settings.musicOn ? static_cast<float>(settings.musicVolume) : 0.f);
}
