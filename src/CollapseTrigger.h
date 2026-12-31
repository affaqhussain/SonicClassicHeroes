#ifndef COLLAPSETRIGGER_H
#define COLLAPSETRIGGER_H

class World;

// When the player passes a column, the ground ahead crumbles and Tails is needed.
class CollapseTrigger
{
private:
    int triggerColumn, firstColumn, length;
    int progress;   // columns already destroyed
    int clock;
    bool fired;

public:
    CollapseTrigger() : triggerColumn(-1), firstColumn(0), length(0), progress(0), clock(0), fired(false) {}
    void set(int when, int first, int count) { triggerColumn = when; firstColumn = first; length = count; }
    void update(World& world);
    bool hasFired() const { return fired; }
    bool covers(int column) const { return column >= firstColumn && column < firstColumn + length; }
    void restore(bool value) { fired = value; progress = 0; }
};

#endif
