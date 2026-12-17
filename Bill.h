#pragma once
#include <sstream>
#include <iomanip>
#include "Inventory.h"
#include "Cart.h"

// Take the bought quantities out of the inventory
void reduceStock(Cart& cart, Inventory& inv) {
    CartItem* item = cart.head;
    while (item != NULL) {
        int spot = inv.findIndex(item->id);
        inv.items[spot].stock = inv.items[spot].stock - item->quantity;
        item = item->next;
    }
    inv.save();
}

// Builds the receipt text, updates stock, then empties the cart
string makeBill(Cart& cart, Inventory& inv) {
    ostringstream bill;
    bill << fixed << setprecision(2);
    bill << "\n========== BILL ==========\n";
    bill << left << setw(16) << "Item" << setw(9) << "Price"
         << setw(5) << "Qty" << "Subtotal\n";

    CartItem* item = cart.head;
    while (item != NULL) {
        bill << setw(16) << item->name << setw(9) << item->price
             << setw(5) << item->quantity << item->price * item->quantity << "\n";
        item = item->next;
    }
    bill << "TOTAL PAYABLE: " << cart.total() << "\n";
    bill << "==========================\n";

    reduceStock(cart, inv);
    cart.clear();
    return bill.str();
}
