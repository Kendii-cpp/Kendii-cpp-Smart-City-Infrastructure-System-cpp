// SMART CITY INFRASTRUCTURE SYSTEM - single file version (for online compilers)
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

// ---------- common.h ----------
#ifndef COMMON_H
#define COMMON_H

using namespace std;

const int MAX_RECORDS = 50;

// Keeps asking until the user types a whole number from low to high.
// If the user types letters, cin fails, so we clear it and skip the bad input.
inline int getInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);   // input ended, stop instead of looping forever
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Keeps asking until the user types some text (not empty).
inline string getText(const string& prompt) {
    string text;
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) exit(0);
        if (!text.empty()) return text;
        cout << "Input cannot be empty.\n";
    }
}

#endif

// ---------- roads.h ----------
#ifndef ROADS_H
#define ROADS_H

using namespace std;

struct Road {
    int id;
    string name;
    string location;
    int traffic;      // 1 = Low, 2 = Medium, 3 = High
    int condition;    // 1 = Good, 2 = Fair, 3 = Poor
};

void roadMenu();
void viewRoads();
void printRoad(const Road& r);
int getRoadCount();
int getHighTrafficCount();
int getPoorConditionCount();
Road* getRoadArray();

#endif

// ---------- facilities.h ----------
#ifndef FACILITIES_H
#define FACILITIES_H

using namespace std;

struct Facility {
    int id;
    string name;
    string type;       // School, Hospital, Park, ...
    string location;
    int capacity;
    string status;     // Open, Closed, ...
};

void facilityMenu();
int getFacilityCount();

#endif

// ---------- emergency.h ----------
#ifndef EMERGENCY_H
#define EMERGENCY_H

using namespace std;

struct EmergencyUnit {
    int id;
    string type;       // Ambulance, Fire Station, Police Station, ...
    string location;
    bool available;
    string response;   // Standby, Dispatched, ...
};

void emergencyMenu();
int getEmergencyCount();

#endif

// ---------- utilities.h ----------
#ifndef UTILITIES_H
#define UTILITIES_H

using namespace std;

struct Utility {
    int id;
    string type;     // Water, Electricity, Waste, ...
    string area;
    string status;   // Normal, Maintenance, Outage, ...
    int usage;       // usage level, 0-100
};

void utilityMenu();
void cleanupUtilities();   // frees the dynamic array
void pointerDemo();        // address, dereferencing, pointer variable

#endif

// ---------- requests.h ----------
#ifndef REQUESTS_H
#define REQUESTS_H

using namespace std;

struct Request {
    int id;
    string requester;
    string category;
    string location;
    int priority;     // 1 = Low, 2 = Medium, 3 = High
    int status;       // 1 = Pending, 2 = In Progress, 3 = Resolved
};

void requestMenu();
int getPendingCount();
int getResolvedCount();

#endif

// ---------- algorithms.h ----------
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

using namespace std;


int linearSearch(const Road arr[], int n, int id);
int linearSearchByName(const Road arr[], int n, const string& name);
int binarySearch(const Road arr[], int n, int id);   // array must be sorted by ID

void bubbleSort(Road arr[], int n, int mode);
bool isSortedById(const Road arr[], int n);

// Search & Sort Center menu
void searchSortCenter();

#endif

// ---------- matrix.h ----------
#ifndef MATRIX_H
#define MATRIX_H

void matrixMenu();

#endif

// ---------- roads.cpp ----------
// MODULE 1: Road & Transportation Management (uses an array of structs)
using namespace std;

static Road roads[MAX_RECORDS];
static int roadCount = 0;

static const string TRAFFIC_NAMES[4] = {"", "Low", "Medium", "High"};
static const string CONDITION_NAMES[4] = {"", "Good", "Fair", "Poor"};

void printRoad(const Road& r) {
    cout << r.id << " | " << r.name << " | " << r.location << " | Traffic: "
         << TRAFFIC_NAMES[r.traffic] << " | Condition: " << CONDITION_NAMES[r.condition] << "\n";
}

// INSERTION: put the new record in the next free slot.
void addRoad() {
    if (roadCount >= MAX_RECORDS) {
        cout << "Road storage is full.\n";
        return;
    }
    Road r;
    r.id = getInt("Road ID: ", 1, 99999);
    if (linearSearch(roads, roadCount, r.id) != -1) {
        cout << "That ID already exists.\n";
        return;
    }
    r.name = getText("Road name: ");
    r.location = getText("Location: ");
    r.traffic = getInt("Traffic level (1=Low, 2=Medium, 3=High): ", 1, 3);
    r.condition = getInt("Condition (1=Good, 2=Fair, 3=Poor): ", 1, 3);
    roads[roadCount] = r;
    roadCount++;
    cout << "Road added.\n";
}

// TRAVERSAL: visit every used slot.
void viewRoads() {
    if (roadCount == 0) {
        cout << "No roads recorded.\n";
        return;
    }
    for (int i = 0; i < roadCount; i++) printRoad(roads[i]);
}

// UPDATING: find the record, then overwrite its fields.
void updateRoad() {
    int i = linearSearch(roads, roadCount, getInt("Road ID to update: ", 1, 99999));
    if (i == -1) {
        cout << "Road not found.\n";
        return;
    }
    roads[i].name = getText("New name: ");
    roads[i].location = getText("New location: ");
    roads[i].traffic = getInt("New traffic level (1-3): ", 1, 3);
    roads[i].condition = getInt("New condition (1-3): ", 1, 3);
    cout << "Road updated.\n";
}

// DELETION: shift the later records one step left, then reduce the count.
void deleteRoad() {
    int i = linearSearch(roads, roadCount, getInt("Road ID to delete: ", 1, 99999));
    if (i == -1) {
        cout << "Road not found.\n";
        return;
    }
    for (int j = i; j < roadCount - 1; j++) roads[j] = roads[j + 1];
    roadCount--;
    cout << "Road deleted.\n";
}

// SEARCHING: linear search by ID.
void searchRoad() {
    int i = linearSearch(roads, roadCount, getInt("Road ID to search: ", 1, 99999));
    if (i == -1) cout << "Road not found.\n";
    else printRoad(roads[i]);
}

void sortRoads() {
    bubbleSort(roads, roadCount, 1);   // 1 = sort by ID
    viewRoads();
}

int getRoadCount() { return roadCount; }
Road* getRoadArray() { return roads; }

int getHighTrafficCount() {
    int count = 0;
    for (int i = 0; i < roadCount; i++)
        if (roads[i].traffic == 3) count++;
    return count;
}

int getPoorConditionCount() {
    int count = 0;
    for (int i = 0; i < roadCount; i++)
        if (roads[i].condition == 3) count++;
    return count;
}

void roadMenu() {
    int choice;
    do {
        cout << "\n--- ROAD & TRANSPORTATION ---\n"
             << "[1] Add Road\n[2] View Roads\n[3] Update Road\n[4] Delete Road\n"
             << "[5] Search Road\n[6] Sort Roads\n[7] Road Connectivity Matrix\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 7);
        if (choice == 1) addRoad();
        else if (choice == 2) viewRoads();
        else if (choice == 3) updateRoad();
        else if (choice == 4) deleteRoad();
        else if (choice == 5) searchRoad();
        else if (choice == 6) sortRoads();
        else if (choice == 7) matrixMenu();
    } while (choice != 0);
}

// ---------- facilities.cpp ----------
// MODULE 2: Public Facility Management (array of structs, same pattern as roads)
using namespace std;

static Facility facilities[MAX_RECORDS];
static int facilityCount = 0;

static void printFacility(const Facility& f) {
    cout << f.id << " | " << f.name << " | " << f.type << " | " << f.location
         << " | Capacity: " << f.capacity << " | " << f.status << "\n";
}

static int findFacility(int id) {
    for (int i = 0; i < facilityCount; i++)
        if (facilities[i].id == id) return i;
    return -1;
}

void addFacility() {
    if (facilityCount >= MAX_RECORDS) {
        cout << "Facility storage is full.\n";
        return;
    }
    Facility f;
    f.id = getInt("Facility ID: ", 1, 99999);
    if (findFacility(f.id) != -1) {
        cout << "That ID already exists.\n";
        return;
    }
    f.name = getText("Facility name: ");
    f.type = getText("Type (School, Hospital, Park...): ");
    f.location = getText("Location: ");
    f.capacity = getInt("Capacity: ", 1, 100000);
    f.status = getText("Status (Open/Closed): ");
    facilities[facilityCount] = f;
    facilityCount++;
    cout << "Facility added.\n";
}

void viewFacilities() {
    if (facilityCount == 0) {
        cout << "No facilities recorded.\n";
        return;
    }
    for (int i = 0; i < facilityCount; i++) printFacility(facilities[i]);
}

void updateFacility() {
    int i = findFacility(getInt("Facility ID to update: ", 1, 99999));
    if (i == -1) {
        cout << "Facility not found.\n";
        return;
    }
    facilities[i].name = getText("New name: ");
    facilities[i].type = getText("New type: ");
    facilities[i].location = getText("New location: ");
    facilities[i].capacity = getInt("New capacity: ", 1, 100000);
    facilities[i].status = getText("New status: ");
    cout << "Facility updated.\n";
}

void deleteFacility() {
    int i = findFacility(getInt("Facility ID to delete: ", 1, 99999));
    if (i == -1) {
        cout << "Facility not found.\n";
        return;
    }
    for (int j = i; j < facilityCount - 1; j++) facilities[j] = facilities[j + 1];
    facilityCount--;
    cout << "Facility deleted.\n";
}

void searchFacility() {
    int i = findFacility(getInt("Facility ID to search: ", 1, 99999));
    if (i == -1) cout << "Facility not found.\n";
    else printFacility(facilities[i]);
}

int getFacilityCount() { return facilityCount; }

void facilityMenu() {
    int choice;
    do {
        cout << "\n--- PUBLIC FACILITY MANAGEMENT ---\n"
             << "[1] Add\n[2] View\n[3] Update\n[4] Delete\n[5] Search\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 5);
        if (choice == 1) addFacility();
        else if (choice == 2) viewFacilities();
        else if (choice == 3) updateFacility();
        else if (choice == 4) deleteFacility();
        else if (choice == 5) searchFacility();
    } while (choice != 0);
}

// ---------- emergency.cpp ----------
// MODULE 3: Emergency Service Management (array of structs)
using namespace std;

static EmergencyUnit units[MAX_RECORDS];
static int unitCount = 0;

static void printUnit(const EmergencyUnit& u) {
    cout << u.id << " | " << u.type << " | " << u.location << " | Available: "
         << (u.available ? "Yes" : "No") << " | " << u.response << "\n";
}

static int findUnit(int id) {
    for (int i = 0; i < unitCount; i++)
        if (units[i].id == id) return i;
    return -1;
}

void addUnit() {
    if (unitCount >= MAX_RECORDS) {
        cout << "Emergency unit storage is full.\n";
        return;
    }
    EmergencyUnit u;
    u.id = getInt("Unit ID: ", 1, 99999);
    if (findUnit(u.id) != -1) {
        cout << "That ID already exists.\n";
        return;
    }
    u.type = getText("Unit type (Ambulance, Fire Station, Police...): ");
    u.location = getText("Location: ");
    u.available = (getInt("Available? (1=Yes, 2=No): ", 1, 2) == 1);
    u.response = getText("Response status (Standby/Dispatched): ");
    units[unitCount] = u;
    unitCount++;
    cout << "Unit added.\n";
}

void viewUnits() {
    if (unitCount == 0) {
        cout << "No emergency units recorded.\n";
        return;
    }
    for (int i = 0; i < unitCount; i++) printUnit(units[i]);
}

void updateUnit() {
    int i = findUnit(getInt("Unit ID to update: ", 1, 99999));
    if (i == -1) {
        cout << "Unit not found.\n";
        return;
    }
    units[i].type = getText("New type: ");
    units[i].location = getText("New location: ");
    units[i].available = (getInt("Available? (1=Yes, 2=No): ", 1, 2) == 1);
    units[i].response = getText("New response status: ");
    cout << "Unit updated.\n";
}

void deleteUnit() {
    int i = findUnit(getInt("Unit ID to delete: ", 1, 99999));
    if (i == -1) {
        cout << "Unit not found.\n";
        return;
    }
    for (int j = i; j < unitCount - 1; j++) units[j] = units[j + 1];
    unitCount--;
    cout << "Unit deleted.\n";
}

void searchUnit() {
    int i = findUnit(getInt("Unit ID to search: ", 1, 99999));
    if (i == -1) cout << "Unit not found.\n";
    else printUnit(units[i]);
}

int getEmergencyCount() { return unitCount; }

void emergencyMenu() {
    int choice;
    do {
        cout << "\n--- EMERGENCY SERVICE MANAGEMENT ---\n"
             << "[1] Add\n[2] View\n[3] Update\n[4] Delete\n[5] Search\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 5);
        if (choice == 1) addUnit();
        else if (choice == 2) viewUnits();
        else if (choice == 3) updateUnit();
        else if (choice == 4) deleteUnit();
        else if (choice == 5) searchUnit();
    } while (choice != 0);
}

// ---------- utilities.cpp ----------
// MODULE 4: Utility Monitoring
// This module uses DYNAMIC MEMORY: the array is created with new[] and
// released with delete[]. It also shows basic POINTER use.
using namespace std;

static Utility* utilities = nullptr;   // pointer to the dynamic array
static int utilCapacity = 0;           // size we asked for
static int utilCount = 0;              // how many slots are used

// Called from main() when the program exits.
// delete[] is needed (not plain delete) because the memory came from new[].
// Setting the pointer to nullptr stops it from pointing at freed memory.
void cleanupUtilities() {
    delete[] utilities;
    utilities = nullptr;
    utilCapacity = 0;
    utilCount = 0;
}

static void printUtility(const Utility* u) {   // u is a pointer to one record
    cout << u->id << " | " << u->type << " | " << u->area << " | " << u->status
         << " | Usage: " << u->usage << "%\n";
}

static int findUtility(int id) {
    for (int i = 0; i < utilCount; i++)
        if (utilities[i].id == id) return i;
    return -1;
}

void addUtility() {
    if (utilCount >= utilCapacity) {
        cout << "Utility storage is full.\n";
        return;
    }
    Utility u;
    u.id = getInt("Utility ID: ", 1, 99999);
    if (findUtility(u.id) != -1) {
        cout << "That ID already exists.\n";
        return;
    }
    u.type = getText("Type (Water, Electricity, Waste...): ");
    u.area = getText("Area: ");
    u.status = getText("Status (Normal/Maintenance/Outage): ");
    u.usage = getInt("Usage level (0-100): ", 0, 100);
    utilities[utilCount] = u;
    utilCount++;
    cout << "Utility added.\n";
}

void viewUtilities() {
    if (utilCount == 0) {
        cout << "No utility records.\n";
        return;
    }
    for (int i = 0; i < utilCount; i++) printUtility(&utilities[i]);
}

void updateUtility() {
    int i = findUtility(getInt("Utility ID to update: ", 1, 99999));
    if (i == -1) {
        cout << "Utility not found.\n";
        return;
    }
    utilities[i].type = getText("New type: ");
    utilities[i].area = getText("New area: ");
    utilities[i].status = getText("New status: ");
    utilities[i].usage = getInt("New usage level (0-100): ", 0, 100);
    cout << "Utility updated.\n";
}

void deleteUtility() {
    int i = findUtility(getInt("Utility ID to delete: ", 1, 99999));
    if (i == -1) {
        cout << "Utility not found.\n";
        return;
    }
    for (int j = i; j < utilCount - 1; j++) utilities[j] = utilities[j + 1];
    utilCount--;
    cout << "Utility deleted.\n";
}

void searchUtility() {
    int i = findUtility(getInt("Utility ID to search: ", 1, 99999));
    if (i == -1) cout << "Utility not found.\n";
    else printUtility(&utilities[i]);
}

// Basic pointer demo (shown under System Information).
void pointerDemo() {
    int value = 100;
    int* ptr = &value;                 // ptr stores the ADDRESS of value
    cout << "value               = " << value << "\n";
    cout << "address (&value)    = " << &value << "\n";
    cout << "ptr (the address)   = " << ptr << "\n";
    cout << "*ptr (dereference)  = " << *ptr << "\n";
    *ptr = 200;                        // change value through the pointer
    cout << "after *ptr = 200, value = " << value << "\n";
}

void utilityMenu() {
    if (utilities == nullptr) {        // allocate the first time we enter
        utilCapacity = getInt("How many utility records do you need? (1-100): ", 1, 100);
        utilities = new Utility[utilCapacity];
        utilCount = 0;
    }
    int choice;
    do {
        cout << "\n--- UTILITY MONITORING ---\n"
             << "[1] Add\n[2] View\n[3] Update\n[4] Delete\n[5] Search\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 5);
        if (choice == 1) addUtility();
        else if (choice == 2) viewUtilities();
        else if (choice == 3) updateUtility();
        else if (choice == 4) deleteUtility();
        else if (choice == 5) searchUtility();
    } while (choice != 0);
}

// ---------- requests.cpp ----------
// MODULE 5: Citizen Service Requests (array of structs)
using namespace std;

static Request requests[MAX_RECORDS];
static int requestCount = 0;

static const string PRIORITY_NAMES[4] = {"", "Low", "Medium", "High"};
static const string STATUS_NAMES[4] = {"", "Pending", "In Progress", "Resolved"};

static void printRequest(const Request& r) {
    cout << r.id << " | " << r.requester << " | " << r.category << " | " << r.location
         << " | Priority: " << PRIORITY_NAMES[r.priority] << " | " << STATUS_NAMES[r.status] << "\n";
}

static int findRequest(int id) {
    for (int i = 0; i < requestCount; i++)
        if (requests[i].id == id) return i;
    return -1;
}

void addRequest() {
    if (requestCount >= MAX_RECORDS) {
        cout << "Request storage is full.\n";
        return;
    }
    Request r;
    r.id = getInt("Request ID: ", 1, 99999);
    if (findRequest(r.id) != -1) {
        cout << "That ID already exists.\n";
        return;
    }
    r.requester = getText("Citizen/Requester name: ");
    r.category = getText("Category (Road Repair, Water, Garbage...): ");
    r.location = getText("Location: ");
    r.priority = getInt("Priority (1=Low, 2=Medium, 3=High): ", 1, 3);
    r.status = 1;   // a new request starts as Pending
    requests[requestCount] = r;
    requestCount++;
    cout << "Request added (Pending).\n";
}

void viewRequests() {
    if (requestCount == 0) {
        cout << "No requests recorded.\n";
        return;
    }
    for (int i = 0; i < requestCount; i++) printRequest(requests[i]);
}

void updateRequest() {
    int i = findRequest(getInt("Request ID to update: ", 1, 99999));
    if (i == -1) {
        cout << "Request not found.\n";
        return;
    }
    requests[i].priority = getInt("New priority (1=Low, 2=Medium, 3=High): ", 1, 3);
    requests[i].status = getInt("New status (1=Pending, 2=In Progress, 3=Resolved): ", 1, 3);
    cout << "Request updated.\n";
}

void deleteRequest() {
    int i = findRequest(getInt("Request ID to delete: ", 1, 99999));
    if (i == -1) {
        cout << "Request not found.\n";
        return;
    }
    for (int j = i; j < requestCount - 1; j++) requests[j] = requests[j + 1];
    requestCount--;
    cout << "Request deleted.\n";
}

void searchRequest() {
    int i = findRequest(getInt("Request ID to search: ", 1, 99999));
    if (i == -1) cout << "Request not found.\n";
    else printRequest(requests[i]);
}

static int countStatus(int status) {
    int count = 0;
    for (int i = 0; i < requestCount; i++)
        if (requests[i].status == status) count++;
    return count;
}

int getPendingCount() { return countStatus(1); }
int getResolvedCount() { return countStatus(3); }

void requestMenu() {
    int choice;
    do {
        cout << "\n--- CITIZEN SERVICE REQUESTS ---\n"
             << "[1] Add\n[2] View\n[3] Update\n[4] Delete\n[5] Search\n[0] Back\n";
        choice = getInt("Enter your choice: ", 0, 5);
        if (choice == 1) addRequest();
        else if (choice == 2) viewRequests();
        else if (choice == 3) updateRequest();
        else if (choice == 4) deleteRequest();
        else if (choice == 5) searchRequest();
    } while (choice != 0);
}

// ---------- search.cpp ----------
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

// ---------- sorting.cpp ----------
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

// ---------- searchsortcenter.cpp ----------
using namespace std;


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

// ---------- matrix.cpp ----------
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

// ---------- main.cpp ----------
// SMART CITY INFRASTRUCTURE SYSTEM: main menu
using namespace std;

// City statistics (Member 5)
void showStatistics() {
    int roads = getRoadCount();
    int high = getHighTrafficCount();
    int poor = getPoorConditionCount();
    int pending = getPendingCount();
    int resolved = getResolvedCount();
    int totalRequests = pending + resolved;   // in-progress ones are not counted here

    cout << "\n=========================================\n"
         << "            CITY STATISTICS\n"
         << "=========================================\n"
         << "Total Roads         : " << roads << "\n"
         << "High Traffic Roads  : " << high << "\n"
         << "Roads in Poor Cond. : " << poor << "\n";
    if (roads > 0) {
        cout << "High Traffic Share  : " << (high * 100.0 / roads) << "%\n"
             << "Poor Condition Share: " << (poor * 100.0 / roads) << "%\n";
    }
    cout << "Public Facilities   : " << getFacilityCount() << "\n"
         << "Emergency Units     : " << getEmergencyCount() << "\n"
         << "Pending Requests    : " << pending << "\n"
         << "Resolved Requests   : " << resolved << "\n";
    if (totalRequests > 0) {
        cout << "Resolution Rate     : " << (resolved * 100.0 / totalRequests)
             << "% (of pending + resolved)\n";
    }
    cout << "=========================================\n";
}

void showSystemInformation() {
    cout << "\n=========================================\n"
         << "            SYSTEM INFORMATION\n"
         << "=========================================\n"
         << "Smart City Infrastructure System (C++)\n"
         << "Members:\n"
         << "  1. Delacruz, Kandiess P.        - Project Leader / System Integration\n"
         << "  2. Manzon, Deryll Angelene F.   - Data Management\n"
         << "  3. Chen, Adelyn Kaye R.         - Algorithms\n"
         << "  4. Castro, Alyana Jade F.       - Memory & Pointers\n"
         << "  5. Espejo, Saira Ann P.         - Matrix & Analytics\n"
         << "  6. Boniquit, Justine Reign P.   - QA / Documentation\n\n";
    pointerDemo();
}

int main() {
    int choice;
    do {
        cout << "\n=========================================\n"
             << "    SMART CITY INFRASTRUCTURE SYSTEM\n"
             << "=========================================\n"
             << "[1] Road & Transportation Management\n"
             << "[2] Public Facility Management\n"
             << "[3] Emergency Service Management\n"
             << "[4] Utility Monitoring\n"
             << "[5] Citizen Service Requests\n"
             << "[6] City Statistics\n"
             << "[7] Search and Sort Records\n"
             << "[8] System Information\n"
             << "[0] Exit\n";
        choice = getInt("Enter your choice: ", 0, 8);

        if (choice == 1) roadMenu();
        else if (choice == 2) facilityMenu();
        else if (choice == 3) emergencyMenu();
        else if (choice == 4) utilityMenu();
        else if (choice == 5) requestMenu();
        else if (choice == 6) showStatistics();
        else if (choice == 7) searchSortCenter();
        else if (choice == 8) showSystemInformation();
    } while (choice != 0);

    cleanupUtilities();   // free the dynamic array before the program ends
    cout << "Goodbye!\n";
    return 0;
}
