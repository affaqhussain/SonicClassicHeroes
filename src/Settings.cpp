#include "Settings.h"
#include <fstream>

Settings::Settings() : musicOn(true), sfxOn(true), oneHitEnemies(false), musicVolume(40), sfxVolume(60) {}

void Settings::load(const std::string& path)
{
    file = path;
    std::ifstream in(file.c_str());
    bool m, s, o;
    int mv, sv;
    if (in >> m >> s >> o >> mv >> sv)
    {
        musicOn = m; sfxOn = s; oneHitEnemies = o; musicVolume = mv; sfxVolume = sv;
    }
}

void Settings::save() const
{
    std::ofstream out(file.c_str());
    out << musicOn << ' ' << sfxOn << ' ' << oneHitEnemies << ' ' << musicVolume << ' ' << sfxVolume << '\n';
}
