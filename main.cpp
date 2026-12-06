// Точка входа: главное меню и вход по логину и паролю.
#include <clocale>
#include <iostream>

#include "common.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    while (true)
    {
        cout << "\n=== ИНТЕРНЕТ-МАГАЗИН ===\n1. Каталог товаров\n"
             << "2. Войти (покупка / администратор)\n0. Выход\n";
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
            string login = readLine("Логин: ");
            string password = readLine("Пароль: ");
            if (login == "admin" && password == "admin123")
            {
                adminMenu();
            }
            else if (login == "user" && password == "user123")
            {
                userMenu();
            }
            else
            {
                cout << "Неверный логин или пароль.\n";
            }
        }
    }
    return 0;
}
