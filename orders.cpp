// orders.cpp — заказы и их статусы.
#include "common.h"

#include <iomanip>
#include <iostream>

vector<Order> orders;

const vector<string> statuses = {
    "Принят",
    "Собирается",
    "Готов к выдаче / передан в доставку",
    "Выполнен",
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
    orders.push_back(o);
    saveAll();
    return o.id;
}

int orderCount()
{
    return static_cast<int>(orders.size());
}

int statusCount()
{
    return static_cast<int>(statuses.size());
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
    if (status < 1 || status > statusCount())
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

void showOrders()
{
    if (orders.empty())
    {
        cout << "Заказов пока нет.\n";
        return;
    }
    cout << fixed << setprecision(2);
    for (const Order &o : orders)
    {
        cout << "\nЗаказ №" << o.id << "\nТовары: " << o.items << "\nСумма: " << o.total
             << "\nПолучение: " << o.delivery << "\nОплата: " << o.payment
             << "\nСтатус: " << statuses[static_cast<size_t>(o.status)] << "\n";
    }
    cout << defaultfloat;
}
