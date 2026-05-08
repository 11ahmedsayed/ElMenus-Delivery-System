// ============================================================
// File: Order.cpp
// Description: Implementation of the Order class
// ============================================================

#include "../include/Order.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

// Static member definition
int Order::totalOrders = 0;

// ── Constructors & Destructor ──────────────────────────────

Order::Order()
    : orderId(""), customer(nullptr), driver(nullptr),
      items(new FoodItem[2]), itemCount(0), capacity(2),
      status(OrderStatus::PENDING) {
    totalOrders++;
}

Order::Order(const std::string& id, Customer* cust)
    : orderId(id), customer(cust), driver(nullptr),
      items(new FoodItem[2]), itemCount(0), capacity(2),
      status(OrderStatus::PENDING) {
    totalOrders++;
}

// Deep copy constructor — copies the dynamic items array
Order::Order(const Order& other)
    : orderId(other.orderId + "_copy"),
      customer(other.customer),       // aggregation: share pointer
      driver(other.driver),           // aggregation: share pointer
      items(new FoodItem[other.capacity]),
      itemCount(other.itemCount),
      capacity(other.capacity),
      status(other.status) {
    for (int i = 0; i < itemCount; i++)
        items[i] = other.items[i];
    totalOrders++;
}

Order::~Order() {
    delete[] items;
    totalOrders--;
}

// ── Private Helper ─────────────────────────────────────────

// Doubles the capacity of the items array
void Order::resize() {
    capacity *= 2;
    FoodItem* newItems = new FoodItem[capacity];
    for (int i = 0; i < itemCount; i++)
        newItems[i] = items[i];
    delete[] items;
    items = newItems;
}

// ── Core Methods ───────────────────────────────────────────

void Order::addItem(const FoodItem& item) {
    if (itemCount == capacity)
        resize();
    items[itemCount++] = item;
}

void Order::assignDriver(DeliveryDriver* drv) {
    driver = drv;
}

void Order::updateStatus(OrderStatus newStatus) {
    status = newStatus;

    if (newStatus == OrderStatus::DELIVERED) {
        double total = calculateTotal();

        // Pay the driver 15% commission
        if (driver != nullptr) {
            driver->completeDelivery(total);
            ++(*driver);                        // prefix operator++
        }

        // Add loyalty points to customer (1 point per 10 EGP)
        if (customer != nullptr) {
            int pts = static_cast<int>(total / 10);
            *customer += pts;
        }
    }
}

double Order::calculateTotal() const {
    double total = 0.0;
    for (int i = 0; i < itemCount; i++)
        total += items[i].calculateItemTotal();
    return total;
}

void Order::displayOrder() const {
    std::cout << *this;
}

// ── Static ─────────────────────────────────────────────────

int Order::getTotalOrders() { return totalOrders; }

// ── Getters ────────────────────────────────────────────────

std::string     Order::getOrderId()   const { return orderId; }
Customer*       Order::getCustomer()  const { return customer; }
DeliveryDriver* Order::getDriver()    const { return driver; }
OrderStatus     Order::getStatus()    const { return status; }
int             Order::getItemCount() const { return itemCount; }

// ── Operator Overloads ─────────────────────────────────────

// += : add a FoodItem to this order
Order& Order::operator+=(const FoodItem& item) {
    addItem(item);
    return *this;
}

// + : combine two orders into a new order (uses customer of left-hand side)
Order Order::operator+(const Order& other) const {
    Order combined(orderId + "+" + other.orderId, customer);
    for (int i = 0; i < itemCount; i++)
        combined.addItem(items[i]);
    for (int i = 0; i < other.itemCount; i++)
        combined.addItem(other.items[i]);
    return combined;
}

// [] : non-const access by index
FoodItem& Order::operator[](int idx) {
    if (idx < 0 || idx >= itemCount)
        throw std::out_of_range("Order index out of range");
    return items[idx];
}

// [] : const access by index
const FoodItem& Order::operator[](int idx) const {
    if (idx < 0 || idx >= itemCount)
        throw std::out_of_range("Order index out of range");
    return items[idx];
}

// << : print full order details
std::ostream& operator<<(std::ostream& out, const Order& order) {
    out << std::fixed << std::setprecision(2);
    out << "========================================" << std::endl;
    out << "  ORDER ID : " << order.orderId           << std::endl;
    out << "  Status   : " << orderStatusToString(order.status) << std::endl;

    if (order.customer)
        out << "  Customer : " << order.customer->getName()
            << " (" << order.customer->getUserId() << ")" << std::endl;

    if (order.driver)
        out << "  Driver   : " << order.driver->getName()
            << " (" << order.driver->getUserId() << ")" << std::endl;

    out << "----------------------------------------" << std::endl;
    out << "  Items (" << order.itemCount << "):" << std::endl;
    for (int i = 0; i < order.itemCount; i++) {
        out << "    " << (i + 1) << ". ";
        order.items[i].displayItem();
    }
    out << "----------------------------------------" << std::endl;
    out << "  TOTAL    : " << order.calculateTotal() << " EGP" << std::endl;
    out << "========================================" << std::endl;
    return out;
}

// > : compare two orders by total price
bool operator>(const Order& a, const Order& b) {
    return a.calculateTotal() > b.calculateTotal();
}