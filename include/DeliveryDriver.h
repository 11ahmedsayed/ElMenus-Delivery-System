// ============================================================
// File: DeliveryDriver.h
// Description: DeliveryDriver class — inherits from User
// ============================================================

#ifndef DELIVERYDRIVER_H
#define DELIVERYDRIVER_H

#include "User.h"

class DeliveryDriver : public User {
private:
    std::string vehicleType;
    int         completedDeliveries;
    double      totalEarnings;

public:
    // Constructors
    DeliveryDriver();
    DeliveryDriver(const std::string& id, const std::string& name,
                   const std::string& phone, const std::string& vehicle);

    // Overrides
    void   displayInfo()       const override;  // includes average earnings
    double calculateEarnings() const override;  // returns totalEarnings

    // Delivery logic
    void completeDelivery(double orderValue);   // adds 15% of orderValue

    // Operator overloads: increment completedDeliveries
    DeliveryDriver& operator++();               // prefix
    DeliveryDriver  operator++(int);            // postfix

    // Getters
    std::string getVehicleType()         const;
    int         getCompletedDeliveries() const;
    double      getTotalEarnings()       const;
};

#endif // DELIVERYDRIVER_H