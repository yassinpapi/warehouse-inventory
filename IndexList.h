#ifndef INDEXLIST_H
#define INDEXLIST_H

// A list of positions, stored in dynamic memory.
// Do not assign one IndexList to another with =.
class IndexList
{
private:
    int* data;
    int capacity;
    int count;
public:
    IndexList(int size);
    IndexList(const IndexList& other);
    ~IndexList();
    void add(int value);
    int get(int i) const { return data[i]; }
    int size() const { return count; }
};
#endif
