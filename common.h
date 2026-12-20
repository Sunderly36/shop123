// common.h — shared types, global data and function declarations for all modules.
#pragma once

#include <climits>
#include <string>
#include <vector>

using namespace std;

// ==================================================
// Data types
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
    string items; // e.g. "Headphones x2, Mouse x1"
    double total = 0;
    string delivery; // pickup or delivery address
    int status = 0;  // index into statuses
    string payment;  // payment method
    string owner;    // login of the customer who placed the order
};

// Linked bank card. The full number and CVV are NOT stored:
// only the holder name, last 4 digits and expiry date.
struct Card
{
    bool has = false;
    string holder;
    string last4;
    string expiry; // MM/YY
};

// Registered customer. The password is stored only as a hash.
struct User
{
    string login;
    string passHash;
    Card card; // each customer has their own linked card
};

// ==================================================
// Global data (defined in the listed modules)
// ==================================================
extern vector<Product> products;      // catalog.cpp
extern int nextId;                    // catalog.cpp
extern vector<Order> orders;          // orders.cpp
extern const vector<string> statuses; // orders.cpp
extern vector<User> users;            // auth.cpp
extern User *currentUser;             // auth.cpp — the logged-in customer

// ==================================================
// utils.cpp — strings, input, saving and loading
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
// auth.cpp — customer registration and login
// ==================================================
string hashPassword(const string &login, const string &password);
User *findUser(const string &login);
bool registerUser(); // true — registered and logged in right away (currentUser)
bool loginUser(const string &login, const string &password);

// ==================================================
// catalog.cpp — catalog and search
// ==================================================
Product *findProduct(int id);
void showProducts();
void searchMenu();
void addProduct(const string &name, double price, int stock);
bool removeProduct(int id);

// ==================================================
// orders.cpp — orders and statuses
// ==================================================
int createOrder(const string &items, double total, const string &delivery, const string &payment);
int orderCount();
void showStatuses();
bool setOrderStatus(int orderId, int status);
void showOrders(const string &owner = ""); // empty owner — all orders (admin)

// ==================================================
// admin.cpp / user.cpp — role menus
bool canAddToCart(int stock, int inCart, int count);
bool cardNumberValid(const string &digits);
double readPrice(const string &prompt); // price must be > 0
// ==================================================
void adminMenu();
void userMenu();
