// user.cpp — customer menu: cart, delivery, card payment, checkout.
#include "common.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <map>

// Pickup points
static const vector<string> shops = {
    "Store #1, 10 Lenin St.",
    "Store #2, 25 Mira Ave.",
    "Store #3, 7 Gagarin St.",
};

using Cart = map<int, int>; // product id -> quantity

// ==================================================
// Cart
// ==================================================
// Can `count` more items be added when `inCart` are already in the cart and `stock` are available?
// Written as a subtraction so that a huge count cannot overflow int (BUG-1).
bool canAddToCart(int stock, int inCart, int count)
{
    return count > 0 && inCart >= 0 && stock >= inCart && count <= stock - inCart;
}

static void addToCart(Cart &cart)
{
    showProducts();
    Product *p = findProduct(readInt("Product ID: "));
    if (p == nullptr)
    {
        cout << "Product not found.\n";
        return;
    }
    int count = readInt("Quantity: ");
    if (!canAddToCart(p->stock, cart[p->id], count))
    {
        cout << "Invalid quantity or not enough in stock.\n";
        if (cart[p->id] == 0)
        {
            cart.erase(p->id); // operator[] may have created an empty entry
        }
    }
    else
    {
        cart[p->id] += count;
        cout << "Added to the cart.\n";
    }
}

// Prints the cart and returns the total; puts the list of items into items.
static double showCart(const Cart &cart, string &items)
{
    double total = 0;
    items.clear();
    cout << fixed << setprecision(2);
    for (const auto &[id, count] : cart)
    {
        Product *p = findProduct(id);
        if (p == nullptr)
        {
            continue; // the product was removed from the catalog
        }
        cout << "[ID " << id << "] " << p->name << " x" << count << " = " << p->price * count
             << "\n";
        total += p->price * count;
        if (!items.empty())
        {
            items += ", ";
        }
        items += p->name + " x" + to_string(count);
    }
    cout << "Total: " << total << "\n";
    cout << defaultfloat;
    return total;
}

// Removes a product from the cart, fully or partially.
static void removeFromCart(Cart &cart)
{
    string items;
    showCart(cart, items);
    int id = readInt("ID of the product to remove from the cart: ");
    auto it = cart.find(id);
    if (it == cart.end())
    {
        cout << "This product is not in the cart.\n";
        return;
    }
    int count = readInt("How many to remove (0 — remove all): ", 0);
    if (count == 0 || count >= it->second)
    {
        cart.erase(it);
        cout << "Product removed from the cart.\n";
    }
    else
    {
        it->second -= count;
        cout << "Cart quantity reduced, remaining: " << it->second << "\n";
    }
}

// ==================================================
// Receiving method
// ==================================================
// Asks how to receive the order: pickup or delivery.
static string chooseDelivery()
{
    cout << "\nHow would you like to receive the order?\n1. Pickup\n2. Delivery\n";
    int way = 0;
    while (way != 1 && way != 2)
    {
        way = readInt("Choice: ");
    }

    if (way == 1)
    {
        cout << "\nChoose a store:\n";
        for (size_t i = 0; i < shops.size(); i++)
        {
            cout << i + 1 << ". " << shops[i] << "\n";
        }
        int shop = 0;
        while (shop < 1 || shop > (int)shops.size())
        {
            shop = readInt("Choice: ");
        }
        return "pickup: " + shops[static_cast<size_t>(shop - 1)];
    }

    string address;
    while (address.empty())
    {
        address = clean(readLine("Delivery address: "));
    }
    return "delivery to: " + address;
}

// ==================================================
// Bank card and payment
// ==================================================
// Card number check using the Luhn algorithm.
static bool luhnChecksum(const string &digits)
{
    int sum = 0;
    bool dbl = false;
    for (int i = (int)digits.size() - 1; i >= 0; i--)
    {
        int d = digits[static_cast<size_t>(i)] - '0';
        if (dbl)
        {
            d *= 2;
            if (d > 9)
            {
                d -= 9;
            }
        }
        sum += d;
        dbl = !dbl;
    }
    return sum % 10 == 0;
}

// Card number: 13-19 digits, not all the same digit (e.g. 0000 0000 0000 0000), Luhn checksum
// (BUG-2).
bool cardNumberValid(const string &digits)
{
    if (digits.size() < 13 || digits.size() > 19)
    {
        return false;
    }
    for (char c : digits)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }
    if (digits.find_first_not_of(digits[0]) == string::npos)
    {
        return false;
    }
    return luhnChecksum(digits);
}

// Format MM/YY, not expired.
static bool expiryValid(const string &s)
{
    if (s.size() != 5 || s[2] != '/')
    {
        return false;
    }
    for (size_t i : {0, 1, 3, 4})
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return false;
        }
    }
    int mm = stoi(s.substr(0, 2));
    int yy = stoi(s.substr(3, 2)) + 2000;
    if (mm < 1 || mm > 12)
    {
        return false;
    }
    time_t t = time(nullptr);
    tm lt{};
#ifdef _WIN32
    localtime_s(&lt, &t); // safe version for Visual Studio
#else
    localtime_r(&t, &lt);
#endif
    int curY = lt.tm_year + 1900;
    int curM = lt.tm_mon + 1;
    return yy > curY || (yy == curY && mm >= curM);
}

static bool allDigits(const string &s)
{
    return !s.empty() &&
           all_of(s.begin(), s.end(), [](char c) { return isdigit((unsigned char)c) != 0; });
}

// Reads a form field; returns false if 0 is entered (exit).
static bool readCardField(const string &prompt, string &out)
{
    out = trim(readLine(prompt));
    return out != "0";
}

// Card linking form. Returns true if the card was linked.
// Entering "0" at any step cancels the form.
static bool addCardForm()
{
    cout << "\n--- Linking a bank card ---\n"
         << "(enter 0 at any step to exit)\n";
    string line;

    string number;
    while (true)
    {
        if (!readCardField("Card number: ", line))
        {
            cout << "Card linking cancelled.\n";
            return false;
        }
        string digits;
        for (char c : line)
        {
            if (c != ' ' && c != '-')
            {
                digits += c;
            }
        }
        if (cardNumberValid(digits))
        {
            number = digits;
            break;
        }
        cout << "Invalid card number. Enter 13–19 digits without mistakes.\n";
    }

    string holder;
    while (true)
    {
        if (!readCardField("Holder name (Latin letters, as on the card): ", line))
        {
            cout << "Card linking cancelled.\n";
            return false;
        }
        bool ok = !line.empty();
        for (char &c : line)
        {
            if (isalpha((unsigned char)c) && (unsigned char)c < 128)
            {
                c = (char)toupper((unsigned char)c);
            }
            else if (c != ' ')
            {
                ok = false;
            }
        }
        if (ok)
        {
            holder = line;
            break;
        }
        cout << "Use only Latin letters and spaces.\n";
    }

    string expiry;
    while (true)
    {
        if (!readCardField("Expiry date (MM/YY): ", line))
        {
            cout << "Card linking cancelled.\n";
            return false;
        }
        if (expiryValid(line))
        {
            expiry = line;
            break;
        }
        cout << "Invalid date or the card has expired. Format: MM/YY, e.g. 08/29.\n";
    }

    while (true)
    {
        if (!readCardField("CVV/CVC (3 digits, not stored): ", line))
        {
            cout << "Card linking cancelled.\n";
            return false;
        }
        if (allDigits(line) && line.size() == 3)
        {
            break; // CVV is checked and immediately forgotten
        }
        cout << "CVV is 3 digits.\n";
    }

    currentUser->card.has = true;
    currentUser->card.holder = holder;
    currentUser->card.last4 = number.substr(number.size() - 4);
    currentUser->card.expiry = expiry;
    saveAll();
    cout << "Card **** " << currentUser->card.last4 << " linked.\n";
    return true;
}

// Asks for the payment method. An empty string means checkout was cancelled.
static string choosePayment()
{
    while (true)
    {
        cout << "\nPayment method:\n1. Pay on receipt\n2. Bank card\n0. Cancel checkout\n";
        int way = readInt("Choice: ");
        if (way == 0)
        {
            return "";
        }
        if (way == 1)
        {
            return "on receipt";
        }
        if (way != 2)
        {
            cout << "No such option.\n";
            continue;
        }

        if (!currentUser->card.has)
        {
            cout << "\nYou have no linked bank card.\n";
            while (!currentUser->card.has)
            {
                cout << "1. Add a card\n0. Back to payment method selection\n";
                int c = readInt("Choice: ");
                if (c == 0)
                {
                    break;
                }
                if (c == 1)
                {
                    addCardForm();
                }
            }
            if (!currentUser->card.has)
            {
                continue;
            }
        }

        while (true)
        {
            cout << "\nCard **** " << currentUser->card.last4 << " (" << currentUser->card.holder
                 << ", exp. " << currentUser->card.expiry << ")\n"
                 << "1. Pay with this card\n2. Replace the card\n0. Back to payment method "
                    "selection\n";
            int c = readInt("Choice: ");
            if (c == 1)
            {
                // Payment is simulated: there is no real call to a bank.
                return "card **** " + currentUser->card.last4 + " (paid)";
            }
            if (c == 2)
            {
                addCardForm();
            }
            else if (c == 0)
            {
                break;
            }
        }
    }
}

// ==================================================
// Checkout
// ==================================================
static void checkout(Cart &cart)
{
    // Re-check the stock: the data may have changed.
    for (const auto &[id, count] : cart)
    {
        Product *p = findProduct(id);
        if (p == nullptr || p->stock < count)
        {
            cout << "Some products are no longer available in the required quantity. Check your "
                    "cart.\n";
            return;
        }
    }

    string items;
    double total = showCart(cart, items);
    string delivery = chooseDelivery();
    string payment = choosePayment();
    if (payment.empty())
    {
        cout << "Checkout cancelled, the cart is kept.\n";
        return;
    }

    for (const auto &[id, count] : cart)
    {
        findProduct(id)->stock -= count; // deduct from stock
    }
    cart.clear();

    int orderId = createOrder(items, total, delivery, payment); // calls saveAll() inside
    cout << fixed << setprecision(2);
    cout << "\nOrder #" << orderId << " placed, total " << total << "\n"
         << "Receiving — " << delivery << "\nPayment — " << payment
         << "\nThank you for your purchase!\n";
    cout << defaultfloat;
}

// ==================================================
// Customer menu
// ==================================================
void userMenu()
{
    Cart cart;
    while (true)
    {
        cout << "\n--- Customer: " << currentUser->login << " ---\n"
             << "1. Catalog\n2. Add to cart\n3. Cart\n"
             << "4. Remove item from cart\n5. Check out\n"
             << "6. My orders and status\n7. Search products\n0. Exit\n";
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
            addToCart(cart);
        }
        else if (choice == 3 || choice == 4 || choice == 5)
        {
            if (cart.empty())
            {
                cout << "The cart is empty.\n";
            }
            else if (choice == 3)
            {
                string items;
                showCart(cart, items);
            }
            else if (choice == 4)
            {
                removeFromCart(cart);
            }
            else
            {
                checkout(cart);
            }
        }
        else if (choice == 6)
        {
            showOrders(currentUser->login);
        }
        else if (choice == 7)
        {
            searchMenu();
        }
    }
}
