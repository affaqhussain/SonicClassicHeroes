#ifndef ASSETS_H
#define ASSETS_H
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

enum TextureId
{
    TEX_SONIC, TEX_TAILS, TEX_KNUCKLES, TEX_ENEMIES, TEX_ITEMS, TEX_SPARKLE, TEX_TILES, TEX_BOSS,
    TEX_FONT, TEX_PANEL, TEX_BG_LABYRINTH, TEX_BG_ICE, TEX_BG_SPACE, TEX_BG_BOSS, TEX_BG_MENU, TEX_COUNT
};

enum SoundId
{
    SND_JUMP, SND_RING, SND_DESTROY, SND_HURT, SND_LIFE, SND_BOOST, SND_WARP, SND_MENU, SND_SELECT,
    SND_GOAL, SND_CRUMBLE, SND_BOSSHIT, SND_EXPLOSION, SND_SPRING, SND_FLYING, SND_SHOT, SND_TIRED, SND_COUNT
};

// Loads every texture and sound once and hands out references to them.
class Assets
{
private:
    sf::Texture textures[TEX_COUNT];
    sf::SoundBuffer buffers[SND_COUNT];
    std::string root;

public:
    bool load();
    const sf::Texture& texture(TextureId id) const { return textures[id]; }
    const sf::SoundBuffer& buffer(SoundId id) const { return buffers[id]; }
    std::string path(const std::string& file) const { return root + file; }
};

#endif
