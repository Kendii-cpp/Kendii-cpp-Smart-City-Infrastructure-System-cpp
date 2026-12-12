// SMART CITY INFRASTRUCTURE SYSTEM: main menu
#include <iostream>
#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "requests.h"
#include "algorithms.h"
#include "common.h"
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
