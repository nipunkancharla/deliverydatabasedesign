#include <iostream>
#include <string>
#include <limits>
#include "database_connection.h"
#include "user.h"
#include "order.h"
#include "location.h"

class DeliveryManagementSystem
{
private:
    User *currentUser;

    // Menu functions
    void showMainMenu();
    void showCustomerMenu();
    void showDeliveryPersonMenu();
    void showAdminMenu();

    // Customer operations
    void placeOrder();
    void viewOrders();
    void trackOrder();
    void updateProfile();

    // Delivery person operations
    void viewAssignedDeliveries();
    void updateDeliveryStatus();

    // Admin operations
    void manageUsers();
    void manageOrders();
    void generateReports();

public:
    DeliveryManagementSystem() : currentUser(nullptr) {}

    bool initialize();
    void run();
    void cleanup();
};

int main()
{
    DeliveryManagementSystem system;

    if (!system.initialize())
    {
        std::cerr << "Failed to initialize the system" << std::endl;
        return 1;
    }

    system.run();
    system.cleanup();

    return 0;
}

bool DeliveryManagementSystem::initialize()
{
    // Initialize database connection
    DatabaseConnection *db = DatabaseConnection::getInstance();
    return db->connect("localhost", "root", "your_password", "delivery_db");
}

void DeliveryManagementSystem::run()
{
    std::string username, password;
    bool running = true;

    while (running)
    {
        std::cout << "\nDelivery Management System\n";
        std::cout << "1. Login\n";
        std::cout << "2. Exit\n";
        std::cout << "Choose an option: ";

        int choice;
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            std::cout << "Username: ";
            std::cin >> username;
            std::cout << "Password: ";
            std::cin >> password;

            if (User::authenticate(username, password))
            {
                currentUser = User::findByUsername(username);
                showMainMenu();
            }
            else
            {
                std::cout << "Invalid credentials!\n";
            }
            break;

        case 2:
            running = false;
            break;

        default:
            std::cout << "Invalid option!\n";
        }
    }
}

void DeliveryManagementSystem::showMainMenu()
{
    if (!currentUser)
        return;

    switch (currentUser->getUserType())
    {
    case UserType::CUSTOMER:
        showCustomerMenu();
        break;

    case UserType::DELIVERY_PERSON:
        showDeliveryPersonMenu();
        break;

    case UserType::ADMIN:
        showAdminMenu();
        break;
    }
}

void DeliveryManagementSystem::cleanup()
{
    if (currentUser)
    {
        delete currentUser;
        currentUser = nullptr;
    }

    DatabaseConnection *db = DatabaseConnection::getInstance();
    db->disconnect();
}
