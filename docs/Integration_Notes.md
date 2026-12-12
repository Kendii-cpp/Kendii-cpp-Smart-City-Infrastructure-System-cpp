# Integration Notes

## Where each file came from

| File(s) | Written by | Notes |
|---|---|---|
| roads.h, roads.cpp, main.cpp (menu, System Information) | Delacruz (Member 1) | Added getPoorConditionCount() for the statistics |
| algorithms.h, search.cpp, sorting.cpp, searchsortcenter.cpp | Chen (Member 3) | Added missing #include lines to searchsortcenter.cpp |
| matrix.cpp, showStatistics() | Espejo (Member 5) | Added the #include lines at the top of matrix.cpp |
| common.h, matrix.h | Integration | Shared helpers (getInt, getText, MAX_RECORDS) |
| facilities.*, emergency.* | PLACEHOLDER (Manzon, Member 2) | Manzon's final code is not in the workspace yet |
| utilities.*, requests.* | PLACEHOLDER (Castro, Member 4) | Castro's final code is not in the workspace yet |

## What was fixed to make the files work together

1. searchsortcenter.cpp used getInt() and getText() but only included algorithms.h. Added #include "roads.h" and #include "common.h".
2. matrix.cpp had no #include lines (iostream, string, matrix.h, common.h). Added them.
3. showStatistics() calls getPoorConditionCount(), which did not exist. Added it to roads.h and roads.cpp.
4. System Information now lists the real member names.

## Contract for the modules still to be delivered

Whoever replaces a placeholder file must keep these names, so main.cpp and the statistics keep working:

| Module | Functions main.cpp or statistics.cpp call |
|---|---|
| facilities.h | void facilityMenu(); int getFacilityCount(); |
| emergency.h | void emergencyMenu(); int getEmergencyCount(); |
| utilities.h | void utilityMenu(); void cleanupUtilities(); void pointerDemo(); |
| requests.h | void requestMenu(); int getPendingCount(); int getResolvedCount(); |

Rules: use MAX_RECORDS and getInt()/getText() from common.h, do not redefine them, and keep function names unique across files.

## Build

    g++ -std=c++11 src/*.cpp -Iinclude -o smartcity
