#include "SaveManager.h"
#include "Session.h"
#include "World.h"
#include <cstdio>
#include <fstream>

bool SaveManager::write(const Session& s, const World* world) const
{
    std::ofstream out(file.c_str());
    if (!out) return false;
    out << "SCH1\n" << s.playerName << '\n'
        << s.level << ' ' << s.score << ' ' << s.levelStartScore << ' ' << s.hp << ' ' << (world != 0) << '\n';
    if (world) world->save(out);
    return out.good();
}

bool SaveManager::exists() const
{
    std::ifstream in(file.c_str());
    std::string tag;
    return (in >> tag) && tag == "SCH1";
}

void SaveManager::erase() const { std::remove(file.c_str()); }

bool SaveManager::load(Session& s, World& world) const
{
    std::ifstream in(file.c_str());
    std::string tag, name;
    if (!(in >> tag) || tag != "SCH1" || !std::getline(in >> std::ws, name)) return false;
    Session loaded;
    loaded.playerName = name;
    bool hasWorld = false;
    if (!(in >> loaded.level >> loaded.score >> loaded.levelStartScore >> loaded.hp >> hasWorld)) return false;
    s = loaded;
    if (!world.load(s.level)) return false;
    return !hasWorld || world.restore(in);
}
