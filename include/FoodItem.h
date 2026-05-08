// ============================================================
// File: FoodItem.h
// Description: Header for FoodItem class
// ============================================================

#ifndef FOODITEM_H
#define FOODITEM_H

#include <string>

class FoodItem {
private:
    std::string itemName;
    double      price;
    int         quantity;

public:
    // Constructors
    FoodItem();
    FoodItem(const std::string& name, double price, int quantity);

    // Getters
    std::string getName()     const;
    double      getPrice()    const;
    int         getQuantity() const;

    // Setters
    void setName(const std::string& name);
    void setPrice(double price);
    void setQuantity(int quantity);

    // Methods
    double calculateItemTotal() const;
    void   displayItem()        const;
};

#endif // FOODITEM_H