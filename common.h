// Общие объявления проекта «Интернет-магазин».
#pragma once

#include <string>
#include <vector>

using namespace std;

struct Product
{
    int id;
    string name;
    double price;
    int stock;
};

// ---------- utils.cpp: ввод данных ----------
string readLine(const string &prompt);
int readInt(const string &prompt);
double readDouble(const string &prompt);

// ---------- catalog.cpp: каталог товаров ----------
extern vector<Product> products;
Product *findProduct(int id);
void showProducts();
void addProduct(const string &name, double price, int stock);
bool removeProduct(int id);

// ---------- orders.cpp: заказы и статусы ----------
int createOrder(const string &items, double total, const string &delivery);
int orderCount();
int statusCount();
void showStatuses();
bool setOrderStatus(int orderId, int status); // status: 1..statusCount()
void showOrders();

// ---------- admin.cpp / user.cpp: меню ----------
void adminMenu();
void userMenu();
