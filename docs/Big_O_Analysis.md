# Big-O Analysis

| Operation | Algorithm | Complexity | Where |
|---|---|---|---|
| Record traversal (view) | Sequential traversal | O(n) | every view function |
| Add record | Insert at the next free slot | O(1) | add functions |
| Delete record | Find, then shift left | O(n) | delete functions |
| Update record | Find by ID | O(n) | update functions |
| Linear search (ID or name) | Linear search | O(n) | search.cpp |
| Binary search | Binary search (sorted data) | O(log n) | search.cpp |
| Check if sorted | One pass | O(n) | isSortedById |
| Sort (ID, name, status) | Bubble sort | O(n^2) | sorting.cpp |
| Matrix display | Nested loops | O(n^2) | matrix.cpp |
| Row and column totals | Nested loops | O(n^2) | matrix.cpp |
| Matrix addition | Nested loops | O(n^2) | matrix.cpp |
| Matrix multiplication | Three nested loops | O(n^3) | matrix.cpp |
| Check direct connection | Matrix lookup | O(1) | matrix.cpp |
| Statistics | One loop per count | O(n) each | get...Count functions |
