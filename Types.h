#ifndef TYPES_H
#define TYPES_H
#include <iostream>
#include <string>
using namespace std;

const int NAME_SIZE = 30;
const int PHONE_SIZE = 16;
const int CATEGORY_COUNT = 4;

// El 7odood di lel input men el keyboard w lel records elly bne2raha men el file.
const int MAX_ID = 999999;
const int MAX_QUANTITY = 1000000;
const double MAX_PRICE = 1000000.0;
const int MIN_YEAR = 2000;
const int MAX_YEAR = 2100;

enum class Category { Electronics, Tools, Food, Other };

struct Date
{
    int day, month, year;
};

struct Supplier
{
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
};

// Record wa7ed fel binary file. 7agmo sabet: char arrays, mesh string.
struct Item
{
    int id;
    char name[NAME_SIZE];
    Category category;
    int quantity;
    double price;
    Supplier supplier;   // nested struct (struct gowa struct)
    Date received;       // nested struct (tare5 el estelam)
    bool active;         // false = mamsoo7
};

string categoryName(Category c);
int daysInMonth(int month, int year);     // el month lazem men 1 le 12
bool validDate(const Date& d);
ostream& operator<<(ostream& out, const Item& item);
void printHeader(ostream& out);
#endif
