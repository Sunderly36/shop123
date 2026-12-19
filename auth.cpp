// auth.cpp — customer registration and login. User data is stored in users.txt.
#include "common.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>

vector<User> users;
User *currentUser = nullptr; // points into users while a customer is logged in

// Educational password hash (FNV-1a, 64-bit) salted with the login.
// The plain password never goes to the file. A real service needs bcrypt/argon2.
string hashPassword(const string &login, const string &password)
{
    uint64_t h = 1469598103934665603ULL;
    for (unsigned char c : lowerUtf8(login) + ":" + password)
    {
        h ^= c;
        h *= 1099511628211ULL;
    }
    ostringstream out;
    out << hex << setw(16) << setfill('0') << h;
    return out.str();
}

User *findUser(const string &login)
{
    string key = lowerUtf8(login);
    for (User &u : users)
    {
        if (lowerUtf8(u.login) == key)
        {
            return &u;
        }
    }
    return nullptr;
}

static bool loginChars(const string &s)
{
    for (unsigned char c : s)
    {
        if (!(isalnum(c) || c == '_') || c >= 128)
        {
            return false;
        }
    }
    return true;
}

bool registerUser()
{
    cout << "\n--- Customer registration ---\n(empty login — cancel)\n";

    string login;
    while (true)
    {
        login = trim(readLine("Login (3-20 characters: Latin letters, digits, _): "));
        if (login.empty())
        {
            cout << "Registration cancelled.\n";
            return false;
        }
        if (login.size() < 3 || login.size() > 20 || !loginChars(login))
        {
            cout << "Login: 3 to 20 characters, only Latin letters, digits and _.\n";
        }
        else if (lowerUtf8(login) == "admin" || findUser(login) != nullptr)
        {
            cout << "This login is already taken.\n";
        }
        else
        {
            break;
        }
    }

    string password;
    while (true)
    {
        password = readLine("Password (at least 4 characters): ");
        if (password.size() < 4 || password.find('\t') != string::npos)
        {
            cout << "Password is too short (at least 4 characters, no tabs).\n";
            continue;
        }
        if (readLine("Repeat the password: ") != password)
        {
            cout << "Passwords do not match.\n";
            continue;
        }
        break;
    }

    users.push_back({login, hashPassword(login, password), Card()});
    currentUser = &users.back();
    saveAll();
    cout << "Registration successful. Welcome, " << login << "!\n";
    return true;
}

bool loginUser(const string &login, const string &password)
{
    User *u = findUser(login);
    if (u == nullptr || u->passHash != hashPassword(u->login, password))
    {
        return false;
    }
    currentUser = u;
    return true;
}
