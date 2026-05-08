// ============================================================
// File: FileManager.cpp
// Description: Text and binary file I/O operations
// ============================================================

#include "../include/FileManager.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>
#include <cstring>

// ── Text File: Save Completed Orders ──────────────────────

void FileManager::saveCompletedOrders(Order** orders, int count) {
    std::ofstream file("data/completed_orders.txt", std::ios::app);

    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open completed_orders.txt" << std::endl;
        return;
    }

    std::cout << "\n=== Saving Completed Orders ===" << std::endl;
    bool anyFound = false;

    for (int i = 0; i < count; i++) {
        if (orders[i]->getStatus() == OrderStatus::DELIVERED) {
            anyFound = true;

            // Write to screen and file simultaneously
            auto write = [&](std::ostream& out) {
                out << std::fixed << std::setprecision(2);
                out << "Order ID  : " << orders[i]->getOrderId() << std::endl;
                if (orders[i]->getCustomer())
                    out << "Customer  : " << orders[i]->getCustomer()->getName() << std::endl;
                if (orders[i]->getDriver())
                    out << "Driver    : " << orders[i]->getDriver()->getName() << std::endl;
                out << "Total     : " << orders[i]->calculateTotal() << " EGP" << std::endl;
                out << "Items     : " << orders[i]->getItemCount() << std::endl;
                out << "----------------------------" << std::endl;
            };

            write(std::cout);
            write(file);
        }
    }

    if (!anyFound)
        std::cout << "No completed orders found." << std::endl;

    file.close();
    std::cout << "Saved to data/completed_orders.txt" << std::endl;
}

// ── Text File: Save Driver Statistics ─────────────────────

void FileManager::saveDriverStats(DeliveryDriver** drivers, int count) {
    std::ofstream file("data/driver_stats.txt", std::ios::app);

    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open driver_stats.txt" << std::endl;
        return;
    }

    std::cout << "\n=== Saving Driver Statistics ===" << std::endl;

    for (int i = 0; i < count; i++) {
        double avg = (drivers[i]->getCompletedDeliveries() > 0)
                     ? drivers[i]->getTotalEarnings() / drivers[i]->getCompletedDeliveries()
                     : 0.0;

        auto write = [&](std::ostream& out) {
            out << std::fixed << std::setprecision(2);
            out << "Driver ID   : " << drivers[i]->getUserId()           << std::endl;
            out << "Name        : " << drivers[i]->getName()             << std::endl;
            out << "Vehicle     : " << drivers[i]->getVehicleType()      << std::endl;
            out << "Deliveries  : " << drivers[i]->getCompletedDeliveries() << std::endl;
            out << "Total Earned: " << drivers[i]->getTotalEarnings() << " EGP" << std::endl;
            out << "Avg/Delivery: " << avg                               << " EGP" << std::endl;
            out << "----------------------------"                        << std::endl;
        };

        write(std::cout);
        write(file);
    }

    file.close();
    std::cout << "Saved to data/driver_stats.txt" << std::endl;
}

// ── BONUS: Binary File — Save Orders ──────────────────────

void FileManager::saveOrdersBinary(Order** orders, int count) {
    std::ofstream file("data/orders.dat", std::ios::binary | std::ios::trunc);

    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open orders.dat" << std::endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        OrderRecord rec;
        std::memset(&rec, 0, sizeof(OrderRecord));

        std::strncpy(rec.orderId, orders[i]->getOrderId().c_str(), 19);
        if (orders[i]->getCustomer()) {
            std::strncpy(rec.customerId,   orders[i]->getCustomer()->getUserId().c_str(), 19);
            std::strncpy(rec.customerName, orders[i]->getCustomer()->getName().c_str(),   49);
        }
        rec.totalAmount = orders[i]->calculateTotal();
        std::strncpy(rec.status, orderStatusToString(orders[i]->getStatus()).c_str(), 19);
        rec.itemCount   = orders[i]->getItemCount();

        file.write(reinterpret_cast<char*>(&rec), sizeof(OrderRecord));
    }

    file.close();
    std::cout << count << " orders saved to data/orders.dat (binary)" << std::endl;
}

// ── BONUS: Binary File — Load Order by Position O(1) ──────

void FileManager::loadOrderByPosition(int position) {
    std::ifstream file("data/orders.dat", std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open orders.dat. Save orders first." << std::endl;
        return;
    }

    // O(1): jump directly to byte offset
    auto start = std::chrono::high_resolution_clock::now();

    file.seekg(position * sizeof(OrderRecord), std::ios::beg);

    OrderRecord rec;
    if (!file.read(reinterpret_cast<char*>(&rec), sizeof(OrderRecord))) {
        std::cout << "Position " << position << " does not exist in file." << std::endl;
        file.close();
        return;
    }

    auto end  = std::chrono::high_resolution_clock::now();
    auto ns   = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== Order at Position " << position << " ===" << std::endl;
    std::cout << "Order ID  : " << rec.orderId       << std::endl;
    std::cout << "Customer  : " << rec.customerName  << " (" << rec.customerId << ")" << std::endl;
    std::cout << "Total     : " << rec.totalAmount   << " EGP" << std::endl;
    std::cout << "Status    : " << rec.status        << std::endl;
    std::cout << "Items     : " << rec.itemCount     << std::endl;
    std::cout << "Retrieved in " << ns << " ns  (O(1) direct access)" << std::endl;

    file.close();
}