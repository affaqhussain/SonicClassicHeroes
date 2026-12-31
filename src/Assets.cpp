#include "Assets.h"
#include <fstream>
#include <iostream>

bool Assets::load()
{
    // The game may be started from the project folder or from a build sub-folder.
    const char* candidates[] = { "Data/", "../Data/", "../../Data/", "../../../Data/" };
    bool found = false;
    for (int i = 0; i < 4 && !found; i++)
    {
        std::ifstream probe((std::string(candidates[i]) + "font.png").c_str());
        if (probe.good()) { root = candidates[i]; found = true; }
    }
    if (!found)
    {
        std::cerr << "ERROR: the 'Data' folder was not found. Keep it next to the .cpp files\n"
                     "(or next to the .exe) and run the game from that folder.\n";
        return false;
    }

    const char* images[TEX_COUNT] = {
        "sonic.png", "tails.png", "knuckles.png", "enemies.png", "items.png", "sparkle.png", "tiles.png", "boss.png",
        "font.png", "panel.png", "bg_labyrinth.png", "bg_ice.png", "bg_space.png", "bg_boss.png", "bg_menu.png" };
    const char* sounds[SND_COUNT] = {
        "jump", "ring", "destroy", "hurt", "life", "boost", "warp", "menu", "select",
        "goal", "crumble", "bosshit", "explosion", "spring", "flying", "shot", "tired" };

    for (int i = 0; i < TEX_COUNT; i++)
        if (!textures[i].loadFromFile(root + images[i])) return false;
    for (int i = 0; i < SND_COUNT; i++)
        if (!buffers[i].loadFromFile(root + sounds[i] + ".wav")) return false;
    return true;
}
