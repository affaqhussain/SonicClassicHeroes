#ifndef ENTITYLIST_H
#define ENTITYLIST_H

// Template container that OWNS its objects. T must provide isAlive().
template <class T>
class EntityList
{
private:
    T** items;
    int count;
    int capacity;

    EntityList(const EntityList&);             // copying is not allowed
    EntityList& operator=(const EntityList&);

public:
    EntityList() : items(new T*[16]), count(0), capacity(16) {}

    ~EntityList()
    {
        clear();
        delete[] items;
    }

    void add(T* item)
    {
        if (count == capacity)
        {
            T** bigger = new T*[capacity * 2];
            for (int i = 0; i < count; i++) bigger[i] = items[i];
            delete[] items;
            items = bigger;
            capacity *= 2;
        }
        items[count++] = item;
    }

    void removeDead()
    {
        int kept = 0;
        for (int i = 0; i < count; i++)
        {
            if (items[i]->isAlive()) items[kept++] = items[i];
            else delete items[i];
        }
        count = kept;
    }

    void clear()
    {
        for (int i = 0; i < count; i++) delete items[i];
        count = 0;
    }

    int size() const { return count; }
    T* at(int i) const { return items[i]; }
};

#endif
