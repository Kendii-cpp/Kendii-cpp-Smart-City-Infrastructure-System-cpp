# 📘 Technical Manual & Quality Assurance Documentation

**Project Title:** Smart City Infrastructure System (C++)  
**Course:** Data Structures and Algorithms  
**Prepared by:** Boniquit, Justine Reign, P. (QA / Documentation / Technical Lead)

---

## 1. System Overview

The **Smart City Infrastructure System** is a console-based C++ application designed to simulate centralized urban management. It enables city administrators to record, monitor, update, search, and sort data across five core public sectors: **Roads & Transportation, Public Facilities, Emergency Services, Utilities, and Citizen Service Requests**.

---

## 2. Project Team & Responsibilities

| # | Member Name | Role | Core Technical Focus |
| :--- | :--- | :--- | :--- |
| 1 | **Delacruz, Kandiess, P.** | Project Leader / System Integration | Main menu flow, module integration, statistics |
| 2 | **Manzon, Deryll Angelene, F.** | Data Management Developer | CRUD operations using structs and static arrays |
| 3 | **Chen, Adelyn Kaye, R.** | Algorithm Developer | Linear Search, Binary Search, and Bubble Sort |
| 4 | **Castro, Alyana Jade, F.** | Memory & Pointer Developer | Dynamic memory allocation (`new[]` / `delete[]`) and pointers |
| 5 | **Espejo, Saira Ann, P.** | Matrix & Analytics Developer | 2D Adjacency Matrix for district road connectivity |
| 6 | **Boniquit, Justine Reign, P.** | QA / Documentation / Technical Lead | Input validation testing, bug tracking, manual, repo organization |

---

## 3. Repository & Code Architecture

The project follows a modular C++ architecture separated into header and source files, alongside a consolidated file for online compilation:

* `include/` (**Header Files - `.h`**): Defines data structures (`struct`) and function declarations (`common.h`, `roads.h`, `facilities.h`, `emergency.h`, `utilities.h`, `requests.h`, `algorithms.h`, `matrix.h`).
  > **Note on File Extensions:** The **`.h`** extension stands for **Header** (C++ Header File). These files serve as the blueprint or interface of each module—declaring functions, constants, and `struct` definitions so they can be shared across multiple `.cpp` (C++ Source) files without duplicating code.
* `src/` (**Source Files - `.cpp`**): Contains the implementation logic for each module (`roads.cpp`, `facilities.cpp`, `emergency.cpp`, `utilities.cpp`, `requests.cpp`, `search.cpp`, `sorting.cpp`, `matrix.cpp`, `main.cpp`).
* `smartcity_single.cpp`: Single-file build compiled and executed using **Programiz** (Online C++ Compiler).

---

## 4. Data Structures & Algorithms Breakdown

### A. Structs & Static Arrays (`roads`, `facilities`, `emergency`, `requests`)
* **Implementation:** Uses custom `struct` blueprints (`Road`, `Facility`, `EmergencyUnit`, `Request`) stored in fixed-size arrays (`MAX_RECORDS = 50`).
* **Array Deletion Logic:** When a record is deleted at index `i`, subsequent elements shift one index to the left (`arr[j] = arr[j + 1]`) to prevent empty gaps in memory, followed by decrementing the record counter.

### B. Dynamic Memory & Pointers (`utilities.cpp`)
* **Runtime Allocation:** Prompts the user for the required capacity (`1–100`) upon first access and allocates memory dynamically using `utilities = new Utility[utilCapacity]`.
* **Memory Leak Prevention:** Calls `cleanupUtilities()` prior to program termination (`main.cpp`), freeing memory via `delete[] utilities` and resetting the pointer to `nullptr` to prevent dangling pointers.
* **Pointer Demonstration:** Includes `pointerDemo()` under System Information to illustrate memory addresses (`&`), pointer variables (`*`), and dereferencing.

### C. Searching & Sorting Algorithms (`search.cpp` & `sorting.cpp`)
* **Linear Search – $O(n)$:** Sequentially checks each `Road` record by ID. Works on unsorted data.
* **Binary Search – $O(\log n)$:** Repeatedly divides the search interval in half. Automatically invokes `bubbleSort()` by ID beforehand to guarantee valid results.
* **Bubble Sort – $O(n^2)$:** Compares adjacent `Road` records and swaps them based on the selected mode (`1` = ID, `2` = Name, `3` = Condition). Optimized with a `swapped` boolean flag for $O(n)$ best-case performance on already-sorted lists.

### D. 2D Adjacency Matrix (`matrix.cpp`)
* **Graph Representation:** Uses a `4x4` 2D integer array (`roadMatrix`) representing Districts A, B, C, and D, where `1` indicates a direct road connection and `0` indicates no direct route.
* **Analytics:** Uses nested loops ($O(n^2)$) to display the matrix and sum rows to count total road connections per district.

---

## 5. Quality Assurance (QA) Test Cases

| Test ID | Module / Function | Test Scenario | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC-01** | `common.h` (`getInt`) | Enter letters (`abc`) in numeric prompt | Rejects input, displays error, and re-prompts cleanly | ✅ Pass |
| **TC-02** | `common.h` (`getText`) | Submit blank/empty text input | Rejects empty string and requires valid text | ✅ Pass |
| **TC-03** | CRUD Modules | Add a record with a duplicate ID | Prevents duplicate entry and notifies user | ✅ Pass |
| **TC-04** | Static Arrays | Exceed `MAX_RECORDS` (`50`) | Blocks addition and displays capacity limit warning | ✅ Pass |
| **TC-05** | `utilities.cpp` | Exceed user-defined `utilCapacity` | Blocks addition and prevents out-of-bounds write | ✅ Pass |
| **TC-06** | Array Deletion | Delete a middle element in an array | Shifts remaining records left with no memory gaps | ✅ Pass |
| **TC-07** | `search.cpp` | Execute Binary Search on unsorted roads | Auto-sorts records by ID first, then finds target | ✅ Pass |
| **TC-08** | Memory Cleanup | Exit system (`0`) after Utility usage | Frees heap memory via `delete[]` and sets `nullptr` | ✅ Pass |

---

## 6. Resolved Bugs & System Hardening

1. **Input Stream Crash / Infinite Loop:**
   * *Problem:* Entering non-numeric characters into `std::cin` caused a fail-state loop.
   * *Resolution:* Centralized all numeric inputs through `getInt()` in `common.h` to validate bounds and flush invalid characters from the buffer.
2. **Unsorted Binary Search Mismatch:**
   * *Problem:* Binary search fails if records are added out of numerical order.
   * *Resolution:* Coupled `bubbleSort(roads, n, 1)` directly before `binarySearch()` in `searchSortCenter()`.
3. **Dangling Pointer on Exit:**
   * *Problem:* Dynamically allocated heap memory in `utilities.cpp` required explicit release.
   * *Resolution:* Added `cleanupUtilities()` in `main()` before `return 0` to release heap memory and assign `nullptr`.

---

## 7. Compilation & Execution Guide

* **Local Multi-File Build (GCC/G++):**
  ```bash
  g++ src/*.cpp -Iinclude -o smartcity
  ./smartcity
  ```
* **Online Compiler Build (Programiz):** Run `smartcity_single.cpp` directly in the **Programiz Online C++ Compiler**.
