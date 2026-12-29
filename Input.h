#ifndef INPUT_H
#define INPUT_H
#include "Types.h"

// Kol function hena betraga3 false bas lama el input ye5las.
bool readValue(const string& prompt, int& value, int low, int high);
bool readValue(const string& prompt, double& value, double low, double high);   // overload: nafs el esm bas double
bool readText(const string& prompt, char dest[], int size);
bool readPhone(const string& prompt, char dest[], int size);
bool readCategory(Category& c);
bool readDate(Date& d);
#endif
