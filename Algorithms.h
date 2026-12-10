#pragma once
#include <string>
#include <cctype>
#include "Inventory.h"
using namespace std;

// Makes text lowercase so "Milk" and "milk" match
string toLower(string text) {
    for (int i = 0; i < text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

// ---------- MERGE SORT (by price) ----------
// Time: O(n log n). Idea: split in half, sort each half, join them back

void mergeParts(Product list[], int left, int middle, int right) {
    Product temp[MAX_PRODUCTS];
    int i = left;           // position in left half
    int j = middle + 1;     // position in right half
    int k = left;           // position in temp

    while (i <= middle && j <= right) {
        if (list[i].price <= list[j].price) {
            temp[k] = list[i];
            i++;
        } else {
            temp[k] = list[j];
            j++;
        }
        k++;
    }
    while (i <= middle) { temp[k] = list[i]; i++; k++; }
    while (j <= right)  { temp[k] = list[j]; j++; k++; }

    for (int x = left; x <= right; x++) {
        list[x] = temp[x];
    }
}

void mergeSortByPrice(Product list[], int left, int right) {
    if (left >= right) {
        return;                         // 0 or 1 item: already sorted
    }
    int middle = (left + right) / 2;
    mergeSortByPrice(list, left, middle);
    mergeSortByPrice(list, middle + 1, right);
    mergeParts(list, left, middle, right);
}

// ---------- INSERTION SORT (by name) ----------
// Time: O(n^2). Idea: take each item and slide it into the right spot on its left

void insertionSortByName(Product list[], int size) {
    for (int i = 1; i < size; i++) {
        Product current = list[i];
        int j = i - 1;
        while (j >= 0 && toLower(list[j].name) > toLower(current.name)) {
            list[j + 1] = list[j];      // shift bigger names to the right
            j--;
        }
        list[j + 1] = current;
    }
}

// ---------- BINARY SEARCH (by name) ----------
// Time: O(log n). The list MUST be sorted by name first.
// Idea: look at the middle, then search only the correct half

int binarySearchByName(Product list[], int left, int right, string name) {
    if (left > right) {
        return -1;                      // not found
    }
    int middle = (left + right) / 2;
    string middleName = toLower(list[middle].name);
    string wanted = toLower(name);

    if (middleName == wanted) {
        return middle;
    } else if (wanted < middleName) {
        return binarySearchByName(list, left, middle - 1, name);
    } else {
        return binarySearchByName(list, middle + 1, right, name);
    }
}
