// SEARCHING + SEARCH & SORT CENTER (works on the road records)
#include <iostream>
#include "algorithms.h"
#include "ROADS_H"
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

void searchSortCenter() {
    int choice;
    do {
        Road* arr = getRoadArray();
        int n = getRoadCount();

        cout << "\n=========================================\n"
             << "          SEARCH & SORT CENTER\n"
             << "=========================================\n"
             << "[1] Linear Search\n[2] Binary Search\n[3] Sort by ID\n"
             << "[4] Sort by Name\n[5] Sort by Status\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 5);

        if (choice != 0 && n == 0) {
            cout << "No records yet.\n";
        } else if (choice == 1) {
            int by = getInt("Search by [1] ID or [2] Name: ", 1, 2);
            int index;
            if (by == 1) index = linearSearch(arr, n, getInt("Road ID: ", 1, 99999));
            else index = linearSearchByName(arr, n, getText("Road name: "));
            if (index == -1) cout << "Record not found.\n";
            else printRoad(arr[index]);
        } else if (choice == 2) {
            if (!isSortedById(arr, n)) {
                cout << "Data is not sorted. Sorting by ID first...\n";
                bubbleSort(arr, n, 1);
            }
            int index = binarySearch(arr, n, getInt("Road ID: ", 1, 99999));
            if (index == -1) cout << "Record not found.\n";
            else printRoad(arr[index]);
        } else if (choice == 3) {
            bubbleSort(arr, n, 1);
            viewRoads();
        } else if (choice == 4) {
            bubbleSort(arr, n, 2);
            viewRoads();
        } else if (choice == 5) {
            bubbleSort(arr, n, 3);
            viewRoads();
        }
    } while (choice != 0);
}


