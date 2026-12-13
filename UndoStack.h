#pragma once
#include <string>
using namespace std;

// Remembers what a cart item looked like BEFORE a change
struct Action {
    int id;
    string name;
    double price;
    int oldQuantity;
};

class UndoStack {
    static const int SIZE = 50;
    Action actions[SIZE];
    int top;                // index of the newest action (-1 = empty)

public:
    UndoStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(int id, string name, double price, int oldQuantity) {
        if (top == SIZE - 1) {
            // stack is full: forget the oldest action to make room
            for (int i = 1; i < SIZE; i++) {
                actions[i - 1] = actions[i];
            }
            top--;
        }
        top++;
        actions[top].id = id;
        actions[top].name = name;
        actions[top].price = price;
        actions[top].oldQuantity = oldQuantity;
    }

    Action pop() {
        Action last = actions[top];
        top--;
        return last;        // last in, first out
    }

    void clear() {
        top = -1;
    }
};
