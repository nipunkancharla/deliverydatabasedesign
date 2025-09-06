#ifndef USER_H
#define USER_H

#include <string>
#include "database_connection.h"

enum class UserType
{
    CUSTOMER,
    DELIVERY_PERSON,
    ADMIN
};

class User
{
private:
    int userId;
    std::string username;
    std::string passwordHash;
    std::string fullName;
    std::string email;
    std::string phone;
    UserType userType;

public:
    // Constructors
    User();
    User(const std::string &username, const std::string &fullName,
         const std::string &email, const std::string &phone, UserType type);

    // Getters
    int getUserId() const { return userId; }
    std::string getUsername() const { return username; }
    std::string getFullName() const { return fullName; }
    std::string getEmail() const { return email; }
    std::string getPhone() const { return phone; }
    UserType getUserType() const { return userType; }

    // Setters
    void setUsername(const std::string &username);
    void setFullName(const std::string &fullName);
    void setEmail(const std::string &email);
    void setPhone(const std::string &phone);
    void setUserType(UserType type);

    // Database operations
    bool save();
    bool update();
    bool remove();
    static User *findById(int id);
    static User *findByUsername(const std::string &username);

    // Authentication
    static bool authenticate(const std::string &username, const std::string &password);
    bool changePassword(const std::string &oldPassword, const std::string &newPassword);
};

#endif // USER_H
