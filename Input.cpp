#include "Input.h"

// True if only spaces are left on the line.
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

bool readText(const string& prompt, char dest[], int size)
{
    string text;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, text))
            return false;
        int length = (int)text.length();
        // commas would break the CSV export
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
        bool valid = true;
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
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (!readValue("Year received: ", d.year, 2000, 2100) ||
        !readValue("Month: ", d.month, 1, 12))
        return false;
    int last = DAYS[d.month - 1];
    bool leap = (d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0;
    if (d.month == 2 && leap)
        last = 29;
    return readValue("Day: ", d.day, 1, last);
}
