# Student Database Management System in C

A command-line student record management system implemented in C using a **singly linked list** for dynamic in-memory storage and a flat text file (`DATABASERECORDS`) for persistent storage across sessions.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Architecture & Data Structures](#architecture--data-structures)
- [Function Breakdown](#function-breakdown)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Installation & Compilation](#installation--compilation)
- [Sample Walkthrough](#sample-walkthrough)
- [Data Persistence Format](#data-persistence-format)
- [Known Limitations & Planned Improvements](#known-limitations--planned-improvements)

---

## Overview

This project demonstrates low-level data structure manipulation and file I/O in C without relying on external database engines or high-level collection libraries. Student records are dynamically allocated on the heap as linked-list nodes, manipulated in memory through pointer operations, and synchronized with a local flat file (`DATABASERECORDS`) whenever records are loaded, added, updated, or deleted.

---

## Features

- **Automatic Gap-Filling ID Assignment:** Tracks the highest existing student ID and automatically assigns the lowest unused positive integer ID when adding a new student (e.g., if ID `2` is deleted from `{1, 2, 3}`, the next added student receives ID `2` and is inserted into its sorted position).
- **Multi-Criteria Search (`F` / `f`):** Query matching student records by **ID**, **Name**, or **Marks**.
- **In-Place Record Updates (`U` / `u`):** Locate records by **ID**, **Name**, or **Marks** and modify either the student's name or marks, immediately persisting the update to disk.
- **Multi-Field Sorting (`S` / `s`):** Sort the linked list by **ID**, **Name** (lexicographical via `strcmp`), or **Marks** in either **Ascending** or **Descending** order.
- **Targeted Deletion (`R` / `r`):** Delete matching records by **ID**, **Name**, or **Marks** using double-pointer (`sll **`) head updates and dynamic memory release (`free`), followed by automatic file synchronization.
- **Record Counting (`C` / `c`):** Traverse the linked list to report the exact number of active student records.
- **Persistent File Synchronization:** Automatically reads existing records from `DATABASERECORDS` on startup, sorts them by ID, and rewrites the storage file after every mutating operation.

---

## Architecture & Data Structures

### Node Structure (`header.h`)

Each student record is represented as a node in a singly linked list (`sll`):

```c
typedef struct student {
    int id;
    char name[100];
    float mark;
    struct student *next;
} sll;
```

### Execution Flow

1. **Startup:** `read(&hptr)` opens `DATABASERECORDS` (if present), reconstructs the linked list on the heap, sorts nodes by ascending ID via `sort1()`, and syncs the file. `lar(hptr)` scans the list to initialize the global highest-ID tracker `l`.
2. **Interactive Loop:** `main()` runs a menu-driven `switch` loop dispatching operations on the head pointer `hptr`.
3. **Persistence:** Mutating operations (`add_middle`, `update`, `del`) invoke `save()` to overwrite `DATABASERECORDS` with the current list state.

---

## Function Breakdown

| Function | Signature | Description |
| :--- | :--- | :--- |
| `read` | `void read(sll **ptr)` | Loads records from `DATABASERECORDS` into a newly built linked list and sorts by ID. |
| `save` | `void save(sll *ptr)` | Writes all current linked-list nodes to `DATABASERECORDS`. |
| `lar` | `void lar(sll *ptr)` | Finds the maximum student ID currently in the list and stores it in global variable `l`. |
| `autoid` | `int autoid(sll *ptr)` | Sorts nodes by ID and finds the smallest missing positive integer ID (`1..l`) or returns `l + 1`. |
| `add_middle` | `void add_middle(sll **ptr)` | Allocates a new node, assigns an auto-generated ID, prompts for name and marks, and inserts it in ascending ID order. |
| `update` | `void update(sll *ptr)` | Searches records by ID, Name, or Marks and updates the selected field (`name` or `mark`). |
| `print` | `void print(sll *ptr)` | Traverses the linked list and prints every student's `id`, `name`, and `mark`. |
| `count` | `int count(sll *ptr)` | Counts and returns the total number of nodes in the linked list. |
| `sort` | `void sort(sll *ptr)` | Performs bubble sort on node payloads by ID, Name, or Marks in ascending or descending order. |
| `sort1` | `void sort1(sll *ptr)` | Helper function that sorts the linked list in ascending order by ID. |
| `search` | `void search(sll *ptr)` | Searches and prints records matching a given ID, Name, or Marks value. |
| `del` | `void del(sll **ptr)` | Unlinks and frees nodes matching a given ID, Name, or Marks value and updates `DATABASERECORDS`. |

---

## Project Structure

```text
.
├── main.c              # Main menu loop, linked list CRUD, sorting, and file I/O logic
├── header.h            # Struct definition (sll) and function declarations
├── DATABASERECORDS     # Auto-generated flat-file database (created at runtime)
└── README.md           # Project documentation
```

---

## Prerequisites

- **C Compiler:** `gcc` or `clang` (C99 or later)
- **Operating System:** Linux / Ubuntu, macOS, or Windows (via WSL or MinGW)

---

## Installation & Compilation

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/](https://github.com/)<your-username>/<your-repo-name>.git
   cd <your-repo-name>
   ```

2. **Compile the program:**
   ```bash
   gcc -Wall -Wextra main.c -o student_db
   ```

3. **Run the application:**
   ```bash
   ./student_db
   ```

---

## Sample Walkthrough

```text
Enter The Option
A/a]Add new student details
U/u]Update the student details
D/d]Display all student details
C/c]Check how many student records available
S/s]Sort the student details
F/f]Get the student details
R/r]Delete the student details
Q/q]TO quit
a
enter the details of student name mark
Arjun 89.5

Enter The Option
...
a
enter the details of student name mark
Meera 94.0

Enter The Option
...
d
1 Arjun 89.500000
2 Meera 94.000000

Enter The Option
...
c
There are 2 Records in the databse
```

---

## Data Persistence Format

Records are stored in `DATABASERECORDS` in the current working directory using space-delimited lines:

```text
<id> <name> <mark>
```

Example file contents:
```text
1 Arjun 89.500000
2 Meera 94.000000
```

---

## Known Limitations & Planned Improvements

- **Single-Word Names on Input:** `add_middle()` currently reads names using `%s`, which splits on whitespace; switching to a delimited file format (e.g., CSV or pipe-separated) will allow full names with spaces.
- **Memory Cleanup on Exit:** Adding a `free_list()` routine before exiting on `Q`/`q` will ensure all heap nodes are explicitly freed before termination.
- **File Handle & Pointer Hardening:** Ensuring `fclose(fp)` executes even when the database becomes empty and avoiding redundant `save()` calls inside `autoid()`.
