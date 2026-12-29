#include <fstream>
#include <cctype>
#include "Inventory.h"

string lower(const string& s)
{
    string result = s;
    for (int i = 0; i < (int)result.length(); i++)
        result[i] = (char)tolower((unsigned char)result[i]);
    return result;
}

bool hasEnd(const char text[], int size)
{
    for (int i = 0; i < size; i++)
        if (text[i] == '\0')
            return true;
    return false;
}

// Bnesta5demha abl ma ne7fez el record w ba3d ma ne2rah.
bool validRecord(const Item& r)
{
    int c = (int)r.category;
    return r.id >= 1 && r.id <= MAX_ID && c >= 0 && c < CATEGORY_COUNT
        && r.quantity >= 0 && r.quantity <= MAX_QUANTITY
        && r.price >= 0 && r.price <= MAX_PRICE && validDate(r.received)
        && hasEnd(r.name, NAME_SIZE) && hasEnd(r.supplier.name, NAME_SIZE)
        && hasEnd(r.supplier.phone, PHONE_SIZE);
}

int Inventory::changes = 0;

Inventory::Inventory(const string& fileName) : fileName(fileName), writable(true) {}

void Inventory::load()
{
    ifstream in(fileName, ios::binary);
    if (!in)
        return;                     // awel mara: lessa mafeesh file
    in.seekg(0, ios::end);
    int bytes = (int)in.tellg();
    in.seekg(0, ios::beg);

    Item r;
    while (writable && in.read((char*)&r, sizeof(Item)))
    {
        if (validRecord(r) && find(r.id) == -1)     // el ID mayenfa3sh yetkarar
            items.push_back(r);
        else
            writable = false;
    }
    if (bytes % (int)sizeof(Item) != 0)
        writable = false;
    if (!writable)
        cout << "Warning: " << fileName << " is damaged. Changes are disabled.\n";
}

bool Inventory::writeRecord(int index, const Item& item)
{
    fstream f(fileName, ios::in | ios::out | ios::binary);
    if (!f)
        return false;
    f.seekp(index * sizeof(Item), ios::beg);
    f.write((char*)&item, sizeof(Item));
    f.close();
    return !f.fail();
}

bool Inventory::add(const Item& item)
{
    if (!writable || !validRecord(item) || find(item.id) != -1)
        return false;
    ofstream out(fileName, ios::binary | ios::app);
    if (!out)
        return false;
    out.write((char*)&item, sizeof(Item));
    out.close();
    if (out.fail())
        return false;
    items.push_back(item);
    changes++;
    return true;
}

bool Inventory::update(int index, const Item& item)
{
    if (!writable || index < 0 || index >= (int)items.size())
        return false;
    if (!validRecord(item) || item.id != items[index].id)   // el ID mabyetghayarsh
        return false;
    if (!writeRecord(index, item))
        return false;
    items[index] = item;
    changes++;
    return true;
}

bool Inventory::readFromDisk(int index, Item& item) const
{
    ifstream in(fileName, ios::binary);
    if (!in)
        return false;
    in.seekg(index * sizeof(Item), ios::beg);
    in.read((char*)&item, sizeof(Item));
    return !in.fail() && validRecord(item);
}

int Inventory::find(int id) const
{
    for (int i = 0; i < (int)items.size(); i++)
        if (items[i].id == id)
            return i;
    return -1;
}

IndexList Inventory::find(const string& text) const
{
    IndexList found((int)items.size());
    for (int i = 0; i < (int)items.size(); i++)
    {
        string name = items[i].name;
        if (items[i].active && lower(name).find(lower(text)) != string::npos)
            found.add(i);
    }
    return found;
}

IndexList Inventory::find(Category category) const
{
    IndexList found((int)items.size());
    for (int i = 0; i < (int)items.size(); i++)
        if (items[i].active && items[i].category == category)
            found.add(i);
    return found;
}

vector<Item> activeItems(const vector<Item>& v)
{
    vector<Item> result;
    for (const Item& item : v)
        if (item.active)
            result.push_back(item);
    return result;
}

// Law el qemteen zay ba3d, benratteb bel ID.
bool comesAfter(const Item& a, const Item& b, SortField field)
{
    string nameA = lower(a.name), nameB = lower(b.name);
    switch (field)
    {
    case SortField::Id:
        return a.id > b.id;
    case SortField::Name:
        if (nameA != nameB)
            return nameA > nameB;
        return a.id > b.id;
    case SortField::Quantity:
        if (a.quantity != b.quantity)
            return a.quantity > b.quantity;
        return a.id > b.id;
    case SortField::Price:
        if (a.price != b.price)
            return a.price > b.price;
        return a.id > b.id;
    }
    return false;
}

// Selection sort (Lecture 5): kol lafa bn7ot el item elly tarteebo el a5er fe makano.
void sortItems(vector<Item>& v, SortField field, bool ascending)
{
    for (int pass = (int)v.size() - 1; pass > 0; pass--)
    {
        int pick = 0;
        for (int i = 1; i <= pass; i++)
        {
            bool better;
            if (ascending)
                better = comesAfter(v[i], v[pick], field);
            else
                better = comesAfter(v[pick], v[i], field);
            if (better)
                pick = i;
        }
        Item temp = v[pick];
        v[pick] = v[pass];
        v[pass] = temp;
    }
}

void printTable(ostream& out, const vector<Item>& v)
{
    if (v.size() == 0)
    {
        out << "No items.\n";
        return;
    }
    printHeader(out);
    for (const Item& item : v)
        out << item << endl;
}
