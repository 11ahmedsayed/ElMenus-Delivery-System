// ============================================================
// File: FoodItem.cpp
// Description: Implementation of the FoodItem class
// ============================================================

#include "../include/FoodItem.h"
#include <iostream>
#include <iomanip>

// Default constructor
FoodItem::FoodItem() : itemName("Unknown"), price(0.0), quantity(0) {}

// Parameterized constructor
FoodItem::FoodItem(const std::string& name, double price, int quantity)
    : itemName(name), price(price), quantity(quantity) {}

// Getters
std::string FoodItem::getName()     const { return itemName; }
double      FoodItem::getPrice()    const { return price; }
int         FoodItem::getQuantity() const { return quantity; }

// Setters
void FoodItem::setName(const std::string& name) { itemName = name; }
void FoodItem::setPrice(double p)               { price = (p >= 0) ? p : 0; }
void FoodItem::setQuantity(int q)               { quantity = (q >= 0) ? q : 0; }

// Returns price * quantity
double FoodItem::calculateItemTotal() const {
    return price * quantity;
}

// Displays: "Chicken Shawarma x2 @ 45.00 EGP = 90.00 EGP"
void FoodItem::displayItem() const {
    std::cout << std::fixed << std::setprecision(2)
              << itemName << " x" << quantity
              << " @ " << price << " EGP"
              << " = " << calculateItemTotal() << " EGP" << std::endl;
}