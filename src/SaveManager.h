#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H
#include <string>

class Session;
class World;

// Saves and loads the game in savegame.txt.
class SaveManager
{
private:
    std::string file;

    bool write(const Session& session, const World* world) const;

public:
    void setFile(const std::string& path) { file = path; }
    bool exists() const;
    void erase() const;
    void save(const Session& session, const World& world) const { write(session, &world); }
    void saveLevelStart(const Session& session) const { write(session, 0); }
    bool load(Session& session, World& world) const;
};

#endif
