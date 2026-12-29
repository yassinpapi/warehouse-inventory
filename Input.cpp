#include "Input.h"

// Betraga3 true law elly fadel fel satr masafat bas.
bool restIsBlank()
{
    string rest;
    getline(cin, rest);
    for (char c : rest)
        if (c != ' ' && c != '\t' && c != '\r')
            return false;
    return true;
}

bool readValue(const string& prompt, int& value, int low, int high)
{
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            if (restIsBlank() && value >= low && value <= high)
                return true;
        }
        else
        {
            if (cin.eof())
                return false;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Enter a whole number from " << low << " to " << high << ".\n";
    }
}

bool readValue(const string& prompt, double& value, double low, double high)
{
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            if (restIsBlank() && value >= low && value <= high)
                return true;
        }
        else
        {
            if (cin.eof())
                return false;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Enter a number from " << low << " to " << high << ".\n";
    }
}

// El text men gher el masafat elly fel awel wel a5er.
string trim(const string& s)
{
    int first = 0;
    int last = (int)s.length() - 1;
    while (first <= last && (s[first] == ' ' || s[first] == '\t'))
        first++;
    while (last >= first && (s[last] == ' ' || s[last] == '\t' || s[last] == '\r'))
        last--;
    return s.substr(first, last - first + 1);
}

bool readText(const string& prompt, char dest[], int size)
{
    string text;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, text))
            return false;
        text = trim(text);          // law el esm masafat bas, haykon fady
        int length = (int)text.length();
        // el comma betbawaz malaf el CSV
        if (length > 0 && length < size && text.find(",") == string::npos)
        {
            for (int i = 0; i < length; i++)
                dest[i] = text[i];
            dest[length] = '\0';
            return true;
        }
        cout << "Enter 1 to " << size - 1 << " characters, no commas.\n";
    }
}

bool readPhone(const string& prompt, char dest[], int size)
{
    while (readText(prompt, dest, size))
    {
        bool valid = string(dest) != "+";      // el + lewa7daha mesh raqam
        for (int i = 0; dest[i] != '\0'; i++)
            if (!((dest[i] >= '0' && dest[i] <= '9') || (i == 0 && dest[i] == '+')))
                valid = false;
        if (valid)
            return true;
        cout << "Digits only, with an optional + at the start.\n";
    }
    return false;
}

bool readCategory(Category& c)
{
    for (int i = 0; i < CATEGORY_COUNT; i++)
        cout << "  " << i + 1 << ". " << categoryName((Category)i) << endl;
    int choice;
    if (!readValue("Category: ", choice, 1, CATEGORY_COUNT))
        return false;
    c = (Category)(choice - 1);
    return true;
}

bool readDate(Date& d)
{
    if (!readValue("Year received: ", d.year, MIN_YEAR, MAX_YEAR) ||
        !readValue("Month: ", d.month, 1, 12))
        return false;
    return readValue("Day: ", d.day, 1, daysInMonth(d.month, d.year));
}
