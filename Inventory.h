#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include "Types.h"
#include "IndexList.h"

enum class SortField { Id, Name, Quantity, Price };

// items[i] is always record i in the binary file.
class Inventory
{
private:
    vector<Item> items;
    string fileName;
    bool writable;                  // false if the file is damaged
    bool writeRecord(int index, const Item& item);
public:
    static int changes;             // saved changes this run
    Inventory(const string& fileName);
    void load();
    bool add(const Item& item);
    bool update(int index, const Item& item);
    bool readFromDisk(int index, Item& item) const;
    int find(int id) const;         // linear search, -1 if not found
    IndexList find(const string& text) const;   // by name
    IndexList find(Category category) const;    // by category
    const vector<Item>& all() const { return items; }
};

vector<Item> activeItems(const vector<Item>& v);
void sortItems(vector<Item>& v, SortField field, bool ascending = true);
void printTable(ostream& out, const vector<Item>& v);
#endif
