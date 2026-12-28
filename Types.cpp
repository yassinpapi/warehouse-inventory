#include <iomanip>
#include "Types.h"

string categoryName(Category c)
{
    switch (c)
    {
    case Category::Electronics: return "Electronics";
    case Category::Tools:       return "Tools";
    case Category::Food:        return "Food";
    case Category::Other:       return "Other";
    }
    return "Unknown";
}

void printHeader(ostream& out)
{
    out << left << setw(7) << "ID" << setw(31) << "Name" << setw(13) << "Category"
        << right << setw(8) << "Qty" << setw(12) << "Price" << "  "
        << left << setw(31) << "Supplier" << setw(17) << "Phone" << "Received" << endl;
}

ostream& operator<<(ostream& out, const Item& item)
{
    out << left << setw(7) << item.id << setw(31) << item.name
        << setw(13) << categoryName(item.category)
        << right << setw(8) << item.quantity
        << setw(12) << fixed << setprecision(2) << item.price << "  "
        << left << setw(31) << item.supplier.name << setw(17) << item.supplier.phone
        << item.received.day << "/" << item.received.month << "/" << item.received.year;
    return out;
}
