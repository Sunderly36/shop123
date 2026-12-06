// Ввод данных с проверкой.
#include <cstdlib>
#include <iostream>

#include "common.h"

string readLine(const string &prompt)
{
    string line;
    cout << prompt;
    if (!getline(cin, line))
    {
        exit(0);
    }
    return line;
}

int readInt(const string &prompt)
{
    while (true)
    {
        try
        {
            return stoi(readLine(prompt));
        }
        catch (...)
        {
            cout << "Введите целое число.\n";
        }
    }
}

double readDouble(const string &prompt)
{
    while (true)
    {
        try
        {
            return stod(readLine(prompt));
        }
        catch (...)
        {
            cout << "Введите число.\n";
        }
    }
}
