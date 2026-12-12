#include <iostream>
#include "algorithms.h"
#include "roads.h"
#include "common.h"
using namespace std;

// Linear search by ID
int linearSearch(const Road arr[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) return i;
    }
    return -1;
}

// Linear search by name
int linearSearchByName(const Road arr[], int n, const string & name) {
    for (int i = 0; i < n; i++) {
        if (arr[i].name == name) return i;
    } return -1;
}

// Binary search by ID
int binarySearch(const Road arr[], int n, int id) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid].id == id) return mid;
        else if (arr[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Check if sorted by ID
bool isSortedById(const Road arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (arr[i].id > arr[i + 1].id) return false;
    }
    return true;
}
