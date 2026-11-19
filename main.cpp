#include "Inventory.h"

Inventory inv;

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

// ---------- Start ----------
// TEMPORARY: goes straight to the admin menu.
// Part 2 replaces this with the register / login start screen.

int main() {
    cout << fixed << setprecision(2);   // show prices with 2 decimals
    inv.load();
    adminMenu();
    return 0;
}
