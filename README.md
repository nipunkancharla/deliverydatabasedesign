# Delivery Management System with ACID Transactions

## Project Overview

A robust, console-based application designed to manage high-concurrency delivery logistics. The system features a normalized MySQL schema and a Python controller that ensures data integrity using ACID transactions. It includes an automated audit trail for security and status tracking.

**Developer:** Kancharla Nipun (EE22B113)  
**Tech Stack:** Python, MySQL, MySQL Connector/C++ (Schema Design)

## Key Technical Features

- **Architected Database:** Designed a 4-table normalized schema (3NF) to efficiently track Users, Couriers, and Packages.
- **ACID Transactions:** Implemented `START TRANSACTION`, `COMMIT`, and `ROLLBACK` logic in the application layer. This prevents "Race Conditions" where a package might be assigned to a courier without marking the courier as 'Busy'.
- **Automated Auditing:** Deployed a Database Trigger (`after_shipment_update`) that automatically logs every status change to a separate history table (`shipment_logs`), ensuring an immutable audit trail.

## Database Structure

- `users`: Customer details.
- `couriers`: Driver availability and vehicle type.
- `packages`: Item details linked to Senders.
- `shipments`: The core transaction table linking Packages to Couriers.

## Setup Instructions

1.  **Database Setup:**

    - Open MySQL Workbench.
    - Run the script `sql/schema.sql` to build the tables.
    - Run the script `sql/triggers_and_procedures.sql` to install the security triggers.

2.  **Application Configuration:**

    - Open `src/main.py`.
    - Update the `password` field in the `create_connection()` function with your local MySQL root password.

3.  **Running the System:**
    ```bash
    python src/main.py
    ```

## Usage

1.  **New Order:** Create a package entry.
2.  **Assign Courier:** Uses ACID transactions to safely assign a driver.
3.  **Track Shipment:** View real-time status (joined with Courier and User data).
