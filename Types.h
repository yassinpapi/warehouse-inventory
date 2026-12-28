#ifndef TYPES_H
#define TYPES_H
#include <iostream>
#include <string>
using namespace std;

const int NAME_SIZE = 30;
const int PHONE_SIZE = 16;
const int CATEGORY_COUNT = 4;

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
ostream& operator<<(ostream& out, const Item& item);
void printHeader(ostream& out);
#endif
