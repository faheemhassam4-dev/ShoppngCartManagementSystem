#pragma once
#include <string>
using namespace std;

struct OrderNode {
    string receipt;
    OrderNode* next;
};

class OrderQueue {
    OrderNode* front;       // oldest order (leaves first)
    OrderNode* rear;        // newest order (joins here)

public:
    OrderQueue() {
        front = NULL;
        rear = NULL;
    }

    ~OrderQueue() {
        while (!isEmpty()) {
            getNextOrder();
        }
    }

    bool isEmpty() {
        return front == NULL;
    }

    void addOrder(string receipt) {
        OrderNode* newNode = new OrderNode;
        newNode->receipt = receipt;
        newNode->next = NULL;

        if (rear == NULL) {
            front = newNode;
        } else {
            rear->next = newNode;
        }
        rear = newNode;
    }

    // Removes and returns the oldest order ("" if there are none)
    string getNextOrder() {
        if (front == NULL) {
            return "";
        }
        string receipt = front->receipt;
        OrderNode* temp = front;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        return receipt;     // first in, first out
    }
};
