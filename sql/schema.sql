-- DELIVERY MANAGEMENT SYSTEM - DATABASE SCHEMA
-- Architected by: Kancharla Nipun
-- Description: Normalized schema for tracking Users, Couriers, Packages, and Shipments.

CREATE DATABASE IF NOT EXISTS delivery_db;
USE delivery_db;

-- 1. Users (Customers)
CREATE TABLE IF NOT EXISTS users (
    user_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    phone VARCHAR(15),
    address VARCHAR(255)
);

-- 2. Couriers (Drivers)
CREATE TABLE IF NOT EXISTS couriers (
    courier_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    vehicle_type VARCHAR(50), 
    is_available BOOLEAN DEFAULT TRUE
);

-- 3. Packages (Inventory)
CREATE TABLE IF NOT EXISTS packages (
    package_id INT AUTO_INCREMENT PRIMARY KEY,
    sender_id INT, 
    details VARCHAR(255),
    weight_kg DECIMAL(5,2),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (sender_id) REFERENCES users(user_id)
);

-- 4. Shipments (Transactions)
CREATE TABLE IF NOT EXISTS shipments (
    shipment_id INT AUTO_INCREMENT PRIMARY KEY,
    package_id INT,
    courier_id INT,
    status ENUM('Pending', 'In Transit', 'Delivered') DEFAULT 'Pending',
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (package_id) REFERENCES packages(package_id),
    FOREIGN KEY (courier_id) REFERENCES couriers(courier_id)
);

-- 5. Dummy Data Seed
INSERT INTO users (name, phone, address) VALUES 
('Alice Smith', '555-0101', '123 Maple Street'),
('Bob Jones', '555-0202', '456 Oak Avenue');

INSERT INTO couriers (name, vehicle_type, is_available) VALUES 
('Driver Dave', 'Van', TRUE),
('Biker Ben', 'Motorcycle', TRUE);