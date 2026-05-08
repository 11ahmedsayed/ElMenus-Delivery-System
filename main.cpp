// ============================================================
// File: main.cpp
// Description: ElMenus Food Delivery Management System
//              Menu-driven console application
// ============================================================

#include "include/Customer.h"
#include "include/DeliveryDriver.h"
#include "include/Order.h"
#include "include/FileManager.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

// ── Constants ─────────────────────────────────────────────
const int MAX_CUSTOMERS = 50;
const int MAX_DRIVERS   = 20;
const int MAX_ORDERS    = 100;

// ── Global Arrays (dynamic via pointers) ──────────────────
Customer*       customers[MAX_CUSTOMERS];
DeliveryDriver* drivers[MAX_DRIVERS];
Order*          orders[MAX_ORDERS];

int customerCount = 0;
int driverCount   = 0;
int orderCount    = 0;

// ── Helper: Clear input buffer ─────────────────────────────
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ── Helper: Get valid integer input ───────────────────────
int getIntInput(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clearInput(); return val; }
        std::cout << "[ERROR] Please enter a valid number." << std::endl;
        clearInput();
    }
}

// ── Helper: Get valid double input ────────────────────────
double getDoubleInput(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) { clearInput(); return val; }
        std::cout << "[ERROR] Please enter a valid positive number." << std::endl;
        clearInput();
    }
}

// ── Helper: Get non-empty string ──────────────────────────
std::string getStringInput(const std::string& prompt) {
    std::string val;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, val);
        if (!val.empty()) return val;
        std::cout << "[ERROR] Input cannot be empty." << std::endl;
    }
}

// ── Menu Display ──────────────────────────────────────────
void displayMenu() {
    std::cout << "\n+--------------------------------------------------+" << std::endl;
    std::cout << "|          ELMENUS MANAGEMENT SYSTEM v1.0          |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "|              USER MANAGEMENT                     |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 1.  Register New Customer                        |" << std::endl;
    std::cout << "| 2.  Register New Delivery Driver                 |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "|              ORDER MANAGEMENT                    |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 3.  Create New Order                             |" << std::endl;
    std::cout << "| 4.  Add Items to Order                           |" << std::endl;
    std::cout << "| 5.  Assign Driver to Order                       |" << std::endl;
    std::cout << "| 6.  Update Order Status                          |" << std::endl;
    std::cout << "| 7.  Display Order Details                        |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "|           INFORMATION & REPORTS                  |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 8.  Display Customer Information                 |" << std::endl;
    std::cout << "| 9.  Display Driver Information                   |" << std::endl;
    std::cout << "| 10. Compare Two Orders by Total                  |" << std::endl;
    std::cout << "| 11. Display System Statistics                    |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "|              FILE OPERATIONS                     |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 12. Save Completed Orders to File                |" << std::endl;
    std::cout << "| 13. Save Driver Statistics to File               |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "|          BONUS FEATURES (+10 Marks)              |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 14. [BONUS] Save Orders to Binary File           |" << std::endl;
    std::cout << "| 15. [BONUS] Load Order by Position (O(1))        |" << std::endl;
    std::cout << "| 16. [BONUS] Binary File Statistics               |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "| 17. Exit System                                  |" << std::endl;
    std::cout << "+--------------------------------------------------+" << std::endl;
    std::cout << "Choice: ";
}

// ── Menu Handlers ─────────────────────────────────────────

void registerCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        std::cout << "[ERROR] Maximum customers reached." << std::endl;
        return;
    }
    std::cout << "\n--- Register New Customer ---" << std::endl;
    std::string id    = getStringInput("  Customer ID   : ");
    std::string name  = getStringInput("  Full Name     : ");
    std::string phone = getStringInput("  Phone Number  : ");
    std::string addr  = getStringInput("  Address       : ");

    customers[customerCount++] = new Customer(id, name, phone, addr);
    std::cout << "[OK] Customer '" << name << "' registered successfully." << std::endl;
}

void registerDriver() {
    if (driverCount >= MAX_DRIVERS) {
        std::cout << "[ERROR] Maximum drivers reached." << std::endl;
        return;
    }
    std::cout << "\n--- Register New Delivery Driver ---" << std::endl;
    std::string id      = getStringInput("  Driver ID     : ");
    std::string name    = getStringInput("  Full Name     : ");
    std::string phone   = getStringInput("  Phone Number  : ");
    std::string vehicle = getStringInput("  Vehicle Type  : ");

    drivers[driverCount++] = new DeliveryDriver(id, name, phone, vehicle);
    std::cout << "[OK] Driver '" << name << "' registered successfully." << std::endl;
}

void createOrder() {
    if (orderCount >= MAX_ORDERS) {
        std::cout << "[ERROR] Maximum orders reached." << std::endl;
        return;
    }
    if (customerCount == 0) {
        std::cout << "[ERROR] No customers registered. Please register a customer first." << std::endl;
        return;
    }
    std::cout << "\n--- Create New Order ---" << std::endl;
    std::cout << "  Registered Customers:" << std::endl;
    for (int i = 0; i < customerCount; i++)
        std::cout << "    [" << i << "] " << customers[i]->getName()
                  << " (" << customers[i]->getUserId() << ")" << std::endl;

    int idx = getIntInput("  Select customer index: ");
    if (idx < 0 || idx >= customerCount) {
        std::cout << "[ERROR] Invalid customer index." << std::endl;
        return;
    }

    std::string orderId = getStringInput("  Order ID: ");
    orders[orderCount++] = new Order(orderId, customers[idx]);
    std::cout << "[OK] Order '" << orderId << "' created for " << customers[idx]->getName() << std::endl;
}

void addItemToOrder() {
    if (orderCount == 0) {
        std::cout << "[ERROR] No orders exist. Create an order first." << std::endl;
        return;
    }
    std::cout << "\n--- Add Items to Order ---" << std::endl;
    std::cout << "  Existing Orders:" << std::endl;
    for (int i = 0; i < orderCount; i++)
        std::cout << "    [" << i << "] " << orders[i]->getOrderId()
                  << " — " << orders[i]->getItemCount() << " item(s)" << std::endl;

    int idx = getIntInput("  Select order index: ");
    if (idx < 0 || idx >= orderCount) {
        std::cout << "[ERROR] Invalid order index." << std::endl;
        return;
    }

    std::string itemName = getStringInput("  Item Name  : ");
    double      price    = getDoubleInput("  Unit Price : ");
    int         qty      = getIntInput   ("  Quantity   : ");

    FoodItem item(itemName, price, qty);
    *orders[idx] += item;   // uses operator+=

    std::cout << "[OK] Added: ";
    item.displayItem();
}

void assignDriverToOrder() {
    if (orderCount == 0 || driverCount == 0) {
        std::cout << "[ERROR] Need at least one order and one driver." << std::endl;
        return;
    }
    std::cout << "\n--- Assign Driver to Order ---" << std::endl;
    std::cout << "  Orders:" << std::endl;
    for (int i = 0; i < orderCount; i++)
        std::cout << "    [" << i << "] " << orders[i]->getOrderId() << std::endl;

    int oIdx = getIntInput("  Select order index: ");
    if (oIdx < 0 || oIdx >= orderCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    std::cout << "  Drivers:" << std::endl;
    for (int i = 0; i < driverCount; i++)
        std::cout << "    [" << i << "] " << drivers[i]->getName()
                  << " (" << drivers[i]->getVehicleType() << ")" << std::endl;

    int dIdx = getIntInput("  Select driver index: ");
    if (dIdx < 0 || dIdx >= driverCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    orders[oIdx]->assignDriver(drivers[dIdx]);
    std::cout << "[OK] Driver '" << drivers[dIdx]->getName()
              << "' assigned to order '" << orders[oIdx]->getOrderId() << "'" << std::endl;
}

void updateOrderStatus() {
    if (orderCount == 0) { std::cout << "[ERROR] No orders exist." << std::endl; return; }

    std::cout << "\n--- Update Order Status ---" << std::endl;
    for (int i = 0; i < orderCount; i++)
        std::cout << "    [" << i << "] " << orders[i]->getOrderId()
                  << " — " << orderStatusToString(orders[i]->getStatus()) << std::endl;

    int idx = getIntInput("  Select order index: ");
    if (idx < 0 || idx >= orderCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    std::cout << "  Status Options:" << std::endl;
    std::cout << "    [0] Pending" << std::endl;
    std::cout << "    [1] Preparing" << std::endl;
    std::cout << "    [2] Out for Delivery" << std::endl;
    std::cout << "    [3] Delivered" << std::endl;
    std::cout << "    [4] Cancelled" << std::endl;

    int s = getIntInput("  Select new status: ");
    if (s < 0 || s > 4) { std::cout << "[ERROR] Invalid status." << std::endl; return; }

    OrderStatus newStatus = static_cast<OrderStatus>(s);
    orders[idx]->updateStatus(newStatus);
    std::cout << "[OK] Order status updated to: " << orderStatusToString(newStatus) << std::endl;

    if (newStatus == OrderStatus::DELIVERED) {
        std::cout << "[INFO] Driver earnings updated. Customer loyalty points added." << std::endl;
    }
}

void displayOrderDetails() {
    if (orderCount == 0) { std::cout << "[ERROR] No orders exist." << std::endl; return; }

    std::cout << "\n--- Display Order Details ---" << std::endl;
    for (int i = 0; i < orderCount; i++)
        std::cout << "    [" << i << "] " << orders[i]->getOrderId() << std::endl;

    int idx = getIntInput("  Select order index: ");
    if (idx < 0 || idx >= orderCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    orders[idx]->displayOrder();
}

void displayCustomerInfo() {
    if (customerCount == 0) { std::cout << "[ERROR] No customers registered." << std::endl; return; }

    std::cout << "\n--- Customer Information ---" << std::endl;
    for (int i = 0; i < customerCount; i++)
        std::cout << "    [" << i << "] " << customers[i]->getName() << std::endl;

    int idx = getIntInput("  Select customer index: ");
    if (idx < 0 || idx >= customerCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    customers[idx]->displayInfo();
    std::cout << "  Earnings value: " << std::fixed << std::setprecision(2)
              << customers[idx]->calculateEarnings() << " EGP" << std::endl;
}

void displayDriverInfo() {
    if (driverCount == 0) { std::cout << "[ERROR] No drivers registered." << std::endl; return; }

    std::cout << "\n--- Driver Information ---" << std::endl;
    for (int i = 0; i < driverCount; i++)
        std::cout << "    [" << i << "] " << drivers[i]->getName() << std::endl;

    int idx = getIntInput("  Select driver index: ");
    if (idx < 0 || idx >= driverCount) { std::cout << "[ERROR] Invalid index." << std::endl; return; }

    drivers[idx]->displayInfo();
}

void compareTwoOrders() {
    if (orderCount < 2) { std::cout << "[ERROR] Need at least 2 orders to compare." << std::endl; return; }

    std::cout << "\n--- Compare Two Orders ---" << std::endl;
    for (int i = 0; i < orderCount; i++)
        std::cout << "    [" << i << "] " << orders[i]->getOrderId()
                  << " — " << std::fixed << std::setprecision(2)
                  << orders[i]->calculateTotal() << " EGP" << std::endl;

    int a = getIntInput("  Select first order index : ");
    int b = getIntInput("  Select second order index: ");
    if (a < 0 || a >= orderCount || b < 0 || b >= orderCount) {
        std::cout << "[ERROR] Invalid index." << std::endl; return;
    }

    if (*orders[a] > *orders[b])
        std::cout << "  Order '" << orders[a]->getOrderId() << "' has a higher total ("
                  << orders[a]->calculateTotal() << " EGP)" << std::endl;
    else if (*orders[b] > *orders[a])
        std::cout << "  Order '" << orders[b]->getOrderId() << "' has a higher total ("
                  << orders[b]->calculateTotal() << " EGP)" << std::endl;
    else
        std::cout << "  Both orders have the same total." << std::endl;
}

void displaySystemStats() {
    std::cout << "\n========== SYSTEM STATISTICS ==========" << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Total Users     : " << User::getTotalUsers()    << std::endl;
    std::cout << "  Total Customers : " << customerCount            << std::endl;
    std::cout << "  Total Drivers   : " << driverCount              << std::endl;
    std::cout << "  Total Orders    : " << Order::getTotalOrders()  << std::endl;

    double revenue = 0.0;
    int    delivered = 0;
    for (int i = 0; i < orderCount; i++) {
        if (orders[i]->getStatus() == OrderStatus::DELIVERED) {
            revenue += orders[i]->calculateTotal();
            delivered++;
        }
    }
    std::cout << "  Delivered Orders: " << delivered  << std::endl;
    std::cout << "  Total Revenue   : " << revenue    << " EGP" << std::endl;
    std::cout << "=======================================" << std::endl;
}

// ── Free All Dynamic Memory ───────────────────────────────
void cleanup() {
    for (int i = 0; i < customerCount; i++) { delete customers[i]; customers[i] = nullptr; }
    for (int i = 0; i < driverCount;   i++) { delete drivers[i];   drivers[i]   = nullptr; }
    for (int i = 0; i < orderCount;    i++) { delete orders[i];     orders[i]    = nullptr; }
}

// ── Main ──────────────────────────────────────────────────
int main() {
    int choice = 0;

    do {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cout << "[ERROR] Invalid input." << std::endl;
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:  registerCustomer();    break;
            case 2:  registerDriver();      break;
            case 3:  createOrder();         break;
            case 4:  addItemToOrder();      break;
            case 5:  assignDriverToOrder(); break;
            case 6:  updateOrderStatus();   break;
            case 7:  displayOrderDetails(); break;
            case 8:  displayCustomerInfo(); break;
            case 9:  displayDriverInfo();   break;
            case 10: compareTwoOrders();    break;
            case 11: displaySystemStats();  break;
            case 12: FileManager::saveCompletedOrders(orders, orderCount); break;
            case 13: FileManager::saveDriverStats(drivers, driverCount);   break;
            case 14: FileManager::saveOrdersBinary(orders, orderCount);    break;
            case 15: {
                int pos = getIntInput("  Enter position (0-based): ");
                FileManager::loadOrderByPosition(pos);
                break;
            }
            case 16: {
                std::cout << "\n[INFO] Binary file record size: "
                          << sizeof(OrderRecord) << " bytes" << std::endl;
                std::cout << "[INFO] Access time is O(1) — position * record_size = byte offset" << std::endl;
                break;
            }
            case 17:
                std::cout << "\n[INFO] Freeing memory and exiting. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "[ERROR] Invalid choice. Please enter 1-17." << std::endl;
        }

    } while (choice != 17);

    cleanup();
    return 0;
}