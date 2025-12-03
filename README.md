# Mart Inventory Management System (MIMS)

![C++](https://img.shields.io/badge/Language-C++-blue.svg)
![Status](https://img.shields.io/badge/Status-Completed-green.svg)

MIMS is a console-based retail application designed to simulate the day-to-day operations of a small mart. It serves two distinct user groups: **Vendors** (Store Admins) and **Customers**.

The system utilizes persistent file storage to ensure inventory data is saved between sessions and generates itemized bills for customers upon checkout.

## 🚀 Features

### 👨‍💼 Vendor Mode (Admin)
* **Category Management:** Create and organize products into specific departments (e.g., Electronics, Produce).
* **Product Management:** Add new items, update prices, and restock inventory.
* **Low Stock Alerts:** Automatic warnings for items with stock levels below 5 units.
* **Data Persistence:** All changes are automatically saved to `inventory_data.txt`.

### 🛒 Customer Mode
* **Browse & Search:** View products by category or search globally by name.
* **Shopping Cart:** Add items to a dynamic cart (Linked List implementation).
* **Checkout System:** Calculates totals, taxes (8%), and updates global inventory.
* **Bill Generation:** Exports a formatted receipt to `bill.txt`.

## 🛠️ Technical Concepts
This project demonstrates proficiency in core C++ concepts:
* **Data Structures:**
    * **Linked Lists:** Used for Products and Shopping Cart items to allow dynamic memory allocation.
    * **Vectors:** Used for managing Categories.
* **File I/O:** Reading/Writing inventory databases and generating receipt files.
* **OOP Principles:** Utilization of Classes, Structs, Constructors, and Destructors for memory management.
* **Input Validation:** Robust error handling for user inputs to prevent crashes.

## 💻 How to Run

1.  **Clone the repository**
    ```bash
    git clone [https://github.com/BiploveDahal2/MIMS.git](https://github.com/BiploveDahal2/MIMS.git)
    cd MIMS
    ```

2.  **Compile the code**
    You need a C++ compiler (like G++).
    ```bash
    g++ MIMS.cpp -o MIMS
    ```

3.  **Run the application**
    * **Windows:**
        ```bash
        MIMS.exe
        ```
    * **Mac/Linux:**
        ```bash
        ./MIMS
        ```

## 📂 File Structure
* `MIMS.cpp`: The main source code.
* `inventory_data.txt`: The database file storing Categories, IDs, Names, Prices, and Stock.
* `bill.txt`: Generated dynamically when a customer completes a purchase.

## 🔮 Future Enhancements
* Implementation of User Authentication (Login/Sign up) for Vendors.
* Integration of a Graphical User Interface (GUI).
* Sales history tracking and "Best Seller" reports.

---
*Created by Biplob Dahal*
