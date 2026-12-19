// user.cpp — меню покупателя: корзина, доставка, оплата картой, оформление заказа.
#include "common.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <map>

// Пункты самовывоза
static const vector<string> shops = {
    "Магазин №1, ул. Ленина, 10",
    "Магазин №2, пр. Мира, 25",
    "Магазин №3, ул. Гагарина, 7",
};

using Cart = map<int, int>; // id товара -> количество

// ==================================================
// Корзина
// ==================================================
static void addToCart(Cart &cart)
{
    showProducts();
    Product *p = findProduct(readInt("ID товара: "));
    if (p == nullptr)
    {
        cout << "Товар не найден.\n";
        return;
    }
    int count = readInt("Количество: ");
    if (count <= 0 || cart[p->id] + count > p->stock)
    {
        cout << "Неверное количество или нет на складе.\n";
        if (cart[p->id] == 0)
        {
            cart.erase(p->id); // operator[] мог создать пустую запись
        }
    }
    else
    {
        cart[p->id] += count;
        cout << "Добавлено в корзину.\n";
    }
}

// Выводит корзину, возвращает сумму; в items кладёт список товаров.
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
            continue; // товар удалён из каталога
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
    cout << "Итого: " << total << "\n";
    cout << defaultfloat;
    return total;
}

// Убирает товар из корзины целиком или частично.
static void removeFromCart(Cart &cart)
{
    string items;
    showCart(cart, items);
    int id = readInt("ID товара для удаления из корзины: ");
    auto it = cart.find(id);
    if (it == cart.end())
    {
        cout << "Этого товара нет в корзине.\n";
        return;
    }
    int count = readInt("Сколько штук убрать (0 — убрать полностью): ", 0);
    if (count == 0 || count >= it->second)
    {
        cart.erase(it);
        cout << "Товар удалён из корзины.\n";
    }
    else
    {
        it->second -= count;
        cout << "Количество в корзине уменьшено, осталось: " << it->second << "\n";
    }
}

// ==================================================
// Способ получения
// ==================================================
// Спрашивает способ получения: самовывоз или доставка.
static string chooseDelivery()
{
    cout << "\nКак получить заказ?\n1. Самовывоз\n2. Доставка\n";
    int way = 0;
    while (way != 1 && way != 2)
    {
        way = readInt("Выбор: ");
    }

    if (way == 1)
    {
        cout << "\nВыберите магазин:\n";
        for (size_t i = 0; i < shops.size(); i++)
        {
            cout << i + 1 << ". " << shops[i] << "\n";
        }
        int shop = 0;
        while (shop < 1 || shop > (int)shops.size())
        {
            shop = readInt("Выбор: ");
        }
        return "самовывоз: " + shops[static_cast<size_t>(shop - 1)];
    }

    string address;
    while (address.empty())
    {
        address = clean(readLine("Адрес доставки: "));
    }
    return "доставка по адресу: " + address;
}

// ==================================================
// Банковская карта и оплата
// ==================================================
// Проверка номера по алгоритму Луна.
static bool luhnValid(const string &digits)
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

// Формат ММ/ГГ, срок не истёк.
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
    localtime_s(&lt, &t); // безопасная версия для Visual Studio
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

// Читает поле формы; возвращает false, если введён 0 (выход).
static bool readCardField(const string &prompt, string &out)
{
    out = trim(readLine(prompt));
    return out != "0";
}

// Форма привязки карты. Возвращает true, если карта привязана.
// На любом шаге ввод «0» отменяет форму.
static bool addCardForm()
{
    cout << "\n--- Привязка банковской карты ---\n"
         << "(на любом шаге введите 0, чтобы выйти)\n";
    string line;

    string number;
    while (true)
    {
        if (!readCardField("Номер карты: ", line))
        {
            cout << "Привязка карты отменена.\n";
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
        if (allDigits(digits) && digits.size() >= 13 && digits.size() <= 19 && luhnValid(digits))
        {
            number = digits;
            break;
        }
        cout << "Неверный номер карты. Введите 13–19 цифр без ошибок.\n";
    }

    string holder;
    while (true)
    {
        if (!readCardField("Имя владельца (латиницей, как на карте): ", line))
        {
            cout << "Привязка карты отменена.\n";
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
        cout << "Используйте только латинские буквы и пробелы.\n";
    }

    string expiry;
    while (true)
    {
        if (!readCardField("Срок действия (ММ/ГГ): ", line))
        {
            cout << "Привязка карты отменена.\n";
            return false;
        }
        if (expiryValid(line))
        {
            expiry = line;
            break;
        }
        cout << "Неверный срок или карта просрочена. Формат: ММ/ГГ, например 08/29.\n";
    }

    while (true)
    {
        if (!readCardField("CVV/CVC (3 цифры, не сохраняется): ", line))
        {
            cout << "Привязка карты отменена.\n";
            return false;
        }
        if (allDigits(line) && line.size() == 3)
        {
            break; // CVV проверили и сразу забываем
        }
        cout << "CVV — это 3 цифры.\n";
    }

    currentUser->card.has = true;
    currentUser->card.holder = holder;
    currentUser->card.last4 = number.substr(number.size() - 4);
    currentUser->card.expiry = expiry;
    saveAll();
    cout << "Карта **** " << currentUser->card.last4 << " привязана.\n";
    return true;
}

// Спрашивает способ оплаты. Пустая строка — оформление отменено.
static string choosePayment()
{
    while (true)
    {
        cout
            << "\nСпособ оплаты:\n1. При получении\n2. Банковской картой\n0. Отменить оформление\n";
        int way = readInt("Выбор: ");
        if (way == 0)
        {
            return "";
        }
        if (way == 1)
        {
            return "при получении";
        }
        if (way != 2)
        {
            cout << "Нет такого пункта.\n";
            continue;
        }

        if (!currentUser->card.has)
        {
            cout << "\nУ вас нет привязанной банковской карты.\n";
            while (!currentUser->card.has)
            {
                cout << "1. Добавить карту\n0. Назад к выбору способа оплаты\n";
                int c = readInt("Выбор: ");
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
            cout
                << "\nКарта **** " << currentUser->card.last4 << " (" << currentUser->card.holder << ", до "
                << currentUser->card.expiry << ")\n"
                << "1. Оплатить этой картой\n2. Заменить карту\n0. Назад к выбору способа оплаты\n";
            int c = readInt("Выбор: ");
            if (c == 1)
            {
                // Оплата условная: реального обращения к банку нет.
                return "картой **** " + currentUser->card.last4 + " (оплачено)";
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
// Оформление заказа
// ==================================================
static void checkout(Cart &cart)
{
    // Повторная проверка склада: данные могли измениться.
    for (const auto &[id, count] : cart)
    {
        Product *p = findProduct(id);
        if (p == nullptr || p->stock < count)
        {
            cout << "Некоторых товаров уже нет в нужном количестве. Проверьте корзину.\n";
            return;
        }
    }

    string items;
    double total = showCart(cart, items);
    string delivery = chooseDelivery();
    string payment = choosePayment();
    if (payment.empty())
    {
        cout << "Оформление отменено, корзина сохранена.\n";
        return;
    }

    for (const auto &[id, count] : cart)
    {
        findProduct(id)->stock -= count; // списываем со склада
    }
    cart.clear();

    int orderId = createOrder(items, total, delivery, payment); // внутри saveAll()
    cout << fixed << setprecision(2);
    cout << "\nЗаказ №" << orderId << " оформлен на сумму " << total << "\n"
         << "Получение — " << delivery << "\nОплата — " << payment << "\nСпасибо за покупку!\n";
    cout << defaultfloat;
}

// ==================================================
// Меню покупателя
// ==================================================
void userMenu()
{
    Cart cart;
    while (true)
    {
        cout << "\n--- Покупатель: " << currentUser->login << " ---\n"
             << "1. Каталог\n2. Добавить в корзину\n3. Корзина\n"
             << "4. Убрать товар из корзины\n5. Оформить заказ\n"
             << "6. Мои заказы и статус\n7. Поиск товара\n0. Выход\n";
        int choice = readInt("Выбор: ");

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
                cout << "Корзина пуста.\n";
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
