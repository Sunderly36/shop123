// Каталог товаров: хранение и вывод.
#include <iostream>

#include "common.h"

vector<Product> products = {
    {1, "Ноутбук", 55000, 5},
    {2, "Смартфон", 30000, 10},
    {3, "Наушники", 3500, 20},
};

static int nextId = 4;

Product *findProduct(int id)
{
    for (Product &p : products)
    {
        if (p.id == id)
        {
            return &p;
        }
    }
    return nullptr;
}

void showProducts()
{
    cout << "\nID | Название | Цена | На складе\n";
    for (const Product &p : products)
    {
        cout << p.id << " | " << p.name << " | " << p.price << " | " << p.stock << "\n";
    }
}

void addProduct(const string &name, double price, int stock)
{
    products.push_back({nextId++, name, price, stock});
}

bool removeProduct(int id)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].id == id)
        {
            products.erase(products.begin() + i);
            return true;
        }
    }
    return false;
}
