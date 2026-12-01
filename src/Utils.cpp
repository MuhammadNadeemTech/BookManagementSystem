// Utils.cpp
// Small helper functions:
//  1) safe input (program does not crash if user types wrong input)
//  2) string helpers (lowercase, case-insensitive compare and search)

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef UTILS_CPP
#define UTILS_CPP

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// If input stream ends (Ctrl+Z / Ctrl+D), close the program safely
void checkEndOfInput()
{
    if (cin.eof())
    {
        cout << "\nInput ended. Exiting program.\n";
        exit(0);
    }
}

// Keep asking until user enters a whole number between min and max
int readInt(string prompt, int min, int max)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= min && value <= max)
        {
            cin.ignore(1000, '\n');   // remove the extra '\n' left in buffer
            return value;
        }
        checkEndOfInput();
        cout << "Invalid input! Enter a number from " << min << " to " << max << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Keep asking until user enters a decimal number between min and max
double readDouble(string prompt, double min, double max)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= min && value <= max)
        {
            cin.ignore(1000, '\n');
            return value;
        }
        checkEndOfInput();
        cout << "Invalid input! Enter a value from " << min << " to " << max << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Read a full line (spaces allowed). Empty input is not accepted.
string readText(string prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        checkEndOfInput();
        if (text.length() > 0)
            return text;
        cout << "This field can not be empty.\n";
    }
}

void printLine()
{
    cout << "==========================================================================\n";
}

void pressEnter()
{
    cout << "\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
    checkEndOfInput();
}

// "Harry Potter" -> "harry potter"
string toLowerCase(string s)
{
    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + 32;
    }
    return s;
}

// true if both strings are same (ignoring capital/small letters)
bool equalsIgnoreCase(string a, string b)
{
    return toLowerCase(a) == toLowerCase(b);
}

// true if "key" is found anywhere inside "text" (ignoring case)
// example: containsIgnoreCase("Clean Code", "code") -> true
bool containsIgnoreCase(string text, string key)
{
    return toLowerCase(text).find(toLowerCase(key)) != string::npos;
}

#endif
