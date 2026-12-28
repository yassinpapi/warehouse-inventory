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

int daysInMonth(int month, int year)
{
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2 && leap)
        return 29;
    return DAYS[month - 1];
}

bool validDate(const Date& d)
{
    return d.year >= MIN_YEAR && d.year <= MAX_YEAR
        && d.month >= 1 && d.month <= 12
        && d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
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
