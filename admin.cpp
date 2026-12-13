// admin.cpp — меню администратора.
#include "common.h"

#include <iostream>

static void editProduct()
{
    showProducts();
    Product *p = findProduct(readInt("ID товара: "));
    if (p == nullptr)
    {
        cout << "Товар не найден.\n";
        return;
    }
    p->price = readDouble("Новая цена: ", 0);
    p->stock = readInt("Новое количество: ", 0);
    saveAll();
    cout << "Сохранено.\n";
}

static void deleteProduct()
{
    showProducts();
    if (removeProduct(readInt("ID товара: ")))
    {
        cout << "Товар удалён.\n";
    }
    else
    {
        cout << "Товар не найден.\n";
    }
}

static void changeOrderStatus()
{
    showOrders();
    if (orderCount() == 0)
    {
        return;
    }
    int orderId = readInt("Номер заказа: ");
    showStatuses();
    int status = readInt("Новый статус: ");
    if (!setOrderStatus(orderId, status))
    {
        cout << "Неверный номер заказа или статуса.\n";
    }
}

void adminMenu()
{
    while (true)
    {
        cout << "\n--- Администратор ---\n"
             << "1. Показать товары\n2. Добавить товар\n"
             << "3. Изменить цену и количество\n4. Удалить товар\n"
             << "5. Заказы\n6. Изменить статус заказа\n7. Поиск товара\n0. Выход\n";
        int choice = readInt("Выбор: ");

        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            showProducts();
        }
        else if (choice == 2)
        {
            string name;
            while (name.empty())
            {
                name = clean(readLine("Название: "));
            }
            double price = readDouble("Цена: ", 0);
            int stock = readInt("Количество на складе: ", 0);
            addProduct(name, price, stock);
            cout << "Товар добавлен.\n";
        }
        else if (choice == 3)
        {
            editProduct();
        }
        else if (choice == 4)
        {
            deleteProduct();
        }
        else if (choice == 5)
        {
            showOrders();
        }
        else if (choice == 6)
        {
            changeOrderStatus();
        }
        else if (choice == 7)
        {
            searchMenu();
        }
    }
}
