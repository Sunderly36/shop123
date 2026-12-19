// orders.cpp — orders and their statuses.
#include "common.h"

#include <iomanip>
#include <iostream>

vector<Order> orders;

const vector<string> statuses = {
    "Accepted",
    "Being prepared",
    "Ready for pickup / handed to delivery",
    "Completed",
};

int createOrder(const string &items, double total, const string &delivery, const string &payment)
{
    Order o;
    o.id = orders.empty() ? 1 : orders.back().id + 1;
    o.items = items;
    o.total = total;
    o.delivery = delivery;
    o.status = 0;
    o.payment = payment;
    o.owner = currentUser != nullptr ? currentUser->login : "";
    orders.push_back(o);
    saveAll();
    return o.id;
}

int orderCount()
{
    return static_cast<int>(orders.size());
}

void showStatuses()
{
    for (size_t i = 0; i < statuses.size(); i++)
    {
        cout << i + 1 << ". " << statuses[i] << "\n";
    }
}

bool setOrderStatus(int orderId, int status)
{
    if (status < 1 || status > static_cast<int>(statuses.size()))
    {
        return false;
    }
    for (Order &o : orders)
    {
        if (o.id == orderId)
        {
            o.status = status - 1;
            saveAll();
            return true;
        }
    }
    return false;
}

void showOrders(const string &owner)
{
    cout << fixed << setprecision(2);
    bool any = false;
    for (const Order &o : orders)
    {
        if (!owner.empty() && o.owner != owner)
        {
            continue; // a customer sees only their own orders
        }
        any = true;
        cout << "\nOrder #" << o.id;
        if (owner.empty())
        {
            cout << " (customer: " << (o.owner.empty() ? "—" : o.owner) << ")";
        }
        cout << "\nItems: " << o.items << "\nTotal: " << o.total << "\nReceiving: " << o.delivery
             << "\nPayment: " << o.payment
             << "\nStatus: " << statuses[static_cast<size_t>(o.status)] << "\n";
    }
    if (!any)
    {
        cout << (owner.empty() ? "There are no orders yet.\n" : "You have no orders yet.\n");
    }
    cout << defaultfloat;
}
