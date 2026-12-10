#include "Inventory.h"
#include "Algorithms.h"
#include "Auth.h"

Inventory inv;
Auth auth;

// ---------- Helpers for reading input ----------

int readNumber() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

double readDecimal() {
    double x;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }
    return x;
}

string readText(string question) {
    cout << question;
    string text;
    getline(cin >> ws, text);
    return text;
}

// ---------- Customer actions ----------

void showSortedByPrice() {
    Product sorted[MAX_PRODUCTS];
    for (int i = 0; i < inv.count; i++) {
        sorted[i] = inv.items[i];           // work on a copy
    }
    mergeSortByPrice(sorted, 0, inv.count - 1);
    printProducts(sorted, inv.count);
}

void searchByName() {
    Product sorted[MAX_PRODUCTS];
    for (int i = 0; i < inv.count; i++) {
        sorted[i] = inv.items[i];
    }
    insertionSortByName(sorted, inv.count);     // binary search needs sorted names

    string name = readText("Product name: ");
    int spot = binarySearchByName(sorted, 0, inv.count - 1, name);

    if (spot == -1) {
        cout << "Product not found.\n";
    } else {
        printProducts(&sorted[spot], 1);
    }
}

void showCustomerOptions() {
    cout << "\n--- CUSTOMER MENU ---\n";
    cout << "1. View products\n";
    cout << "2. View products sorted by price\n";
    cout << "3. Search product by name\n";
    cout << "0. Logout\n";
    cout << "Choice: ";
}

void customerMenu() {
    int choice = -1;

    while (choice != 0) {
        showCustomerOptions();
        choice = readNumber();

        if (choice == 1)      inv.show();
        else if (choice == 2) showSortedByPrice();
        else if (choice == 3) searchByName();
    }
}

// ---------- Admin actions ----------

void addNewProduct() {
    cout << "New product ID: ";
    int id = readNumber();
    string name = readText("Name: ");
    cout << "Price: ";
    double price = readDecimal();
    cout << "Stock: ";
    int stock = readNumber();

    if (inv.addProduct(id, name, price, stock)) {
        cout << "Product added.\n";
    } else {
        cout << "Could not add (ID already used or bad values).\n";
    }
}

void editExistingProduct() {
    cout << "ID of product to edit: ";
    int id = readNumber();
    if (inv.findIndex(id) == -1) {
        cout << "Product not found.\n";
        return;
    }
    string name = readText("New name: ");
    cout << "New price: ";
    double price = readDecimal();
    cout << "New stock: ";
    int stock = readNumber();

    if (inv.editProduct(id, name, price, stock)) {
        cout << "Product updated.\n";
    } else {
        cout << "Bad values, nothing changed.\n";
    }
}

void deleteProduct() {
    cout << "ID of product to delete: ";
    int id = readNumber();
    if (inv.removeProduct(id)) {
        cout << "Product deleted.\n";
    } else {
        cout << "Product not found.\n";
    }
}

void showAdminOptions() {
    cout << "\n--- ADMIN MENU ---\n";
    cout << "1. View inventory\n";
    cout << "2. Add product\n";
    cout << "3. Edit product\n";
    cout << "4. Delete product\n";
    cout << "0. Logout\n";
    cout << "Choice: ";
}

void adminMenu() {
    int choice = -1;

    while (choice != 0) {
        showAdminOptions();
        choice = readNumber();

        if (choice == 1)      inv.show();
        else if (choice == 2) addNewProduct();
        else if (choice == 3) editExistingProduct();
        else if (choice == 4) deleteProduct();
    }
}

// ---------- Start screen ----------

void registerNewUser() {
    string username = readText("Choose a username: ");
    string password = readText("Choose a password: ");
    if (auth.registerUser(username, password)) {
        cout << "Registered! You can log in now.\n";
    } else {
        cout << "Could not register (name taken or invalid).\n";
    }
}

void loginUser() {
    string username = readText("Username: ");
    string password = readText("Password: ");
    string role = auth.login(username, password);

    if (role == "admin") {
        adminMenu();
    } else if (role == "customer") {
        customerMenu();
    } else {
        cout << "Wrong username or password.\n";
    }
}

int main() {
    cout << fixed << setprecision(2);   // show prices with 2 decimals
    inv.load();

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== SHOPPING CART SYSTEM ===\n";
        cout << "1. Register\n2. Login\n0. Exit\nChoice: ";
        choice = readNumber();

        if (choice == 1)      registerNewUser();
        else if (choice == 2) loginUser();
    }
    cout << "Goodbye!\n";
    return 0;
}
