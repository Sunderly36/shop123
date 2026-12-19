// common.h — общие типы, глобальные данные и объявления функций всех модулей.
#pragma once

#include <climits>
#include <string>
#include <vector>

using namespace std;

// ==================================================
// Типы данных
// ==================================================
struct Product
{
    int id = 0;
    string name;
    double price = 0;
    int stock = 0;
};

struct Order
{
    int id = 0;
    string items; // например: "Наушники x2, Мышь x1"
    double total = 0;
    string delivery; // самовывоз или адрес доставки
    int status = 0;  // индекс в statuses
    string payment;  // способ оплаты
    string owner;    // логин покупателя, оформившего заказ
};

// Привязанная банковская карта. Полный номер и CVV НЕ хранятся:
// только имя владельца, последние 4 цифры и срок действия.
struct Card
{
    bool has = false;
    string holder;
    string last4;
    string expiry; // ММ/ГГ
};

// Зарегистрированный покупатель. Пароль хранится только в виде хеша.
struct User
{
    string login;
    string passHash;
    Card card; // у каждого покупателя своя привязанная карта
};

// ==================================================
// Глобальные данные (определены в указанных модулях)
// ==================================================
extern vector<Product> products;      // catalog.cpp
extern int nextId;                    // catalog.cpp
extern vector<Order> orders;          // orders.cpp
extern const vector<string> statuses; // orders.cpp
extern vector<User> users;            // auth.cpp
extern User *currentUser;             // auth.cpp — вошедший покупатель

// ==================================================
// utils.cpp — строки, ввод данных, сохранение и загрузка
// ==================================================
string trim(const string &s);
string clean(string s);
string lowerUtf8(const string &s);
bool parseInt(const string &text, int &value);
bool parseDouble(const string &text, double &value);
vector<string> split(const string &line, char sep);

string readLine(const string &prompt);
int readInt(const string &prompt, int minValue = INT_MIN);
double readDouble(const string &prompt, double minValue = -1e300);
bool readOptionalDouble(const string &prompt, double &value);
bool readOptionalInt(const string &prompt, int &value);

void saveAll(); // products.txt, orders.txt, users.txt
void loadAll();

// ==================================================
// auth.cpp — регистрация и вход покупателей
// ==================================================
string hashPassword(const string &login, const string &password);
User *findUser(const string &login);
bool registerUser(); // true — зарегистрирован и сразу вошёл (currentUser)
bool loginUser(const string &login, const string &password);

// ==================================================
// catalog.cpp — каталог и поиск
// ==================================================
Product *findProduct(int id);
void showProducts();
void searchMenu();
void addProduct(const string &name, double price, int stock);
bool removeProduct(int id);

// ==================================================
// orders.cpp — заказы и статусы
// ==================================================
int createOrder(const string &items, double total, const string &delivery, const string &payment);
int orderCount();
void showStatuses();
bool setOrderStatus(int orderId, int status);
void showOrders(const string &owner = ""); // owner пустой — все заказы (админ)

// ==================================================
// admin.cpp / user.cpp — меню ролей
// ==================================================
void adminMenu();
void userMenu();
