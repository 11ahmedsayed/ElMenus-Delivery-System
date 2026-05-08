// ============================================================
// File: FileManager.h
// Description: File I/O operations for orders and driver stats
// ============================================================

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Order.h"
#include "DeliveryDriver.h"

// Fixed-size struct for binary file (BONUS)
struct OrderRecord {
    char   orderId[20];
    char   customerId[20];
    char   customerName[50];
    double totalAmount;
    char   status[20];
    int    itemCount;
};

class FileManager {
public:
    // Text file operations
    static void saveCompletedOrders(Order** orders, int count);
    static void saveDriverStats(DeliveryDriver** drivers, int count);

    // Binary file operations (BONUS)
    static void saveOrdersBinary(Order** orders, int count);
    static void loadOrderByPosition(int position);
};

#endif // FILEMANAGER_H