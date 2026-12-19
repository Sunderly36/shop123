// auth.cpp — регистрация и вход покупателей. Данные пользователей хранятся в users.txt.
#include "common.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>

vector<User> users;
User *currentUser = nullptr; // указывает внутрь users, пока покупатель в системе

// Учебный хеш пароля (FNV-1a, 64 бита) с «солью» в виде логина.
// Пароль в открытом виде в файл не попадает. Для настоящего сервиса нужен bcrypt/argon2.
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
    cout << "\n--- Регистрация покупателя ---\n(пустой логин — отмена)\n";

    string login;
    while (true)
    {
        login = trim(readLine("Логин (3-20 символов: латиница, цифры, _): "));
        if (login.empty())
        {
            cout << "Регистрация отменена.\n";
            return false;
        }
        if (login.size() < 3 || login.size() > 20 || !loginChars(login))
        {
            cout << "Логин: от 3 до 20 символов, только латиница, цифры и _.\n";
        }
        else if (lowerUtf8(login) == "admin" || findUser(login) != nullptr)
        {
            cout << "Такой логин уже занят.\n";
        }
        else
        {
            break;
        }
    }

    string password;
    while (true)
    {
        password = readLine("Пароль (не короче 4 символов): ");
        if (password.size() < 4 || password.find('\t') != string::npos)
        {
            cout << "Пароль слишком короткий (минимум 4 символа, без табуляции).\n";
            continue;
        }
        if (readLine("Повторите пароль: ") != password)
        {
            cout << "Пароли не совпадают.\n";
            continue;
        }
        break;
    }

    users.push_back({login, hashPassword(login, password), Card()});
    currentUser = &users.back();
    saveAll();
    cout << "Регистрация прошла успешно. Добро пожаловать, " << login << "!\n";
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
