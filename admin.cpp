// admin.cpp — administrator menu.
#include "common.h"

#include <iostream>

// Price must be strictly greater than 0 (BUG-3).
double readPrice(const string &prompt)
{
    while (true)
    {
        double price = readDouble(prompt, 0);
        if (price > 0)
        {
            return price;
        }
        cout << "Price must be greater than 0.\n";
    }
}

static void editProduct()
{
    showProducts();
    Product *p = findProduct(readInt("Product ID: "));
    if (p == nullptr)
    {
        cout << "Product not found.\n";
        return;
    }
    p->price = readPrice("New price: ");
    p->stock = readInt("New quantity: ", 0);
    saveAll();
    cout << "Saved.\n";
}

static void deleteProduct()
{
    showProducts();
    if (removeProduct(readInt("Product ID: ")))
    {
        cout << "Product removed.\n";
    }
    else
    {
        cout << "Product not found.\n";
    }
}

static void changeOrderStatus()
{
    showOrders();
    if (orderCount() == 0)
    {
        return;
    }
    int orderId = readInt("Order number: ");
    showStatuses();
    int status = readInt("New status: ");
    if (!setOrderStatus(orderId, status))
    {
        cout << "Invalid order number or status.\n";
    }
}

void adminMenu()
{
    while (true)
    {
        cout << "\n--- Administrator ---\n"
             << "1. Show products\n2. Add product\n"
             << "3. Change price and quantity\n4. Remove product\n"
             << "5. Orders\n6. Change order status\n7. Search products\n0. Exit\n";
        int choice = readInt("Choice: ");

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
                name = clean(readLine("Name: "));
            }
            double price = readPrice("Price: ");
            int stock = readInt("Quantity in stock: ", 0);
            addProduct(name, price, stock);
            cout << "Product added.\n";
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
