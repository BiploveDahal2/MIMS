#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

// Product structure (Linked List Node)
struct Product {
    int id;
    string name; 
    double price;
    int stock;
    Product* next;
};

// Cart item structure
struct CartItem {
    int id;
    string name;
    int quantity;
    double total;
    CartItem* next;
};

// Category class
class Category {
public:
    string name;
    Product* products;

    Category(string n) : name(n), products(nullptr) {}

    // Destructor to prevent memory leaks
    ~Category() {
        Product* temp = products;
        while (temp != nullptr) {
            Product* next = temp->next;
            delete temp;
            temp = next;
        }
    }

    // Add product to category
    void addProduct(int id, const string& n, double p, int s) {
        Product* newProduct = new Product;
        newProduct->id = id;
        newProduct->name = n;
        newProduct->price = p;
        newProduct->stock = s;
        newProduct->next = nullptr;

        if (products == nullptr) {
            products = newProduct;
        } else {
            Product* temp = products;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newProduct;
        }
    }

    // Display all products in category
    void displayProducts() {
        if (products == nullptr) {
            cout << "  (No products available in this category)\n";
            return;
        }
        cout << "\nCategory: " << name << "\n";
        cout << "--------------------------------------------------------\n";
        cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(12) << "Price" << "Stock\n";
        cout << "--------------------------------------------------------\n";

        Product* temp = products;
        while (temp != nullptr) {
            cout << left << setw(8) << temp->id 
                 << setw(20) << temp->name 
                 << "$" << fixed << setprecision(2) << setw(11) << temp->price 
                 << temp->stock;
            
            if(temp->stock < 5) cout << "  [LOW STOCK]";
            
            cout << endl;
            temp = temp->next;
        }
        cout << "--------------------------------------------------------\n";
    }

    // Find product by ID
    Product* findProduct(int id) {
        Product* temp = products;
        while (temp != nullptr) {
            if (temp->id == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    // Update product stock
    void updateStock(int id, int newStock) {
        Product* product = findProduct(id);
        if (product != nullptr) {
            product->stock = newStock;
            cout << "Stock updated! New stock for " << product->name << ": " << newStock << endl;
        } else {
            cout << "Product not found!" << endl;
        }
    }

    // Update product price
    void updatePrice(int id, double newPrice) {
        Product* product = findProduct(id);
        if (product != nullptr) {
            product->price = newPrice;
            cout << "Price updated! New price for " << product->name << ": $" << fixed << setprecision(2) << newPrice << endl;
        } else {
            cout << "Product not found!" << endl;
        }
    }

    // Remove product
    bool removeProduct(int id) {
        if (products == nullptr) return false;

        if (products->id == id) {
            Product* temp = products;
            products = products->next;
            delete temp;
            return true;
        }

        Product* prev = products;
        Product* curr = products->next;

        while (curr != nullptr) {
            if (curr->id == id) {
                prev->next = curr->next;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    // Save category to file
    void saveToFile(ofstream& file) {
        Product* temp = products;
        while (temp != nullptr) {
            file << name << "|" << temp->id << "|" << temp->name << "|" 
                 << temp->price << "|" << temp->stock << "\n";
            temp = temp->next;
        }
    }
};

// Shopping Cart class
class ShoppingCart {
public:
    CartItem* items;
    double total;

    ShoppingCart() : items(nullptr), total(0) {}

    ~ShoppingCart() {
        clearCart();
    }

    void addItem(Product* product, int quantity) {
        if (product == nullptr || quantity <= 0) return;

        CartItem* temp = items;
        while (temp != nullptr) {
            if (temp->id == product->id) {
                temp->quantity += quantity;
                temp->total = temp->quantity * product->price;
                total += quantity * product->price;
                return;
            }
            temp = temp->next;
        }

        CartItem* newItem = new CartItem;
        newItem->id = product->id;
        newItem->name = product->name;
        newItem->quantity = quantity;
        newItem->total = quantity * product->price;
        newItem->next = nullptr;

        if (items == nullptr) {
            items = newItem;
        } else {
            CartItem* last = items;
            while (last->next != nullptr) {
                last = last->next;
            }
            last->next = newItem;
        }

        total += newItem->total;
    }

    void removeItem(int id) {
        if (items == nullptr) {
            cout << "Cart is empty!" << endl;
            return;
        }

        if (items->id == id) {
            CartItem* temp = items;
            total -= temp->total;
            items = items->next;
            delete temp;
            cout << "Item removed from cart!" << endl;
            return;
        }

        CartItem* prev = items;
        CartItem* curr = items->next;

        while (curr != nullptr) {
            if (curr->id == id) {
                total -= curr->total;
                prev->next = curr->next;
                delete curr;
                cout << "Item removed from cart!" << endl;
                return;
            }
            prev = curr;
            curr = curr->next;
        }

        cout << "Item not found in cart!" << endl;
    }

    void displayCart() {
        if (items == nullptr) {
            cout << "\n[Your cart is empty]\n";
            return;
        }

        cout << "\n----------------- Shopping Cart -----------------\n";
        cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(10) << "Qty" << "Total\n";
        cout << "-------------------------------------------------\n";

        CartItem* temp = items;
        while (temp != nullptr) {
            cout << left << setw(8) << temp->id 
                 << setw(20) << temp->name 
                 << setw(10) << temp->quantity 
                 << "$" << fixed << setprecision(2) << temp->total << endl;
            temp = temp->next;
        }

        cout << "-------------------------------------------------\n";
        cout << right << setw(38) << "Grand Total: $" << total << endl;
        cout << "-------------------------------------------------\n";
    }

    void clearCart() {
        while (items != nullptr) {
            CartItem* temp = items;
            items = items->next;
            delete temp;
        }
        items = nullptr;
        total = 0;
    }

    void generateBill() {
        if (items == nullptr) {
            cout << "Cart is empty! Nothing to checkout." << endl;
            return;
        }

        ofstream billFile("bill.txt");
        if (!billFile) {
            cout << "Error creating bill file!\n";
            return;
        }

        billFile << "========================================\n";
        billFile << "             C++ SUPERSTORE             \n";
        billFile << "========================================\n";
        billFile << left << setw(8) << "ID" << setw(20) << "Name" << setw(5) << "Qty" << "Price\n";
        billFile << "----------------------------------------\n";

        CartItem* temp = items;
        while (temp != nullptr) {
            billFile << left << setw(8) << temp->id 
                     << setw(20) << temp->name 
                     << setw(5) << temp->quantity 
                     << "$" << fixed << setprecision(2) << temp->total << endl;
            temp = temp->next;
        }

        double tax = total * 0.08; // 8% Tax
        double grandTotal = total + tax;

        billFile << "----------------------------------------\n";
        billFile << "Subtotal:    $" << total << endl;
        billFile << "Tax (8%):    $" << tax << endl;
        billFile << "========================================\n";
        billFile << "GRAND TOTAL: $" << grandTotal << endl;
        billFile << "========================================\n";
        billFile << "        Thank you for shopping!         \n";

        billFile.close();
        cout << "\nBill generated successfully! check 'bill.txt'\n";
    }
};

// Inventory Management System class
class InventorySystem {
private:
    vector<Category*> categories;
    ShoppingCart cart;
    const string dataFile = "inventory_data.txt";

    int getIntInput(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                if (value >= minVal && value <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                    return value;
                } else {
                    cout << "  > Invalid range. Please enter between " << minVal << " and " << maxVal << ".\n";
                }
            } else {
                cout << "  > Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    double getDoubleInput(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            } else {
                cout << "  > Invalid input. Enter a positive number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    bool isIdUnique(int id) {
        for(auto cat : categories) {
            if(cat->findProduct(id) != nullptr) return false;
        }
        return true;
    }

    void loadData() {
        ifstream file(dataFile);
        if (!file) {
            cout << "No data file found. Creating sample data...\n";
            initializeSampleData(); // This is where we create the 4 hardcoded categories
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string segment;
            vector<string> parts;

            while(getline(ss, segment, '|')) {
                parts.push_back(segment);
            }

            if (parts.size() < 5) continue; 

            try {
                string catName = parts[0];
                int id = stoi(parts[1]);
                string prodName = parts[2];
                double price = stod(parts[3]);
                int stock = stoi(parts[4]);

                Category* category = nullptr;
                for (auto cat : categories) {
                    if (cat->name == catName) {
                        category = cat;
                        break;
                    }
                }

                if (category == nullptr) {
                    category = new Category(catName);
                    categories.push_back(category);
                }

                category->addProduct(id, prodName, price, stock);

            } catch (...) {
                continue; 
            }
        }
        file.close();
    }

    void saveData() {
        ofstream file(dataFile);
        if (!file) {
            cout << "Error saving data!\n";
            return;
        }
        for (auto category : categories) {
            category->saveToFile(file);
        }
        file.close();
    }

    // ---------------------------------------------------------
    // THIS IS THE SECTION WHERE 4 CATEGORIES ARE HARDCODED
    // ---------------------------------------------------------
    void initializeSampleData() {
        cout << "Initializing 4 Default Categories and Items...\n";

        // 1. Electronics Category
        Category* elec = new Category("Electronics");
        elec->addProduct(101, "Gaming Laptop", 1200.00, 5);
        elec->addProduct(102, "Smartphone", 899.99, 15);
        categories.push_back(elec);

        // 2. Clothing Category
        Category* cloth = new Category("Clothing");
        cloth->addProduct(201, "Men's T-Shirt", 15.50, 50);
        cloth->addProduct(202, "Denim Jeans", 45.00, 30);
        categories.push_back(cloth);

        // 3. Home & Garden Category
        Category* home = new Category("Home & Garden");
        home->addProduct(301, "Coffee Table", 75.00, 10);
        home->addProduct(302, "Table Lamp", 22.50, 20);
        categories.push_back(home);

        // 4. Books Category
        Category* books = new Category("Books");
        books->addProduct(401, "Learn C++", 35.00, 25);
        books->addProduct(402, "Sci-Fi Novel", 12.99, 40);
        categories.push_back(books);

        saveData(); // Save to file so they persist
    }

public:
    InventorySystem() {
        loadData();
    }

    ~InventorySystem() {
        for (Category* cat : categories) {
            delete cat;
        }
        saveData();
    }

    void displayMainMenu() {
        cout << "\n========================================\n";
        cout << "      INVENTORY MANAGEMENT SYSTEM       \n";
        cout << "========================================\n";
        cout << "1. Vendor Mode (Admin)\n";
        cout << "2. Customer Mode\n";
        cout << "3. Exit\n";
        cout << "========================================\n";
    }

    void displayVendorMenu() {
        cout << "\n--- VENDOR DASHBOARD ---\n";
        cout << "1. Create New Category\n";
        cout << "2. Add New Product\n";
        cout << "3. View Products by Category\n";
        cout << "4. Delete Product\n";
        cout << "5. Update Price\n";
        cout << "6. Update Stock\n";
        cout << "7. View Low Stock Alerts\n";
        cout << "0. Back to Main Menu\n";
        cout << "------------------------\n";
    }

    void displayCustomerMenu() {
        cout << "\n--- CUSTOMER STORE ---\n";
        cout << "1. Browse by Category\n";
        cout << "2. Search Product by Name\n";
        cout << "3. View Cart\n";
        cout << "4. Remove Item from Cart\n";
        cout << "5. Checkout & Bill\n";
        cout << "0. Back to Main Menu\n";
        cout << "----------------------\n";
    }

    void vendorMode() {
        int choice;
        do {
            displayVendorMenu();
            choice = getIntInput("Enter choice: ", 0, 7);

            switch (choice) {
                case 1: createCategory(); break;
                case 2: addProduct(); break;
                case 3: viewCategory(); break;
                case 4: deleteProduct(); break;
                case 5: updatePrice(); break;
                case 6: updateStock(); break;
                case 7: checkLowStock(); break;
                case 0: break;
            }
            if(choice != 0 && choice != 3 && choice != 7) saveData();
        } while (choice != 0);
    }

    void checkLowStock() {
        cout << "\n--- LOW STOCK ALERTS (Under 5 items) ---\n";
        bool found = false;
        for(auto cat : categories) {
            Product* temp = cat->products;
            while(temp != nullptr) {
                if(temp->stock < 5) {
                    cout << "ID: " << temp->id << " | Name: " << temp->name 
                         << " | Stock: " << temp->stock << " | Category: " << cat->name << endl;
                    found = true;
                }
                temp = temp->next;
            }
        }
        if(!found) cout << "All stock levels are healthy.\n";
    }

    void createCategory() {
        cout << "Enter new category name: ";
        string name;
        getline(cin, name);

        if (name.empty()) return;

        for (const auto& cat : categories) {
            if (cat->name == name) {
                cout << "Category already exists!\n";
                return;
            }
        }
        categories.push_back(new Category(name));
        cout << "Category created!\n";
    }

    void addProduct() {
        if (categories.empty()) {
            cout << "Create a category first.\n";
            return;
        }

        viewAllCategories();
        int catIdx = getIntInput("Select Category ID: ", 1, categories.size()) - 1;

        int id = getIntInput("Enter Product ID: ");
        if (!isIdUnique(id)) {
            cout << "Error: Product ID " << id << " already exists in the system.\n";
            return;
        }

        cout << "Enter Product Name: ";
        string name;
        getline(cin, name);

        double price = getDoubleInput("Enter Price: ");
        int stock = getIntInput("Enter Stock Quantity: ", 0);

        categories[catIdx]->addProduct(id, name, price, stock);
        cout << "Product added successfully!\n";
    }

    void viewCategory() {
        if (categories.empty()) return;
        viewAllCategories();
        int catIdx = getIntInput("Select Category ID: ", 1, categories.size()) - 1;
        categories[catIdx]->displayProducts();
    }

    void deleteProduct() {
        if (categories.empty()) return;
        viewAllCategories();
        int catIdx = getIntInput("Select Category ID: ", 1, categories.size()) - 1;
        categories[catIdx]->displayProducts();

        int id = getIntInput("Enter ID to delete: ");
        if (categories[catIdx]->removeProduct(id))
            cout << "Product deleted.\n";
        else
            cout << "Product not found.\n";
    }

    void updatePrice() {
        int id = getIntInput("Enter Product ID to update: ");
        for(auto cat : categories) {
            if(cat->findProduct(id)) {
                double price = getDoubleInput("Enter new price: ");
                cat->updatePrice(id, price);
                return;
            }
        }
        cout << "Product ID not found.\n";
    }

    void updateStock() {
        int id = getIntInput("Enter Product ID to update: ");
        for(auto cat : categories) {
            if(cat->findProduct(id)) {
                int stock = getIntInput("Enter new stock count: ", 0);
                cat->updateStock(id, stock);
                return;
            }
        }
        cout << "Product ID not found.\n";
    }

    void viewAllCategories() {
        cout << "\nAvailable Categories:\n";
        for (size_t i = 0; i < categories.size(); i++) {
            cout << i + 1 << ". " << categories[i]->name << endl;
        }
    }

    void customerMode() {
        int choice;
        do {
            displayCustomerMenu();
            choice = getIntInput("Enter choice: ", 0, 5);

            switch (choice) {
                case 1: browseAndBuy(); break;
                case 2: searchAndBuy(); break;
                case 3: cart.displayCart(); break;
                case 4: 
                    cart.displayCart();
                    if(cart.items) {
                        int id = getIntInput("Enter ID to remove: ");
                        cart.removeItem(id);
                    }
                    break;
                case 5: checkout(); break;
                case 0: break;
            }
        } while (choice != 0);
    }

    void browseAndBuy() {
        if (categories.empty()) {
            cout << "Store is empty.\n";
            return;
        }
        viewAllCategories();
        int catIdx = getIntInput("Select Category: ", 1, categories.size()) - 1;
        categories[catIdx]->displayProducts();
        
        addToCartFlow(categories[catIdx]);
    }

    void searchAndBuy() {
        cout << "Enter product name to search: ";
        string term;
        getline(cin, term);
        
        string termLower = term;
        transform(termLower.begin(), termLower.end(), termLower.begin(), ::tolower);

        cout << "\nSearch Results:\n";
        cout << "--------------------------------------------------------\n";
        bool found = false;
        
        for(auto cat : categories) {
            Product* p = cat->products;
            while(p != nullptr) {
                string nameLower = p->name;
                transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
                
                if(nameLower.find(termLower) != string::npos) {
                    cout << "ID: " << left << setw(6) << p->id 
                         << " | " << setw(20) << p->name 
                         << " | $" << p->price 
                         << " | Stock: " << p->stock << endl;
                    found = true;
                }
                p = p->next;
            }
        }
        cout << "--------------------------------------------------------\n";

        if(found) {
            int id = getIntInput("Enter ID to buy (0 to cancel): ");
            if(id == 0) return;
            
            for(auto cat : categories) {
                Product* p = cat->findProduct(id);
                if(p) {
                    processAddToCart(p);
                    return;
                }
            }
            cout << "Invalid ID selected.\n";
        } else {
            cout << "No products found matching '" << term << "'.\n";
        }
    }

    void addToCartFlow(Category* cat) {
        int id = getIntInput("Enter Product ID to add to cart (0 to cancel): ");
        if (id == 0) return;

        Product* product = cat->findProduct(id);
        if (product) {
            processAddToCart(product);
        } else {
            cout << "Product not found.\n";
        }
    }
    
    void processAddToCart(Product* product) {
        if (product->stock == 0) {
            cout << "Sorry, this item is out of stock.\n";
            return;
        }
        
        cout << "Selected: " << product->name << " ($" << product->price << ")\n";
        int qty = getIntInput("Enter Quantity: ", 1, product->stock);
        
        cart.addItem(product, qty);
        cout << "Added to cart! Current Total: $" << fixed << setprecision(2) << cart.total << endl;
    }

    void checkout() {
        if (cart.items == nullptr) {
            cout << "Cart is empty.\n";
            return;
        }
        cart.displayCart();
        
        cout << "Confirm purchase? (y/n): ";
        char confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (tolower(confirm) == 'y') {
            CartItem* item = cart.items;
            while (item != nullptr) {
                for (auto cat : categories) {
                    Product* product = cat->findProduct(item->id);
                    if (product) {
                        product->stock -= item->quantity;
                        break;
                    }
                }
                item = item->next;
            }
            
            cart.generateBill();
            cart.clearCart();
            saveData();
        }
    }

    void run() {
        int choice;
        do {
            displayMainMenu();
            choice = getIntInput("Enter choice: ", 1, 3);
            switch (choice) {
                case 1: vendorMode(); break;
                case 2: customerMode(); break;
                case 3: cout << "Exiting system. Goodbye!\n"; break;
            }
        } while (choice != 3);
    }
};

int main() {
    InventorySystem system;
    system.run();
    return 0;
}