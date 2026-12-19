# Online Shop (console application, C++17)

A console shop with customer and administrator roles. Data is saved to text files
and loaded again on the next start.

## Features

- Product catalog available without logging in.
- Product search by ID, by name (case-insensitive) and by price range "from — to", plus combined search.
- Registration of multiple customers (login and password); each has their own card and orders.
- Customer: cart (add and remove products), pickup or delivery, payment on receipt or by bank card
  (with card linking), viewing own orders and their statuses.
- Administrator: add, edit and remove products, view all orders, change order statuses.
- Data is saved to `products.txt`, `orders.txt`, `users.txt`.

## Project structure

| File          | Purpose                                                          |
|---------------|------------------------------------------------------------------|
| `common.h`    | Shared types (`Product`, `Order`, `Card`, `User`) and declarations |
| `main.cpp`    | Entry point, main menu, login and registration                   |
| `catalog.cpp` | Product catalog and search                                       |
| `auth.cpp`    | Customer registration and login, password hashing                |
| `orders.cpp`  | Orders and statuses                                              |
| `admin.cpp`   | Administrator menu                                               |
| `user.cpp`    | Customer menu: cart, delivery, payment, checkout                 |
| `utils.cpp`   | Input parsing and validation, strings, saving and loading data   |

## Build

```
g++ -std=c++17 -Wall -Wextra -o shop main.cpp catalog.cpp orders.cpp admin.cpp user.cpp utils.cpp auth.cpp
./shop
```

In Visual Studio add all `.cpp` files and `common.h` to the project, set the language standard to C++17
and save the files as UTF-8.

## Accounts (demo)

| Role          | Login   | Password   |
|---------------|---------|------------|
| Administrator | `admin` | `admin123` |
| Customer      | `user`  | `user123`  |

New customers register via "Register" in the main menu. Login: 3–20 characters
(Latin letters, digits, `_`), unique regardless of case; password: at least 4 characters. Passwords are stored
in `users.txt` only as a hash (educational FNV-1a, not for a real service). The administrator is a
built-in account; registering with the login `admin` is not allowed.

## Bank card

The full card number and CVV are never stored: `users.txt` keeps next to each customer
only the holder name, the last 4 digits and the expiry date. Card payment is simulated, nothing is charged.
