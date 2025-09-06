#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <ctime>
#include "user.h"
#include "location.h"

enum class OrderStatus
{
    PENDING,
    CONFIRMED,
    PICKED_UP,
    IN_TRANSIT,
    DELIVERED,
    CANCELLED
};

class OrderItem
{
public:
    int productId;
    int quantity;
    double pricePerUnit;
    double totalPrice;
};

class Order
{
private:
    int orderId;
    int customerId;
    int deliveryPersonId;
    int pickupLocationId;
    int deliveryLocationId;
    time_t orderDate;
    time_t requiredDeliveryDate;
    OrderStatus status;
    double totalAmount;
    std::vector<OrderItem> items;

public:
    // Constructors
    Order();
    Order(int customerId, int pickupLocationId, int deliveryLocationId,
          time_t requiredDeliveryDate);

    // Getters
    int getOrderId() const { return orderId; }
    int getCustomerId() const { return customerId; }
    int getDeliveryPersonId() const { return deliveryPersonId; }
    OrderStatus getStatus() const { return status; }
    double getTotalAmount() const { return totalAmount; }

    // Setters
    void setDeliveryPerson(int deliveryPersonId);
    void setStatus(OrderStatus newStatus);
    void addItem(const OrderItem &item);
    void removeItem(int productId);

    // Database operations
    bool save();
    bool update();
    bool cancel();
    static Order *findById(int id);
    static std::vector<Order> findByCustomer(int customerId);
    static std::vector<Order> findByDeliveryPerson(int deliveryPersonId);

    // Order status management
    bool updateStatus(OrderStatus newStatus, const std::string &notes);
    std::vector<std::pair<time_t, OrderStatus>> getStatusHistory() const;
};

#endif // ORDER_H
