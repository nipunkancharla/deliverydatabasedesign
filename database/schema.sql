-- Delivery Database Management System Schema

-- Users table (stores both customers and delivery personnel)
CREATE TABLE Users (
    user_id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    full_name VARCHAR(100) NOT NULL,
    email VARCHAR(100) UNIQUE NOT NULL,
    phone VARCHAR(20) NOT NULL,
    user_type ENUM('customer', 'delivery_person', 'admin') NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- Delivery Zones
CREATE TABLE Delivery_Zones (
    zone_id INT PRIMARY KEY AUTO_INCREMENT,
    zone_name VARCHAR(100) NOT NULL,
    description TEXT,
    status ENUM('active', 'inactive') DEFAULT 'active'
);

-- Locations
CREATE TABLE Locations (
    location_id INT PRIMARY KEY AUTO_INCREMENT,
    address_line1 VARCHAR(255) NOT NULL,
    address_line2 VARCHAR(255),
    city VARCHAR(100) NOT NULL,
    state VARCHAR(100) NOT NULL,
    postal_code VARCHAR(20) NOT NULL,
    country VARCHAR(100) NOT NULL DEFAULT 'India',
    zone_id INT,
    FOREIGN KEY (zone_id) REFERENCES Delivery_Zones(zone_id)
);

-- Products
CREATE TABLE Products (
    product_id INT PRIMARY KEY AUTO_INCREMENT,
    product_name VARCHAR(255) NOT NULL,
    description TEXT,
    price DECIMAL(10, 2) NOT NULL,
    weight DECIMAL(10, 2),  -- in kg
    status ENUM('available', 'unavailable') DEFAULT 'available'
);

-- Orders
CREATE TABLE Orders (
    order_id INT PRIMARY KEY AUTO_INCREMENT,
    customer_id INT NOT NULL,
    delivery_person_id INT,
    pickup_location_id INT NOT NULL,
    delivery_location_id INT NOT NULL,
    order_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    required_delivery_date DATE,
    status ENUM('pending', 'confirmed', 'picked_up', 'in_transit', 'delivered', 'cancelled') DEFAULT 'pending',
    total_amount DECIMAL(10, 2) NOT NULL,
    FOREIGN KEY (customer_id) REFERENCES Users(user_id),
    FOREIGN KEY (delivery_person_id) REFERENCES Users(user_id),
    FOREIGN KEY (pickup_location_id) REFERENCES Locations(location_id),
    FOREIGN KEY (delivery_location_id) REFERENCES Locations(location_id)
);

-- Order Items
CREATE TABLE Order_Items (
    order_item_id INT PRIMARY KEY AUTO_INCREMENT,
    order_id INT NOT NULL,
    product_id INT NOT NULL,
    quantity INT NOT NULL,
    price_per_unit DECIMAL(10, 2) NOT NULL,
    total_price DECIMAL(10, 2) NOT NULL,
    FOREIGN KEY (order_id) REFERENCES Orders(order_id),
    FOREIGN KEY (product_id) REFERENCES Products(product_id)
);

-- Delivery Status
CREATE TABLE Delivery_Status (
    status_id INT PRIMARY KEY AUTO_INCREMENT,
    order_id INT NOT NULL,
    status_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    status_type ENUM('order_placed', 'confirmed', 'picked_up', 'in_transit', 'delivered', 'cancelled') NOT NULL,
    location_id INT,
    notes TEXT,
    FOREIGN KEY (order_id) REFERENCES Orders(order_id),
    FOREIGN KEY (location_id) REFERENCES Locations(location_id)
);

-- Indexes for better performance
CREATE INDEX idx_users_user_type ON Users(user_type);
CREATE INDEX idx_orders_status ON Orders(status);
CREATE INDEX idx_orders_customer ON Orders(customer_id);
CREATE INDEX idx_orders_delivery_person ON Orders(delivery_person_id);
CREATE INDEX idx_delivery_status_order ON Delivery_Status(order_id);
