#include <iostream>
#include <string>
#include "matrix.h"
#include "common.h"
using namespace std;

const int SIZE = 4;
static const string DISTRICT_NAMES[SIZE] = {"A", "B", "C", "D"};
static int roadMatrix[SIZE][SIZE] = {
    {0, 1, 1, 0},
    {1, 0, 1, 1},
    {1, 1, 0, 1},
    {0, 1, 1, 0}
};

static int busMatrix[SIZE][SIZE] = {
    {0, 1, 0, 1},
    {1, 0, 0, 0},
    {0, 0, 0, 1},
    {1, 0, 1, 0}
};

// MATRIX DISPLAY: nested loops, O(n^2)
static void printMatrix(const int m[SIZE][SIZE], const string& title) {
    cout << "\n" << title << "\n    ";
    for (int j = 0; j < SIZE; j++) cout << DISTRICT_NAMES[j] << "  ";
    cout << "\n";
    for (int i = 0; i < SIZE; i++) {
        cout << DISTRICT_NAMES[i] << "   ";
        for (int j = 0; j < SIZE; j++) cout << m[i][j] << "  ";
        cout << "\n";
    }
}

// ROW PROCESSING: a row sum = number of roads leaving that district.
// COLUMN PROCESSING: a column sum = number of roads arriving at it.
// In a two-way road network the two numbers must match.
static void countConnections() {
    cout << "\nDistrict | Row total (out) | Column total (in)\n";
    int busiest = 0, busiestTotal = -1;
    for (int i = 0; i < SIZE; i++) {
        int rowTotal = 0, colTotal = 0;
        for (int j = 0; j < SIZE; j++) {
            rowTotal += roadMatrix[i][j];
            colTotal += roadMatrix[j][i];
        }
        cout << "   " << DISTRICT_NAMES[i] << "     |        " << rowTotal
             << "        |        " << colTotal << "\n";
        if (rowTotal > busiestTotal) {
            busiestTotal = rowTotal;
            busiest = i;
        }
    }
    cout << "Most connected district: " << DISTRICT_NAMES[busiest]
         << " (" << busiestTotal << " roads)\n";
}

// Build or remove a road between two districts.
// Roads are two-way, so both [a][b] and [b][a] are changed.
static void editConnection() {
    int a = getInt("First district (1=A, 2=B, 3=C, 4=D): ", 1, SIZE) - 1;
    int b = getInt("Second district (1=A, 2=B, 3=C, 4=D): ", 1, SIZE) - 1;
    if (a == b) {
        cout << "A district cannot connect to itself.\n";
        return;
    }
    int value = getInt("Set connection (1 = road exists, 0 = no road): ", 0, 1);
    roadMatrix[a][b] = value;
    roadMatrix[b][a] = value;
    cout << "Connection " << DISTRICT_NAMES[a] << " - " << DISTRICT_NAMES[b] << " updated.\n";
}

// MATRIX ADDITION: result[i][j] = road[i][j] + bus[i][j]
// 0 = no link, 1 = one type of link, 2 = both road and bus.
static void addMatrices() {
    int result[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            result[i][j] = roadMatrix[i][j] + busMatrix[i][j];
    printMatrix(roadMatrix, "Road matrix");
    printMatrix(busMatrix, "Bus-route matrix");
    printMatrix(result, "Combined matrix (road + bus)");
    cout << "(2 means the districts are linked by both a road and a bus route.)\n";
}

// MATRIX MULTIPLICATION: result = road x road
// result[i][j] = number of different 2-road routes from i to j (via one
// middle district). The diagonal shows each district's own connection count.
// Time: O(n^3)
static void multiplyMatrices() {
    int result[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = 0;
            for (int k = 0; k < SIZE; k++)
                result[i][j] += roadMatrix[i][k] * roadMatrix[k][j];
        }
    }
    printMatrix(result, "Road x Road (number of 2-road routes)");
}

// Check whether two districts are directly connected (matrix lookup, O(1)).
static void checkConnection() {
    int a = getInt("From district (1=A, 2=B, 3=C, 4=D): ", 1, SIZE) - 1;
    int b = getInt("To district   (1=A, 2=B, 3=C, 4=D): ", 1, SIZE) - 1;
    if (roadMatrix[a][b] == 1)
        cout << DISTRICT_NAMES[a] << " and " << DISTRICT_NAMES[b] << " are directly connected.\n";
    else
        cout << DISTRICT_NAMES[a] << " and " << DISTRICT_NAMES[b] << " are NOT directly connected.\n";
}

void matrixMenu() {
    int choice;
    do {
        cout << "\n--- ROAD CONNECTIVITY MATRIX ---\n"
             << "[1] Display Matrix\n"
             << "[2] Count Connections (row/column totals)\n"
             << "[3] Add / Remove a Road\n"
             << "[4] Matrix Addition (road + bus)\n"
             << "[5] Matrix Multiplication (2-road routes)\n"
             << "[6] Check Direct Connection\n"
             << "[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 6);
        if (choice == 1) printMatrix(roadMatrix, "City Road Connectivity Matrix");
        else if (choice == 2) countConnections();
        else if (choice == 3) editConnection();
        else if (choice == 4) addMatrices();
        else if (choice == 5) multiplyMatrices();
        else if (choice == 6) checkConnection();
    } while (choice != 0);
}
