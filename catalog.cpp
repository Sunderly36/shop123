// catalog.cpp — product catalog: storage, listing, adding, removing and searching.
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
        cout << "Nothing found.\n";
        return;
    }
    cout << "\nID | Name | Price | In stock\n";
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
        cout << "The catalog is empty.\n";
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
// Product search
// ==================================================
// Search criteria; criteria that are not set are ignored.
struct SearchFilter
{
    bool hasId = false;
    int id = 0;
    string name; // empty = not set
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

// If "from" is greater than "to", swap them.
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
        cout << "\n--- Product search ---\n"
             << "1. By ID\n2. By name\n3. By price (from and to)\n"
             << "4. Combined search\n0. Back\n";
        int choice = readInt("Choice: ");
        SearchFilter flt;

        if (choice == 0)
        {
            return;
        }
        else if (choice == 1)
        {
            flt.hasId = true;
            flt.id = readInt("Product ID: ");
        }
        else if (choice == 2)
        {
            while (trim(flt.name).empty())
            {
                flt.name = trim(readLine("Part of the name: "));
            }
        }
        else if (choice == 3)
        {
            flt.hasMin = readOptionalDouble("Price from (empty — no limit): ", flt.minPrice);
            flt.hasMax = readOptionalDouble("Price to (empty — no limit): ", flt.maxPrice);
            normalizeRange(flt);
        }
        else if (choice == 4)
        {
            cout << "Leave a field empty to skip that criterion.\n";
            flt.hasId = readOptionalInt("ID: ", flt.id);
            flt.name = trim(readLine("Part of the name: "));
            flt.hasMin = readOptionalDouble("Price from: ", flt.minPrice);
            flt.hasMax = readOptionalDouble("Price to: ", flt.maxPrice);
            normalizeRange(flt);
        }
        else
        {
            cout << "No such option.\n";
            continue;
        }
        printProductList(searchProducts(flt));
    }
}
