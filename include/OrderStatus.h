// ============================================================
// File: OrderStatus.h
// Description: Enumerations for order status and user type
// ============================================================

#ifndef ORDERSTATUS_H
#define ORDERSTATUS_H

#include <string>

enum class OrderStatus {
    PENDING,
    PREPARING,
    OUT_FOR_DELIVERY,
    DELIVERED,
    CANCELLED
};

enum class UserType {
    CUSTOMER,
    DRIVER
};

// Helper: convert OrderStatus to readable string
inline std::string orderStatusToString(OrderStatus status) {
    switch (status) {
        case OrderStatus::PENDING:          return "Pending";
        case OrderStatus::PREPARING:        return "Preparing";
        case OrderStatus::OUT_FOR_DELIVERY: return "Out for Delivery";
        case OrderStatus::DELIVERED:        return "Delivered";
        case OrderStatus::CANCELLED:        return "Cancelled";
        default:                            return "Unknown";
    }
}

#endif // ORDERSTATUS_H