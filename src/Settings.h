#ifndef SETTINGS_H
#define SETTINGS_H
#include <string>

// Options chosen in the Options menu; stored in settings.txt.
class Settings
{
private:
    std::string file;

public:
    bool musicOn, sfxOn;
    bool oneHitEnemies;   // false: HP values from the manual, true: rubric (1 hit, boss 20)
    int musicVolume, sfxVolume;

    Settings();
    void load(const std::string& path);
    void save() const;
};

#endif
