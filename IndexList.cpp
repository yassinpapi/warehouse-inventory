#include "IndexList.h"

IndexList::IndexList(int size) : capacity(size), count(0)
{
    data = new int[capacity];
}

IndexList::IndexList(const IndexList& other)
    : capacity(other.capacity), count(other.count)
{
    data = new int[capacity];
    for (int i = 0; i < count; i++)
        data[i] = other.data[i];
}

IndexList::~IndexList()
{
    delete[] data;
}

void IndexList::add(int value)
{
    if (count < capacity)
    {
        data[count] = value;
        count++;
    }
}
