#ifndef INDEXLIST_H
#define INDEXLIST_H

// List feeha amaken el items, met5azena fe dynamic memory.
// Mat3melsh = ben etnen IndexList (el etnen hayb2o 3ala nafs el array).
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
