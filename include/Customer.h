// ============================================================
// File: Customer.h
// Description: Customer class — inherits from User
// ============================================================

#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"

class Customer : public User {
private:
    std::string deliveryAddress;
    int         loyaltyPoints;

public:
    // Constructors
    Customer();
    Customer(const std::string& id, const std::string& name,
             const std::string& phone, const std::string& address,
             int loyaltyPoints = 0);

    // Overrides
    void   displayInfo()       const override;
    double calculateEarnings() const override;  // returns loyaltyPoints * 0.5

    // Getters & Setters
    std::string getDeliveryAddress() const;
    int         getLoyaltyPoints()   const;
    void        setDeliveryAddress(const std::string& address);
    void        setLoyaltyPoints(int points);

    // Operator overload: add loyalty points  (customer += 10)
    Customer& operator+=(int points);
};

#endif // CUSTOMER_H