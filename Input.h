#ifndef INPUT_H
#define INPUT_H
#include "Types.h"

// Every reader returns false only when the input has ended.
bool readValue(const string& prompt, int& value, int low, int high);
bool readValue(const string& prompt, double& value, double low, double high);   // overload
bool readText(const string& prompt, char dest[], int size);
bool readPhone(const string& prompt, char dest[], int size);
bool readCategory(Category& c);
bool readDate(Date& d);
#endif
