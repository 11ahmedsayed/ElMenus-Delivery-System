// ============================================================
// File: DeliveryDriver.cpp
// Description: Implementation of the DeliveryDriver class
// ============================================================

#include "../include/DeliveryDriver.h"
#include <iostream>
#include <iomanip>

// Default constructor
DeliveryDriver::DeliveryDriver()
    : User(), vehicleType("Unknown"), completedDeliveries(0), totalEarnings(0.0) {}

// Parameterized constructor
DeliveryDriver::DeliveryDriver(const std::string& id, const std::string& name,
                               const std::string& phone, const std::string& vehicle)
    : User(id, name, phone), vehicleType(vehicle),
      completedDeliveries(0), totalEarnings(0.0) {}

// Display driver info including average earnings per delivery
void DeliveryDriver::displayInfo() const {
    double avg = (completedDeliveries > 0)
                 ? totalEarnings / completedDeliveries
                 : 0.0;

    std::cout << "================================"  << std::endl;
    std::cout << "  DRIVER PROFILE"                  << std::endl;
    std::cout << "================================"  << std::endl;
    std::cout << "  ID          : " << userId        << std::endl;
    std::cout << "  Name        : " << name          << std::endl;
    std::cout << "  Phone       : " << phoneNumber   << std::endl;
    std::cout << "  Vehicle     : " << vehicleType   << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Deliveries  : " << completedDeliveries << std::endl;
    std::cout << "  Total Earned: " << totalEarnings << " EGP" << std::endl;
    std::cout << "  Avg/Delivery: " << avg           << " EGP" << std::endl;
    std::cout << "================================"  << std::endl;
}

// Returns totalEarnings
double DeliveryDriver::calculateEarnings() const {
    return totalEarnings;
}

// Adds 15% of orderValue to totalEarnings
void DeliveryDriver::completeDelivery(double orderValue) {
    totalEarnings += orderValue * 0.15;
}

// Prefix ++ : increments and returns updated object
DeliveryDriver& DeliveryDriver::operator++() {
    ++completedDeliveries;
    return *this;
}

// Postfix ++ : returns copy before increment
DeliveryDriver DeliveryDriver::operator++(int) {
    DeliveryDriver temp = *this;
    ++completedDeliveries;
    return temp;
}

// Getters
std::string DeliveryDriver::getVehicleType()         const { return vehicleType; }
int         DeliveryDriver::getCompletedDeliveries() const { return completedDeliveries; }
double      DeliveryDriver::getTotalEarnings()       const { return totalEarnings; }