// Меню покупателя: каталог, корзина, оформление заказа.
#include <iostream>
#include <map>

#include "common.h"

// Пункты самовывоза
static const vector<string> shops = {
    "Магазин №1, ул. Ленина, 10",
    "Магазин №2, пр. Мира, 25",
    "Магазин №3, ул. Гагарина, 7",
};

using Cart = map<int, int>; // id товара -> количество

static void addToCart(Cart &cart)
{
    showProducts();
    Product *p = findProduct(readInt("ID товара: "));
    int count = readInt("Количество: ");
    if (p == nullptr)
    {
        cout << "Товар не найден.\n";
    }
    else if (count <= 0 || cart[p->id] + count > p->stock)
    {
        cout << "Неверное количество или нет на складе.\n";
    }
    else
    {
        cart[p->id] += count;
        cout << "Добавлено в корзину.\n";
    }
}

// Выводит корзину, возвращает сумму; в items кладёт список товаров.
static double showCart(const Cart &cart, string &items)
{
    double total = 0;
    items.clear();
    for (const auto &[id, count] : cart)
    {
        Product *p = findProduct(id);
        cout << p->name << " x" << count << " = " << p->price * count << "\n";
        total += p->price * count;
        if (!items.empty())
        {
            items += ", ";
        }
        items += p->name + " x" + to_string(count);
    }
    cout << "Итого: " << total << "\n";
    return total;
}

// Спрашивает способ получения: самовывоз или доставка.
static string chooseDelivery()
{
    cout << "\nКак получить заказ?\n1. Самовывоз\n2. Доставка\n";
    int way = 0;
    while (way != 1 && way != 2)
    {
        way = readInt("Выбор: ");
    }

    if (way == 1)
    {
        cout << "\nВыберите магазин:\n";
        for (size_t i = 0; i < shops.size(); i++)
        {
            cout << i + 1 << ". " << shops[i] << "\n";
        }
        int shop = 0;
        while (shop < 1 || shop > (int)shops.size())
        {
            shop = readInt("Выбор: ");
        }
        return "самовывоз: " + shops[shop - 1];
    }

    string address;
    while (address.empty())
    {
        address = readLine("Адрес доставки: ");
    }
    return "доставка по адресу: " + address;
}

static void checkout(Cart &cart)
{
    string items;
    double total = showCart(cart, items);
    string delivery = chooseDelivery();

    for (const auto &[id, count] : cart)
    {
        findProduct(id)->stock -= count; // списываем со склада
    }
    cart.clear();

    int orderId = createOrder(items, total, delivery);
    cout << "\nЗаказ №" << orderId << " оформлен на сумму " << total << "\n"
         << "Получение — " << delivery << "\nСпасибо за покупку!\n";
}

void userMenu()
{
    Cart cart;
    while (true)
    {
        cout << "\n--- Покупатель ---\n"
             << "1. Каталог\n2. Добавить в корзину\n3. Корзина\n"
             << "4. Оформить заказ\n5. Мои заказы и статус\n0. Выход\n";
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
            addToCart(cart);
        }
        else if (choice == 3 || choice == 4)
        {
            if (cart.empty())
            {
                cout << "Корзина пуста.\n";
            }
            else if (choice == 3)
            {
                string items;
                showCart(cart, items);
            }
            else
            {
                checkout(cart);
            }
        }
        else if (choice == 5)
        {
            showOrders();
        }
    }
}
