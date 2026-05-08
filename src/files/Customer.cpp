// ============================================================
// File: Customer.cpp
// Description: Implementation of the Customer class
// ============================================================

#include "../include/Customer.h"
#include <iostream>
#include <iomanip>

// Default constructor
Customer::Customer()
    : User(), deliveryAddress(""), loyaltyPoints(0) {}

// Parameterized constructor
Customer::Customer(const std::string& id, const std::string& name,
                   const std::string& phone, const std::string& address,
                   int points)
    : User(id, name, phone), deliveryAddress(address), loyaltyPoints(points) {}

// Display customer info
void Customer::displayInfo() const {
    std::cout << "================================" << std::endl;
    std::cout << "  CUSTOMER PROFILE"               << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << "  ID      : " << userId           << std::endl;
    std::cout << "  Name    : " << name             << std::endl;
    std::cout << "  Phone   : " << phoneNumber      << std::endl;
    std::cout << "  Address : " << deliveryAddress  << std::endl;
    std::cout << "  Loyalty : " << loyaltyPoints << " pts ("
              << std::fixed << std::setprecision(2)
              << calculateEarnings() << " EGP value)" << std::endl;
    std::cout << "================================" << std::endl;
}

// loyaltyPoints * 0.5
double Customer::calculateEarnings() const {
    return loyaltyPoints * 0.5;
}

// Getters
std::string Customer::getDeliveryAddress() const { return deliveryAddress; }
int         Customer::getLoyaltyPoints()   const { return loyaltyPoints; }

// Setters
void Customer::setDeliveryAddress(const std::string& addr) { deliveryAddress = addr; }
void Customer::setLoyaltyPoints(int pts) { loyaltyPoints = (pts >= 0) ? pts : 0; }

// operator+=  —  customer += 10  adds loyalty points
Customer& Customer::operator+=(int points) {
    loyaltyPoints += points;
    return *this;
}