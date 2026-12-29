#include <fstream>
#include <iomanip>
#include "Inventory.h"
#include "Input.h"
#include "Reports.h"

bool readItem(Item& item)
{
    return readText("Item name: ", item.name, NAME_SIZE)
        && readCategory(item.category)
        && readValue("Quantity: ", item.quantity, 0, MAX_QUANTITY)
        && readValue("Price (EGP): ", item.price, 0.0, MAX_PRICE)
        && readText("Supplier name: ", item.supplier.name, NAME_SIZE)
        && readPhone("Supplier phone: ", item.supplier.phone, PHONE_SIZE)
        && readDate(item.received);
}

void addItem(Inventory& inv)
{
    Item item = {};
    if (!readValue("New ID: ", item.id, 1, MAX_ID))
        return;
    if (inv.find(item.id) != -1)
    {
        cout << "That ID is already used (removed items keep their ID).\n";
        return;
    }
    item.active = true;
    if (!readItem(item))
        return;
    if (inv.add(item))
        cout << "Item added.\n";
    else
        cout << "Could not save the item.\n";
}

// Makan el item (mesh mamsoo7) bel ID, aw -1 law mesh mawgood.
int chooseItem(const Inventory& inv)
{
    int id;
    if (!readValue("Item ID: ", id, 1, MAX_ID))
        return -1;
    int index = inv.find(id);
    if (index == -1 || !inv.all()[index].active)
    {
        cout << "Item not found.\n";
        return -1;
    }
    return index;
}

void saveChange(Inventory& inv, int index, const Item& item)
{
    if (inv.update(index, item))
        cout << "Saved.\n";
    else
        cout << "Could not save the change.\n";
}

void editItem(Inventory& inv)
{
    int index = chooseItem(inv);
    if (index == -1)
        return;
    Item item = inv.all()[index];
    cout << "1. Change quantity\n2. Change price\n3. Enter all details again\n";
    int choice;
    if (!readValue("Choice: ", choice, 1, 3))
        return;
    bool ok = false;
    switch (choice)
    {
    case 1: ok = readValue("Quantity: ", item.quantity, 0, MAX_QUANTITY); break;
    case 2: ok = readValue("Price (EGP): ", item.price, 0.0, MAX_PRICE); break;
    case 3: ok = readItem(item); break;
    }
    if (ok)
        saveChange(inv, index, item);
}

void removeItem(Inventory& inv)
{
    int index = chooseItem(inv);
    if (index == -1)
        return;
    Item item = inv.all()[index];
    item.active = false;
    saveChange(inv, index, item);
}

void showFound(const Inventory& inv, const IndexList& found)
{
    vector<Item> result;
    for (int i = 0; i < found.size(); i++)
        result.push_back(inv.all()[found.get(i)]);
    printTable(cout, result);
}

void searchItems(const Inventory& inv)
{
    cout << "1. By ID (read from disk)\n2. By name\n3. By category\n";
    int choice;
    if (!readValue("Choice: ", choice, 1, 3))
        return;
    if (choice == 1)
    {
        int index = chooseItem(inv);
        Item item;
        if (index == -1)
            return;
        if (inv.readFromDisk(index, item))
        {
            printHeader(cout);
            cout << item << endl;
        }
        else
            cout << "Could not read the record from the file.\n";
    }
    else if (choice == 2)
    {
        char text[NAME_SIZE];
        if (readText("Name contains: ", text, NAME_SIZE))
        {
            string name = text;
            showFound(inv, inv.find(name));
        }
    }
    else
    {
        Category c;
        if (readCategory(c))
            showFound(inv, inv.find(c));
    }
}

void listSorted(const Inventory& inv)
{
    cout << "Sort by: 1. ID  2. Name  3. Quantity  4. Price\n";
    int field, order;
    if (!readValue("Field: ", field, 1, 4) ||
        !readValue("1. Ascending  2. Descending: ", order, 1, 2))
        return;
    vector<Item> copy = activeItems(inv.all());   // copy 3ashan tarteeb el file mayetghayarsh
    sortItems(copy, (SortField)(field - 1), order == 1);
    printTable(cout, copy);
}

void showReports(const Inventory& inv)
{
    int limit;
    categoryReport(cout, inv.all());
    if (readValue("\nLow stock means fewer than: ", limit, 1, MAX_QUANTITY))
        lowStockReport(cout, inv.all(), limit);
}

void exportFiles(const Inventory& inv)
{
    ofstream txt("report.txt");
    ofstream csv("inventory.csv");
    if (!txt || !csv)
    {
        cout << "Cannot create the export files.\n";
        return;
    }
    printTable(txt, activeItems(inv.all()));
    categoryReport(txt, inv.all());
    lowStockReport(txt, inv.all());         // el limit el default (5)

    csv << "id,name,category,quantity,price,supplier,phone,day,month,year\n";
    csv << fixed << setprecision(2);        // men gherha 123456.78 hatb2a 123457
    for (const Item& x : activeItems(inv.all()))
        csv << x.id << "," << x.name << "," << categoryName(x.category) << ","
            << x.quantity << "," << x.price << "," << x.supplier.name << ","
            << x.supplier.phone << "," << x.received.day << ","
            << x.received.month << "," << x.received.year << "\n";
    txt.close();
    csv.close();
    if (txt.fail() || csv.fail())
        cout << "Export failed.\n";
    else
        cout << "Saved report.txt and inventory.csv\n";
}

int main()
{
    Inventory inv("inventory.dat");
    inv.load();
    int choice = -1;
    do
    {
        cout << "\n--- Warehouse inventory ---\n"
             << "1. Add item\n2. Edit item\n3. Remove item\n4. Search\n"
             << "5. List (sorted)\n6. Reports\n7. Export\n0. Exit\n";
        if (!readValue("Choice: ", choice, 0, 7))
            choice = 0;
        switch (choice)
        {
        case 1: addItem(inv); break;
        case 2: editItem(inv); break;
        case 3: removeItem(inv); break;
        case 4: searchItems(inv); break;
        case 5: listSorted(inv); break;
        case 6: showReports(inv); break;
        case 7: exportFiles(inv); break;
        }
    } while (choice != 0 && !cin.eof());
    cout << "\nChanges saved this run: " << Inventory::changes << endl;
    return 0;
}
