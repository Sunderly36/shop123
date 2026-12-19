// main.cpp — точка входа: главное меню и вход по логину и паролю.
#include "common.h"

#include <clocale>
#include <iostream>

int main()
{
    setlocale(LC_ALL, "Russian");
    loadAll();

    while (true)
    {
        cout << "\n=== ИНТЕРНЕТ-МАГАЗИН ===\n1. Каталог товаров\n"
             << "2. Поиск товара\n3. Войти (покупка / администратор)\n4. Регистрация\n0. Выход\n";
        int choice = readInt("Выбор: ");

        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            showProducts(); // каталог виден без входа
        }
        else if (choice == 2)
        {
            searchMenu(); // поиск доступен без входа
        }
        else if (choice == 3)
        {
            string login = readLine("Логин: ");
            string password = readLine("Пароль: ");
            if (login == "admin" && password == "admin123")
            {
                adminMenu();
            }
            else if (loginUser(login, password))
            {
                userMenu();
                currentUser = nullptr; // выход из учётной записи
            }
            else
            {
                cout << "Неверный логин или пароль.\n";
            }
        }
        else if (choice == 4)
        {
            if (registerUser())
            {
                userMenu();
                currentUser = nullptr;
            }
        }
    }
    saveAll();
    return 0;
}
