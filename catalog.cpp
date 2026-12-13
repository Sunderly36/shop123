// catalog.cpp — каталог товаров: хранение, вывод, добавление, удаление и поиск.
#include "common.h"

#include <iomanip>
#include <iostream>

vector<Product> products;
int nextId = 1;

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

static void printProductList(const vector<const Product *> &list)
{
    if (list.empty())
    {
        cout << "Ничего не найдено.\n";
        return;
    }
    cout << "\nID | Название | Цена | На складе\n";
    cout << fixed << setprecision(2);
    for (const Product *p : list)
    {
        cout << p->id << " | " << p->name << " | " << p->price << " | " << p->stock << "\n";
    }
    cout << defaultfloat;
}

void showProducts()
{
    vector<const Product *> all;
    for (const Product &p : products)
    {
        all.push_back(&p);
    }
    if (all.empty())
    {
        cout << "Каталог пуст.\n";
        return;
    }
    printProductList(all);
}

void addProduct(const string &name, double price, int stock)
{
    Product p;
    p.id = nextId++;
    p.name = name;
    p.price = price;
    p.stock = stock;
    products.push_back(p);
    saveAll();
}

bool removeProduct(int id)
{
    for (size_t i = 0; i < products.size(); i++)
    {
        if (products[i].id == id)
        {
            products.erase(products.begin() + static_cast<long>(i));
            saveAll();
            return true;
        }
    }
    return false;
}

// ==================================================
// Поиск товаров
// ==================================================
// Критерии поиска; незаданные критерии не учитываются.
struct SearchFilter
{
    bool hasId = false;
    int id = 0;
    string name; // пусто = не задано
    bool hasMin = false;
    double minPrice = 0;
    bool hasMax = false;
    double maxPrice = 0;
};

static vector<const Product *> searchProducts(const SearchFilter &flt)
{
    vector<const Product *> result;
    string needle = lowerUtf8(flt.name);
    for (const Product &p : products)
    {
        if (flt.hasId && p.id != flt.id)
        {
            continue;
        }
        if (!needle.empty() && lowerUtf8(p.name).find(needle) == string::npos)
        {
            continue;
        }
        if (flt.hasMin && p.price < flt.minPrice)
        {
            continue;
        }
        if (flt.hasMax && p.price > flt.maxPrice)
        {
            continue;
        }
        result.push_back(&p);
    }
    return result;
}

// Если «от» больше «до», меняем их местами.
static void normalizeRange(SearchFilter &flt)
{
    if (flt.hasMin && flt.hasMax && flt.minPrice > flt.maxPrice)
    {
        swap(flt.minPrice, flt.maxPrice);
    }
}

void searchMenu()
{
    while (true)
    {
        cout << "\n--- Поиск товара ---\n"
             << "1. По ID\n2. По названию\n3. По цене (от и до)\n"
             << "4. Комбинированный поиск\n0. Назад\n";
        int choice = readInt("Выбор: ");
        SearchFilter flt;

        if (choice == 0)
        {
            return;
        }
        else if (choice == 1)
        {
            flt.hasId = true;
            flt.id = readInt("ID товара: ");
        }
        else if (choice == 2)
        {
            while (trim(flt.name).empty())
            {
                flt.name = trim(readLine("Часть названия: "));
            }
        }
        else if (choice == 3)
        {
            flt.hasMin = readOptionalDouble("Цена от (пусто — без ограничения): ", flt.minPrice);
            flt.hasMax = readOptionalDouble("Цена до (пусто — без ограничения): ", flt.maxPrice);
            normalizeRange(flt);
        }
        else if (choice == 4)
        {
            cout << "Оставьте поле пустым, чтобы не использовать критерий.\n";
            flt.hasId = readOptionalInt("ID: ", flt.id);
            flt.name = trim(readLine("Часть названия: "));
            flt.hasMin = readOptionalDouble("Цена от: ", flt.minPrice);
            flt.hasMax = readOptionalDouble("Цена до: ", flt.maxPrice);
            normalizeRange(flt);
        }
        else
        {
            cout << "Нет такого пункта.\n";
            continue;
        }
        printProductList(searchProducts(flt));
    }
}
