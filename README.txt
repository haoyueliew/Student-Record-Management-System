================================================================
  CT077-3-2-DSTR LAB WORK #1
  STUDENT RECORD MANAGEMENT SYSTEM (ARRAY IMPLEMENTATION)
  Liew Hao Yue | TP074814
================================================================

FILES INCLUDED
--------------
  LiewHaoYue_TP074814.cpp   - Main C++ source code
  students_500.csv          - Dataset (500 records)
  students_2000.csv         - Dataset (2,000 records)
  students_8000.csv         - Dataset (8,000 records)
  students_30000.csv        - Dataset (30,000 records)
  programmes.csv            - Programme reference data (25 records)
  README.txt                - This file
  DATASET_README.txt        - Explanation of dataset sizing for Big-O analysis

================================================================
HOW TO COMPILE
================================================================

1. Make sure all files above are in the SAME FOLDER.
2. Open a terminal (Command Prompt, PowerShell, or VS Code terminal)
   in that folder.
3. Run the following command to compile:

   g++ -std=c++11 -o assignment LiewHaoYue_TP074814.cpp

   This creates an executable file named "assignment" (or
   "assignment.exe" on Windows).

================================================================
HOW TO RUN
================================================================

On Windows:
   .\assignment.exe

On Mac/Linux:
   ./assignment

A menu will appear with the following options:

   1. Load student records from CSV file
   2. Display all student records
   3. Add a new student record
   4. Delete a student record
   5. Linear Search for a student by ID
   6. Sort student records by CGPA (Ascending and Descending)
   7. Binary Search for a student by CGPA
   Press any other key to exit

================================================================
RECOMMENDED USAGE ORDER
================================================================

1. Select option 1 to load a CSV file first. Choose any of the
   4 dataset sizes (500 / 2,000 / 8,000 / 30,000).
2. Use option 2 to confirm the records loaded correctly.
3. Try option 3 (Add) and option 4 (Delete) to modify records.
4. Use option 5 (Linear Search) to find a student by their
   Student ID - works on both sorted and unsorted data.
5. Use option 6 (Bubble Sort) to sort all records by CGPA in
   ascending or descending order. This MUST be done before
   using Binary Search.
6. Use option 7 (Binary Search) to find a student by CGPA value.
   NOTE: The array must be sorted first (step 5) or results
   will be incorrect.

================================================================
NOTES
================================================================

- All timing results are measured in microseconds (us) using
  chrono::high_resolution_clock and are displayed automatically
  after each operation.
- The program does NOT modify or overwrite the original CSV
  files. All changes (Add/Delete) exist only in memory during
  runtime and are lost when the program closes.
- No built-in C++ containers (e.g. vector, list, string for
  data storage) are used. All data structures and algorithms
  are implemented from scratch using raw arrays and char arrays.
- The maximum array capacity is 30,150 records, sufficient for
  the largest provided dataset of 30,000 records.

================================================================
