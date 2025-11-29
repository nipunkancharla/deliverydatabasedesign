import mysql.connector
from mysql.connector import Error
import os
from dotenv import load_dotenv

def create_connection():
    """ Establish connection to the MySQL Server """
    try:
        connection = mysql.connector.connect(
            host=os.getenv('DB_HOST'),      # Reads from .env
            database=os.getenv('DB_NAME'),  # Reads from .env
            user=os.getenv('DB_USER'),      # Reads from .env
            password=os.getenv('DB_PASSWORD') # Reads from .env
        )
        return connection
    except Error as e:
        print(f"Error connecting to MySQL: {e}")
        return None

def new_order(conn):
    """ Resume Feature: Robust Data Entry """
    cursor = conn.cursor()
    print("\n--- NEW PACKAGE ORDER ---")
    
    # 1. Show users to pick from (Simulation of a login)
    cursor.execute("SELECT user_id, name FROM users")
    users = cursor.fetchall()
    for u in users:
        print(f"ID: {u[0]} | Name: {u[1]}")
    
    sender_id = input("Enter Sender ID: ")
    details = input("Package Description: ")
    weight = input("Weight (kg): ")
    
    try:
        query = "INSERT INTO packages (sender_id, details, weight_kg) VALUES (%s, %s, %s)"
        cursor.execute(query, (sender_id, details, weight))
        conn.commit() # Save changes
        print(f"✅ Success! Package ID {cursor.lastrowid} created.")
    except Error as e:
        print(f"❌ Failed to add order: {e}")

def assign_courier(conn):
    """ 
    UPGRADED: Uses ACID Transactions.
    Ensures that we never create a shipment without successfully 
    marking the courier as busy.
    """
    cursor = conn.cursor()
    print("\n--- ASSIGN COURIER (SAFE MODE) ---")
    
    # 1. Show pending packages
    print("Pending Packages:")
    cursor.execute("""
        SELECT p.package_id, p.details 
        FROM packages p 
        LEFT JOIN shipments s ON p.package_id = s.package_id 
        WHERE s.shipment_id IS NULL
    """)
    packages = cursor.fetchall()
    
    if not packages:
        print("No pending packages found.")
        return

    for p in packages:
        print(f"Pkg ID: {p[0]} | {p[1]}")
        
    pkg_id = input("Enter Package ID to assign: ")
    
    # 2. Show available couriers
    cursor.execute("SELECT courier_id, name, vehicle_type FROM couriers WHERE is_available = 1")
    couriers = cursor.fetchall()
    print("\nAvailable Couriers:")
    for c in couriers:
        print(f"ID: {c[0]} | {c[1]} ({c[2]})")
        
    cour_id = input("Enter Courier ID: ")

    # === THE FIX IS HERE ===
    # We must explicitly close the previous read-mode 
    # before starting a new transaction.
    cursor.fetchall() 
    conn.commit() 
    # =======================
    
    try:
        # 1. Start the Transaction (Safety Net ON)
        conn.start_transaction()

        # Step A: Create the shipment
        query1 = "INSERT INTO shipments (package_id, courier_id, status) VALUES (%s, %s, 'In Transit')"
        cursor.execute(query1, (pkg_id, cour_id))

        # Step B: Mark courier as busy
        query2 = "UPDATE couriers SET is_available = 0 WHERE courier_id = %s"
        cursor.execute(query2, (cour_id,))

        # 2. Commit (Save both changes simultaneously)
        conn.commit()
        print("✅ Transaction Successful! Shipment created and Courier updated.")

    except Error as e:
        # 3. Rollback (Undo everything if ANY error happens)
        conn.rollback()
        print(f"❌ Critical Error: {e}")
        print("🔄 Rolling back changes... Database is clean.")

def track_package(conn):
    """ Resume Feature: Retrieval """
    print("\n--- TRACK PACKAGE ---")
    pkg_id = input("Enter Package ID: ")
    
    cursor = conn.cursor()
    # A JOIN query to pull data from 3 tables at once
    query = """
    SELECT p.details, s.status, c.name, u.name
    FROM packages p
    JOIN shipments s ON p.package_id = s.package_id
    JOIN couriers c ON s.courier_id = c.courier_id
    JOIN users u ON p.sender_id = u.user_id
    WHERE p.package_id = %s
    """
    
    cursor.execute(query, (pkg_id,))
    result = cursor.fetchone()
    
    if result:
        print(f"\n📦 Item: {result[0]}")
        print(f"🔄 Status: {result[1]}")
        print(f"🚚 Courier: {result[2]}")
        print(f"👤 Sender: {result[3]}")
    else:
        print("❌ Package not found or not yet shipped.")

def main():
    conn = create_connection()
    if conn is None:
        return

    while True:
        print("\n=== DELIVERY SYSTEM (DB CONNECTED) ===")
        print("1. New Order")
        print("2. Assign Courier")
        print("3. Track Shipment")
        print("4. Exit")
        
        choice = input("Select option: ")
        
        if choice == '1':
            new_order(conn)
        elif choice == '2':
            assign_courier(conn)
        elif choice == '3':
            track_package(conn)
        elif choice == '4':
            print("Closing connection...")
            conn.close()
            break
        else:
            print("Invalid option.")

if __name__ == "__main__":
    main()