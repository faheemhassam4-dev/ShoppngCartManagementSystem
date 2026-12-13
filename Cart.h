#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// One box in the linked list
struct CartItem {
    int id;
    string name;
    double price;
    int quantity;
    CartItem* next;     // points to the next box
};

class Cart {
public:
    CartItem* head;     // the first box (NULL when the cart is empty)

    Cart() {
        head = NULL;
    }

    ~Cart() {
        clear();
    }

    bool isEmpty() {
        return head == NULL;
    }

    // Walk through the list looking for a product ID
    CartItem* find(int id) {
        CartItem* current = head;
        while (current != NULL) {
            if (current->id == id) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    int getQuantity(int id) {
        CartItem* item = find(id);
        if (item == NULL) return 0;
        return item->quantity;
    }

    // Add to cart: if already there, increase the quantity. Otherwise add a new box at the end
    void addItem(int id, string name, double price, int quantity) {
        CartItem* item = find(id);
        if (item != NULL) {
            item->quantity = item->quantity + quantity;
            return;
        }

        CartItem* newItem = new CartItem;
        newItem->id = id;
        newItem->name = name;
        newItem->price = price;
        newItem->quantity = quantity;
        newItem->next = NULL;

        if (head == NULL) {
            head = newItem;
        } else {
            CartItem* last = head;
            while (last->next != NULL) {
                last = last->next;
            }
            last->next = newItem;
        }
    }

    // Set a new quantity. Setting it to 0 removes the item
    void updateQuantity(int id, int newQuantity) {
        if (newQuantity == 0) {
            removeItem(id);
            return;
        }
        CartItem* item = find(id);
        if (item != NULL) {
            item->quantity = newQuantity;
        }
    }

    bool removeItem(int id) {
        CartItem* current = head;
        CartItem* before = NULL;    // the box just before current

        while (current != NULL) {
            if (current->id == id) {
                if (before == NULL) {
                    head = current->next;           // removing the first box
                } else {
                    before->next = current->next;   // skip over the removed box
                }
                delete current;
                return true;
            }
            before = current;
            current = current->next;
        }
        return false;
    }

    // Recursion: this box's subtotal + the total of all boxes after it
    double totalFrom(CartItem* item) {
        if (item == NULL) {
            return 0;                   // base case: end of the list
        }
        double subtotal = item->price * item->quantity;
        return subtotal + totalFrom(item->next);
    }

    double total() {
        return totalFrom(head);
    }

    void show() {
        if (head == NULL) {
            cout << "Your cart is empty.\n";
            return;
        }
        cout << "\n" << left << setw(6) << "ID" << setw(18) << "Name"
             << setw(10) << "Price" << setw(6) << "Qty" << "Subtotal" << endl;

        CartItem* current = head;
        while (current != NULL) {
            cout << setw(6) << current->id << setw(18) << current->name
                 << setw(10) << current->price << setw(6) << current->quantity
                 << current->price * current->quantity << endl;
            current = current->next;
        }
        cout << "Total: " << total() << endl;
    }

    void clear() {
        while (head != NULL) {
            CartItem* temp = head;
            head = head->next;
            delete temp;
        }
    }
};
