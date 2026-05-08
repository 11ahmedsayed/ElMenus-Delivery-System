// ============================================================
// File: User.cpp
// Description: Implementation of the abstract User base class
// ============================================================

#include "../include/User.h"

// Static member definition
int User::totalUsers = 0;

// Default constructor
User::User() : userId(""), name(""), phoneNumber("") {
    totalUsers++;
}

// Parameterized constructor
User::User(const std::string& id, const std::string& n, const std::string& phone)
    : userId(id), name(n), phoneNumber(phone) {
    totalUsers++;
}

// Virtual destructor
User::~User() {
    totalUsers--;
}

// Static getter
int User::getTotalUsers() { return totalUsers; }

// Getters
std::string User::getUserId()      const { return userId; }
std::string User::getName()        const { return name; }
std::string User::getPhoneNumber() const { return phoneNumber; }