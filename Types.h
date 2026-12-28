#ifndef TYPES_H
#define TYPES_H
#include <iostream>
#include <string>
using namespace std;

const int NAME_SIZE = 30;
const int PHONE_SIZE = 16;
const int CATEGORY_COUNT = 4;

// Limits used for keyboard input and for records read from the file.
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

// One record in the binary file. Fixed size: char arrays, no string.
struct Item
{
    int id;
    char name[NAME_SIZE];
    Category category;
    int quantity;
    double price;
    Supplier supplier;   // nested struct
    Date received;       // nested struct
    bool active;         // false = removed
};

string categoryName(Category c);
int daysInMonth(int month, int year);     // month must be 1 to 12
bool validDate(const Date& d);
ostream& operator<<(ostream& out, const Item& item);
void printHeader(ostream& out);
#endif
