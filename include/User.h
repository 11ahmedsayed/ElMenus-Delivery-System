// ============================================================
// File: User.h
// Description: Abstract base class for all system users
// ============================================================

#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    std::string userId;
    std::string name;
    std::string phoneNumber;

    static int totalUsers;

public:
    // Constructors & destructor
    User();
    User(const std::string& id, const std::string& name, const std::string& phone);
    virtual ~User();

    // Pure virtual functions (must be implemented by subclasses)
    virtual void   displayInfo()        const = 0;
    virtual double calculateEarnings()  const = 0;

    // Static
    static int getTotalUsers();

    // Getters
    std::string getUserId()      const;
    std::string getName()        const;
    std::string getPhoneNumber() const;
};

#endif // USER_H