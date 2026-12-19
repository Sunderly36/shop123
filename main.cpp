// main.cpp — entry point: main menu and login by username and password.
#include "common.h"

#include <iostream>

int main()
{
    loadAll();

    while (true)
    {
        cout << "\n=== ONLINE SHOP ===\n1. Product catalog\n"
             << "2. Search products\n3. Log in (customer / administrator)\n4. Register\n0. Exit\n";
        int choice = readInt("Choice: ");

        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            showProducts(); // the catalog is visible without logging in
        }
        else if (choice == 2)
        {
            searchMenu(); // search is available without logging in
        }
        else if (choice == 3)
        {
            string login = readLine("Login: ");
            string password = readLine("Password: ");
            if (login == "admin" && password == "admin123")
            {
                adminMenu();
            }
            else if (loginUser(login, password))
            {
                userMenu();
                currentUser = nullptr; // log out of the account
            }
            else
            {
                cout << "Invalid login or password.\n";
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
