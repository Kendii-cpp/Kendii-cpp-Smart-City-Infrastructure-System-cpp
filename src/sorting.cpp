#include <iostream>
#include "algorithms.h"
#include "roads.h"
#include "common.h"
using namespace std;


// Bubble sort - O(n^2). mode 1 = ID, 2 = Name, 3 = Status
void bubbleSort(Road arr[], int n, int mode) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool swapNeeded = false;
            if (mode == 1 && arr[j].id > arr[j + 1].id) swapNeeded = true;
            else if (mode == 2 && arr[j].name > arr[j + 1].name) swapNeeded = true;
            else if (mode == 3 && arr[j].condition > arr[j + 1].condition) swapNeeded = true;
            if (swapNeeded) {
                Road temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
