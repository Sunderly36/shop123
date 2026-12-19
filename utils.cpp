// utils.cpp — helper functions: strings, validated input,
// saving and loading data.
#include "common.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

// ==================================================
// Strings and numbers
// ==================================================
string trim(const string &s)
{
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos)
    {
        return "";
    }
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

// Removes characters that break the file format.
string clean(string s)
{
    for (char &c : s)
    {
        if (c == '\t' || c == '\n' || c == '\r')
        {
            c = ' ';
        }
    }
    return trim(s);
}

// Lower-casing for ASCII and Russian letters in UTF-8,
// so that search is case-insensitive (works for Latin and Cyrillic names).
string lowerUtf8(const string &s)
{
    string r;
    for (size_t i = 0; i < s.size(); i++)
    {
        unsigned char c = s[i];
        if (c < 128)
        {
            r += (char)tolower(c);
        }
        else if (c == 0xD0 && i + 1 < s.size())
        {
            unsigned char d = s[i + 1];
            if (d >= 0x90 && d <= 0x9F)
            {
                r += (char)0xD0;
                r += (char)(d + 0x20);
            }
            else if (d >= 0xA0 && d <= 0xAF)
            {
                r += (char)0xD1;
                r += (char)(d - 0x20);
            }
            else if (d == 0x81) // Yo -> yo (Cyrillic)
            {
                r += (char)0xD1;
                r += (char)0x91;
            }
            else
            {
                r += (char)c;
                r += (char)d;
            }
            i++;
        }
        else
        {
            r += (char)c;
        }
    }
    return r;
}

// Strict parsing: "12abc" is not a number.
bool parseInt(const string &text, int &value)
{
    string s = trim(text);
    if (s.empty())
    {
        return false;
    }
    try
    {
        size_t pos = 0;
        value = stoi(s, &pos);
        return pos == s.size();
    }
    catch (...)
    {
        return false;
    }
}

// Locale-independent; both comma and dot are accepted as the separator.
bool parseDouble(const string &text, double &value)
{
    string s = trim(text);
    if (s.empty())
    {
        return false;
    }
    replace(s.begin(), s.end(), ',', '.');
    istringstream iss(s);
    iss.imbue(locale::classic());
    iss >> value;
    if (iss.fail())
    {
        return false;
    }
    iss >> ws;
    return iss.eof();
}

vector<string> split(const string &line, char sep)
{
    vector<string> parts;
    string cur;
    for (char c : line)
    {
        if (c == sep)
        {
            parts.push_back(cur);
            cur.clear();
        }
        else
        {
            cur += c;
        }
    }
    parts.push_back(cur);
    return parts;
}

// ==================================================
// Validated input
// ==================================================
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

int readInt(const string &prompt, int minValue)
{
    while (true)
    {
        int v;
        if (parseInt(readLine(prompt), v) && v >= minValue)
        {
            return v;
        }
        if (minValue == INT_MIN)
        {
            cout << "Enter an integer.\n";
        }
        else
        {
            cout << "Enter an integer not less than " << minValue << ".\n";
        }
    }
}

double readDouble(const string &prompt, double minValue)
{
    while (true)
    {
        double v;
        if (parseDouble(readLine(prompt), v) && v >= minValue)
        {
            return v;
        }
        cout << "Enter a number" << (minValue > -1e300 ? " (non-negative)" : "") << ".\n";
    }
}

// Optional number: an empty line means "not set".
bool readOptionalDouble(const string &prompt, double &value)
{
    while (true)
    {
        string line = trim(readLine(prompt));
        if (line.empty())
        {
            return false;
        }
        if (parseDouble(line, value) && value >= 0)
        {
            return true;
        }
        cout << "Enter a non-negative number or leave the field empty.\n";
    }
}

bool readOptionalInt(const string &prompt, int &value)
{
    while (true)
    {
        string line = trim(readLine(prompt));
        if (line.empty())
        {
            return false;
        }
        if (parseInt(line, value))
        {
            return true;
        }
        cout << "Enter an integer or leave the field empty.\n";
    }
}

// ==================================================
// Saving and loading
// ==================================================
static const char *PRODUCTS_FILE = "products.txt";
static const char *ORDERS_FILE = "orders.txt";
static const char *USERS_FILE = "users.txt";
static const char *CARD_FILE = "card.txt"; // old format: one card for everyone

// Write to a temporary file and then replace the main one,
// so that old data is not lost on failure.
static bool writeFileAtomically(const string &path, const string &content)
{
    string tmp = path + ".tmp";
    {
        ofstream f(tmp, ios::binary | ios::trunc);
        if (!f)
        {
            return false;
        }
        f << content;
        f.flush();
        if (!f)
        {
            return false;
        }
    }
    error_code ec;
    filesystem::rename(tmp, path, ec);
    return !ec;
}

void saveAll()
{
    ostringstream p;
    p.imbue(locale::classic());
    p << setprecision(15);
    p << "nextId\t" << nextId << "\n";
    for (const Product &x : products)
    {
        p << x.id << '\t' << clean(x.name) << '\t' << x.price << '\t' << x.stock << "\n";
    }

    ostringstream o;
    o.imbue(locale::classic());
    o << setprecision(15);
    for (const Order &x : orders)
    {
        o << x.id << '\t' << x.total << '\t' << x.status << '\t' << clean(x.delivery) << '\t'
          << clean(x.items) << '\t' << clean(x.payment) << '\t' << clean(x.owner) << "\n";
    }

    // login, password hash, card holder, last 4 digits, expiry (card fields are empty if there is
    // no card)
    string c;
    for (const User &u : users)
    {
        c += u.login + '\t' + u.passHash + '\t';
        if (u.card.has)
        {
            c += clean(u.card.holder) + '\t' + u.card.last4 + '\t' + u.card.expiry;
        }
        else
        {
            c += "\t\t";
        }
        c += "\n";
    }

    if (!writeFileAtomically(PRODUCTS_FILE, p.str()) ||
        !writeFileAtomically(ORDERS_FILE, o.str()) || !writeFileAtomically(USERS_FILE, c))
    {
        cout << "Warning: failed to save data to disk!\n";
    }
}

static void loadUsers()
{
    users.clear();
    ifstream uf(USERS_FILE);
    if (!uf)
    {
        // First run (or an old version): create the demo customer user/user123,
        // and move the card from the old card.txt to them, if there was one.
        User u = {"user", hashPassword("user", "user123"), Card()};
        ifstream cf(CARD_FILE);
        string line;
        if (cf && getline(cf, line))
        {
            vector<string> f = split(trim(line), '\t');
            if (f.size() == 3 && f[1].size() == 4)
            {
                u.card = {true, f[0], f[1], f[2]};
            }
        }
        users.push_back(u);
        return;
    }

    string line;
    while (getline(uf, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        vector<string> f = split(line, '\t');
        if (f.size() == 5 && !f[0].empty() && !f[1].empty() && findUser(f[0]) == nullptr)
        {
            User u = {f[0], f[1], Card()};
            if (f[3].size() == 4)
            {
                u.card = {true, f[2], f[3], f[4]};
            }
            users.push_back(u);
        }
        else
        {
            cout << "Skipped a corrupted line in " << USERS_FILE << "\n";
        }
    }
}

static void loadDefaults()
{
    products = {
        {1, "Laptop", 55000, 5},
        {2, "Smartphone", 30000, 10},
        {3, "Headphones", 3500, 20},
    };
    nextId = 4;
}

void loadAll()
{
    products.clear();
    orders.clear();
    loadUsers();

    ifstream pf(PRODUCTS_FILE);
    if (!pf)
    {
        loadDefaults(); // first run
        saveAll();
        return;
    }

    string line;
    int maxId = 0;
    int savedNextId = 0;
    while (getline(pf, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        vector<string> f = split(line, '\t');
        if (f.size() == 2 && f[0] == "nextId")
        {
            parseInt(f[1], savedNextId);
            continue;
        }
        Product p;
        if (f.size() == 4 && parseInt(f[0], p.id) && parseDouble(f[2], p.price) &&
            parseInt(f[3], p.stock))
        {
            p.name = f[1];
            products.push_back(p);
            maxId = max(maxId, p.id);
        }
        else
        {
            cout << "Skipped a corrupted line in " << PRODUCTS_FILE << "\n";
        }
    }
    nextId = max(savedNextId, maxId + 1);

    ifstream of(ORDERS_FILE);
    while (of && getline(of, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        if (line.empty())
        {
            continue;
        }
        vector<string> f = split(line, '\t');
        Order o;
        if ((f.size() >= 5 && f.size() <= 7) && parseInt(f[0], o.id) &&
            parseDouble(f[1], o.total) && parseInt(f[2], o.status) && o.status >= 0 &&
            o.status < (int)statuses.size())
        {
            o.delivery = f[3];
            o.items = f[4];
            o.payment = f.size() >= 6 ? f[5] : "on receipt"; // old file format
            o.owner = f.size() == 7 ? f[6] : "user";         // old orders belong to the demo user
            orders.push_back(o);
        }
        else
        {
            cout << "Skipped a corrupted line in " << ORDERS_FILE << "\n";
        }
    }
}
