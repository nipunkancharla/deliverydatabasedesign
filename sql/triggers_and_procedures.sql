-- AUTOMATION & SECURITY LAYER
-- Description: Contains Triggers for audit logging and stored procedures.

USE delivery_db;

-- 1. Create Audit Table (The History Log)
CREATE TABLE IF NOT EXISTS shipment_logs (
    log_id INT AUTO_INCREMENT PRIMARY KEY,
    shipment_id INT,
    old_status VARCHAR(50),
    new_status VARCHAR(50),
    change_timestamp TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- 2. Create Trigger (The Automatic Watchdog)
-- Automatically records any status change in the shipment_logs table.
DROP TRIGGER IF EXISTS after_shipment_update;

DELIMITER //
CREATE TRIGGER after_shipment_update
AFTER UPDATE ON shipments
FOR EACH ROW
BEGIN
    IF OLD.status <> NEW.status THEN
        INSERT INTO shipment_logs (shipment_id, old_status, new_status)
        VALUES (OLD.shipment_id, OLD.status, NEW.status);
    END IF;
END;
//
DELIMITER ;