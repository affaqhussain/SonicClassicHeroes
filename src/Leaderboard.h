#ifndef LEADERBOARD_H
#define LEADERBOARD_H
#include <string>

// Top ten scores, kept in leaderboard.txt.
class Leaderboard
{
public:
    static const int SIZE = 10;

private:
    std::string names[SIZE];
    int scores[SIZE];
    int count;
    std::string file;

    void insert(const std::string& name, int score);
    void write() const;

public:
    Leaderboard() : count(0) {}
    void load(const std::string& path);
    void add(const std::string& name, int score);
    int size() const { return count; }
    const std::string& name(int i) const { return names[i]; }
    int score(int i) const { return scores[i]; }
};

#endif
