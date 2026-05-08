// ============================================================
// File: Order.h
// Description: Order class with aggregation + composition
// ============================================================

#ifndef ORDER_H
#define ORDER_H

#include "FoodItem.h"
#include "Customer.h"
#include "DeliveryDriver.h"
#include "OrderStatus.h"
#include <iostream>

class Order {
private:
    std::string     orderId;
    Customer*       customer;       // aggregation (not owned)
    DeliveryDriver* driver;         // aggregation (not owned)
    FoodItem*       items;          // composition  (owned, dynamic array)
    int             itemCount;
    int             capacity;
    OrderStatus     status;

    static int totalOrders;

    void resize();                  // doubles capacity when full

public:
    // Constructors & destructor
    Order();
    Order(const std::string& id, Customer* cust);
    Order(const Order& other);      // deep copy
    ~Order();

    // Core methods
    void   addItem(const FoodItem& item);
    void   assignDriver(DeliveryDriver* drv);
    void   updateStatus(OrderStatus newStatus);
    double calculateTotal()  const;
    void   displayOrder()    const;

    // Static
    static int getTotalOrders();

    // Getters
    std::string     getOrderId()    const;
    Customer*       getCustomer()   const;
    DeliveryDriver* getDriver()     const;
    OrderStatus     getStatus()     const;
    int             getItemCount()  const;

    // Operator overloads
    Order&     operator+=(const FoodItem& item);            // add item
    Order      operator+(const Order& other)    const;      // combine orders
    FoodItem&  operator[](int index);                       // access by index
    const FoodItem& operator[](int index)       const;      // const version

    friend std::ostream& operator<<(std::ostream& out, const Order& order);
    friend bool          operator>(const Order& a, const Order& b);
};

#endif // ORDER_H