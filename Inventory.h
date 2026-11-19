#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <unordered_map>
using namespace std;

const int MAX_PRODUCTS = 100;

struct Product {
    int id;
    string name;
    double price;
    int stock;
};

// Prints any list of products as a table
void printProducts(Product list[], int size) {
    cout << "\n" << left << setw(6) << "ID" << setw(18) << "Name"
         << setw(10) << "Price" << "Stock" << endl;
    for (int i = 0; i < size; i++) {
        cout << setw(6) << list[i].id << setw(18) << list[i].name
             << setw(10) << list[i].price << list[i].stock << endl;
    }
}

class Inventory {
public:
    Product items[MAX_PRODUCTS];        // the products are stored in an array
    int count;                          // how many products we have
    unordered_map<int, int> position;   // hash map: product ID -> place in the array

    Inventory() {
        count = 0;
    }

    // Find a product by ID. Returns its place in the array, or -1 if not found
    int findIndex(int id) {
        if (position.count(id) == 0) {
            return -1;
        }
        return position[id];
    }

    void rebuildPositions() {
        position.clear();
        for (int i = 0; i < count; i++) {
            position[items[i].id] = i;
        }
    }

    void save() {
        ofstream file("products.txt");
        for (int i = 0; i < count; i++) {
            file << items[i].id << "," << items[i].name << ","
                 << items[i].price << "," << items[i].stock << endl;
        }
    }

    void load() {
        ifstream file("products.txt");
        string line;
        count = 0;
        position.clear();

        while (count < MAX_PRODUCTS && getline(file, line)) {
            if (line == "") continue;

            stringstream parts(line);
            string id, name, price, stock;
            getline(parts, id, ',');
            getline(parts, name, ',');
            getline(parts, price, ',');
            getline(parts, stock, ',');

            items[count].id = stoi(id);
            items[count].name = name;
            items[count].price = stod(price);
            items[count].stock = stoi(stock);
            position[items[count].id] = count;
            count++;
        }

        if (count == 0) {
            addSampleProducts();    // first time running: file is empty
        }
    }

    void addSampleProducts() {
        addProduct(1, "Rice 1kg", 2.50, 50);
        addProduct(2, "Milk 1L", 1.20, 40);
        addProduct(3, "Bread", 0.90, 30);
        addProduct(4, "Eggs Dozen", 3.10, 25);
        addProduct(5, "Sugar 1kg", 1.80, 60);
    }

    bool addProduct(int id, string name, double price, int stock) {
        if (count >= MAX_PRODUCTS) return false;
        if (findIndex(id) != -1) return false;              // ID already used
        if (price < 0 || stock < 0 || name == "") return false;
        if (name.find(',') != string::npos) return false;   // commas break our file

        items[count].id = id;
        items[count].name = name;
        items[count].price = price;
        items[count].stock = stock;
        position[id] = count;
        count++;
        save();
        return true;
    }

    bool editProduct(int id, string name, double price, int stock) {
        int spot = findIndex(id);
        if (spot == -1) return false;
        if (price < 0 || stock < 0 || name == "") return false;
        if (name.find(',') != string::npos) return false;

        items[spot].name = name;
        items[spot].price = price;
        items[spot].stock = stock;
        save();
        return true;
    }

    bool removeProduct(int id) {
        int spot = findIndex(id);
        if (spot == -1) return false;

        // move every product after it one step to the left
        for (int i = spot; i < count - 1; i++) {
            items[i] = items[i + 1];
        }
        count--;
        rebuildPositions();
        save();
        return true;
    }

    void show() {
        printProducts(items, count);
    }
};
