#include "Leaderboard.h"
#include <fstream>

void Leaderboard::load(const std::string& path)
{
    file = path;
    count = 0;
    std::ifstream in(file.c_str());
    int value;
    std::string who;
    while (in >> value && std::getline(in >> std::ws, who)) insert(who, value);
}

void Leaderboard::insert(const std::string& who, int value)
{
    int pos = 0;
    while (pos < count && scores[pos] >= value) pos++;
    if (pos >= SIZE) return;
    if (count < SIZE) count++;
    for (int i = count - 1; i > pos; i--)
    {
        scores[i] = scores[i - 1];
        names[i] = names[i - 1];
    }
    scores[pos] = value;
    names[pos] = who;
}

void Leaderboard::add(const std::string& who, int value)
{
    insert(who, value);
    write();
}

void Leaderboard::write() const
{
    std::ofstream out(file.c_str());
    for (int i = 0; i < count; i++) out << scores[i] << ' ' << names[i] << '\n';
}
