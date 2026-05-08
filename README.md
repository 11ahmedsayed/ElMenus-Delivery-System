# 🍕 ElMenus Food Delivery Management System

A C++ OOP console application simulating the backend of a real-world food delivery platform, inspired by Egyptian apps like ElMenus and Talabat.

---

## 📖 Overview

This project models the core logic of a food delivery system — from customer registration and order placement, to driver assignment and file-based persistence. It was built as a portfolio-grade C++ project demonstrating clean object-oriented design and professional coding standards.

---

## ✨ Features

- 👤 Customer & delivery driver registration with role-based behavior
- 🛒 Dynamic order creation with runtime item management
- 📦 Real-time order status tracking (`PENDING → ASSIGNED → IN_PROGRESS → DELIVERED`)
- ⭐ Customer loyalty points awarded on delivery
- 🚗 Driver earnings tracking with completed delivery counter
- 💾 File persistence — completed orders and driver stats saved to `.txt` files
- 🗂️ Binary direct-access file for O(1) order retrieval by position *(Bonus)*

---

## 🗂️ Project Structure

```
ElMenus-Delivery-System/
├── include/                  # Header files
│   ├── FoodItem.h
│   ├── User.h
│   ├── Customer.h
│   ├── DeliveryDriver.h
│   ├── Order.h
│   ├── OrderStatus.h
│   └── FileManager.h
├── src/                      # Source code and data
│   ├── files/                # Implementation files
│   │   ├── FoodItem.cpp
│   │   ├── User.cpp
│   │   ├── Customer.cpp
│   │   ├── DeliveryDriver.cpp
│   │   ├── Order.cpp
│   │   └── FileManager.cpp
│   └── data/                 # Generated output files
│       ├── completed_orders.txt
│       ├── driver_stats.txt
│       └── orders.dat        # Binary direct-access file (Bonus)
├── main.cpp
├── Makefile
└── README.md
```

---

## 🛠️ Tech Stack

| Tool | Details |
|------|---------|
| Language | C++17 |
| Build System | Makefile |
| File I/O | `fstream` — text & binary modes |
| Memory | Manual dynamic memory management (`new` / `delete[]`) |

---

## 🚀 How to Run

```bash
# Clone the repository
git clone https://github.com/your-username/elmenus-delivery-system.git
cd elmenus-delivery-system

# Build the project
make

# Run the application
./elmenus
```

> **Requirements:** g++ with C++17 support (`g++ --version` to verify)

---

## 🏗️ OOP Concepts Demonstrated

| Concept | Where Applied |
|--------|--------------|
| **Abstract Classes & Pure Virtual Functions** | `User` base class → `displayInfo()`, `calculateEarnings()` |
| **Inheritance** | `Customer` and `DeliveryDriver` extend `User` |
| **Polymorphism** | Runtime dispatch through `User*` pointers |
| **Deep Copy Constructor** | `Order` — safely duplicates dynamic `FoodItem*` array |
| **Operator Overloading** | `+=`, `+`, `<<`, `>`, `[]` on `Order`; `+=` on `Customer`; `++` on `DeliveryDriver` |
| **Dynamic Memory Management** | Resizable `FoodItem*` array inside `Order` |
| **Static Members** | `User::totalUsers`, `Order::totalOrders` |
| **File Persistence** | Text files via `FileManager`; binary direct access *(Bonus)* |
| **Enums** | `OrderStatus`, `UserType` in `OrderStatus.h` |

---

## 📊 Sample Output

```
===== ElMenus Delivery System =====
1. Register Customer
2. Register Driver
3. Create Order
...

Order #1 Summary:
------------------------------
  Chicken Shawarma  x2  @ 45.00 EGP =  90.00 EGP
  Pepsi             x1  @ 15.00 EGP =  15.00 EGP
------------------------------
  Total: 105.00 EGP
  Status: DELIVERED
  Driver: Ahmed (Deliveries: 3)
  Loyalty Points Earned: 10
```

---

## 💡 Design Highlights

- **Zero memory leaks** — every `new` is matched with a `delete[]` in destructors
- **`const` correctness** — applied throughout getters and read-only methods
- **No `using namespace std;` in headers** — follows professional C++ conventions
- **Include guards** on every header (`#ifndef CLASSNAME_H`)
- **Separation of concerns** — headers in `include/`, implementations in `src/`

---