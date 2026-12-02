#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include "roads.h"
using namespace std;


int linearSearch(const Road arr[], int n, int id);
int linearSearchByName(const Road arr[], int n, const string& name);
int binarySearch(const Road arr[], int n, int id);   // array must be sorted by ID

void bubbleSort(Road arr[], int n, int mode);
bool isSortedById(const Road arr[], int n);

// Search & Sort Center menu
void searchSortCenter();

#endif

