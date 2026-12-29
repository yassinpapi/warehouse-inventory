#ifndef INVENTORY_H
#define INVENTORY_H
#include <vector>
#include "Types.h"
#include "IndexList.h"

enum class SortField { Id, Name, Quantity, Price };

// items[i] dayman howa record raqam i fel binary file.
class Inventory
{
private:
    vector<Item> items;
    string fileName;
    bool writable;                  // false law el file bayez
    bool writeRecord(int index, const Item& item);
public:
    static int changes;             // 3adad el ta3delat elly et7afazet el marra di
    Inventory(const string& fileName);
    void load();
    bool add(const Item& item);
    bool update(int index, const Item& item);
    bool readFromDisk(int index, Item& item) const;
    int find(int id) const;         // linear search, -1 law mesh mawgood
    IndexList find(const string& text) const;   // bel esm
    IndexList find(Category category) const;    // bel category
    const vector<Item>& all() const { return items; }
};

vector<Item> activeItems(const vector<Item>& v);
void sortItems(vector<Item>& v, SortField field, bool ascending = true);
void printTable(ostream& out, const vector<Item>& v);
#endif
