// Заказы и их статусы.
#include <iostream>

#include "common.h"

struct Order
{
    int id;
    string items; // например: "Наушники x2, Мышь x1"
    double total;
    string delivery; // самовывоз или адрес доставки
    int status;      // индекс в statuses
};

static const vector<string> statuses = {
    "Принят",
    "Собирается",
    "Готов к выдаче / передан в доставку",
    "Выполнен",
};

static vector<Order> orders;

int createOrder(const string &items, double total, const string &delivery)
{
    int id = orders.size() + 1;
    orders.push_back({id, items, total, delivery, 0});
    return id;
}

int orderCount()
{
    return orders.size();
}

int statusCount()
{
    return statuses.size();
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
    if (orderId < 1 || orderId > orderCount())
    {
        return false;
    }
    if (status < 1 || status > statusCount())
    {
        return false;
    }
    orders[orderId - 1].status = status - 1;
    return true;
}

void showOrders()
{
    if (orders.empty())
    {
        cout << "Заказов пока нет.\n";
        return;
    }
    for (const Order &o : orders)
    {
        cout << "\nЗаказ №" << o.id << "\nТовары: " << o.items << "\nСумма: " << o.total
             << "\nПолучение: " << o.delivery << "\nСтатус: " << statuses[o.status] << "\n";
    }
}
