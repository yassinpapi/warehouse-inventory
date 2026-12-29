#include <iomanip>
#include "Reports.h"
#include "IndexList.h"

void categoryReport(ostream& out, const vector<Item>& v)
{
    out << "\n== Totals by category ==\n";
    double table[CATEGORY_COUNT][3] = {{0}};   // 3adad el items, el units, el qema
    for (const Item& item : v)
    {
        if (item.active)
        {
            int row = (int)item.category;
            table[row][0] += 1;
            table[row][1] += item.quantity;
            table[row][2] += item.quantity * item.price;
        }
    }
    out << left << setw(13) << "Category" << right << setw(8) << "Items"
        << setw(12) << "Units" << setw(18) << "Value (EGP)" << endl;
    double total = 0;
    for (int row = 0; row < CATEGORY_COUNT; row++)
    {
        out << left << setw(13) << categoryName((Category)row) << right
            << fixed << setprecision(0) << setw(8) << table[row][0]
            << setw(12) << table[row][1]
            << setprecision(2) << setw(18) << table[row][2] << endl;
        total += table[row][2];
    }
    out << "Total stock value: " << total << " EGP\n";
}

void lowStockReport(ostream& out, const vector<Item>& v, int limit)
{
    out << "\n== Low stock ==\n";
    IndexList low((int)v.size());
    for (int i = 0; i < (int)v.size(); i++)
        if (v[i].active && v[i].quantity < limit)
            low.add(i);

    out << "Items with fewer than " << limit << " units: " << low.size() << endl;
    for (int i = 0; i < low.size(); i++)
        out << "  " << v[low.get(i)].id << "  " << v[low.get(i)].name
            << "  (" << v[low.get(i)].quantity << ")\n";
}
