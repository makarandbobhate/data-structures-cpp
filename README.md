<div align="center">

# 🏛️ Data Structures & Algorithms in C++
### Practical Laboratory Portfolio & Coursework Repository

[![Language](https://img.shields.io/badge/Language-C%2B%2B17%20%2F%20C%2B%2B20-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/)
[![Standard](https://img.shields.io/badge/Standard-ISO%2FIEC%2014882-blue?style=for-the-badge)](https://isocpp.org/)
[![Compiler](https://img.shields.io/badge/Compiler-GCC%20%7C%20Clang%20%7C%20MSVC-orange?style=for-the-badge)](https://gcc.gnu.org/)
[![Programs](https://img.shields.io/badge/Programs-22%20Implementations-2ea44f?style=for-the-badge)](https://github.com/makarandbobhate/data-structures-cpp)

<p align="center">
  A comprehensive, self-contained C++ repository covering core <b>Data Structures & Algorithms (DSA)</b> laboratory practicals and real-world case study assignments — spanning arrays, searching, sorting, stacks, queues, recursion, linked lists, trees, and hash tables.
</p>

</div>

---

## 📌 Student & Academic Profile

| Attribute | Details |
| :--- | :--- |
| **Candidate Name** | **Makarand Pankaj Bobhate** |
| **Roll Number** | `09` |
| **Institution** | **MIT ADT University** |
| **Department / Class** | School of AI (SO AI) |
| **Division** | Division 5 |
| **Course Module** | Data Structures & Algorithms (DSA) |
| **Programming Language** | C++ |

---

## 🎯 Curriculum Objectives & Core Paradigms

* **Linear Data Structures:** Contiguous memory indexing and dynamic node allocation across Arrays, Singly Linked Lists, Stacks (LIFO), and Queues (FIFO).
* **Searching & Sorting:** Sequential lookup ($O(n)$), logarithmic Binary Search ($O(\log n)$), and in-place comparison sorting (Bubble Sort in ascending and descending order).
* **Recursion & Menu-Driven Systems:** Recursive control flow and interactive console applications for library, student, restaurant, and banking workflows.
* **Non-Linear Hierarchies:** Hierarchical modeling using Binary Trees (Preorder traversal) and ordered indexing with Binary Search Trees (Inorder traversal).
* **Hashing & Collision Resolution:** Fast $O(1)$ average-case key lookup combined with dynamic Linked Lists and Separate Chaining for hospital and e-commerce inventory management.

---

## 🧪 Lab Practicals

| # | Core DSA Paradigm | Problem Statement & Specification | Time Complexity | Source File |
| :---: | :--- | :--- | :---: | :---: |
| **01** | **Linear Search** | Sequential element lookup in a 1D array with match flag and position reporting. | $O(n)$ | [`linear_search.cpp`](./linear_search.cpp) |
| **02** | **Binary Search** | Logarithmic search on a sorted array using `low`, `mid`, and `high` pointers. | $O(\log n)$ | [`binary_search.cpp`](./binary_search.cpp) |
| **03** | **Stack (Array)** | Fixed-capacity LIFO stack supporting `push`, `pop`, `peek`, and `display` with overflow/underflow checks. | $O(1)$ per op | [`stack_using_array.cpp`](./stack_using_array.cpp) |
| **04** | **Stack (Linked List)** | Dynamic LIFO stack using singly linked nodes with menu-driven `push`, `pop`, `peek`, and `display`. | $O(1)$ per op | [`linked_list.cpp`](./linked_list.cpp) |

---

## 📚 Coursework Assignments & Case Studies

### Unit I — Arrays, Searching & Sorting

| # | Case Study System | Part | Problem Specification | Source File |
| :---: | :--- | :---: | :--- | :---: |
| **01** | **Smart Library Book Management** | Part 1 | Store and display the Book IDs and titles of 3 library books. | [`library_part1_store_display.cpp`](./library_part1_store_display.cpp) |
| **02** | **Smart Library Book Management** | Part 2 | Store 5 Book IDs in an array and search for a target Book ID. | [`library_part2_search_book.cpp`](./library_part2_search_book.cpp) |
| **03** | **Smart Library Book Management** | Part 3 | Store 5 Book IDs and sort them in ascending order using Bubble Sort. | [`library_part3_sort_books.cpp`](./library_part3_sort_books.cpp) |
| **04** | **Smart Library Book Management** | Part 4 | Menu-driven library system to add, display, and search Book IDs. | [`library_part4_library_menu.cpp`](./library_part4_library_menu.cpp) |
| **05** | **Student Performance & Ranking** | Part 1 | Store and display the Roll Numbers of 5 students. | [`student_part1_store_roll_numbers.cpp`](./student_part1_store_roll_numbers.cpp) |
| **06** | **Student Performance & Ranking** | Part 2 | Search for a given student Roll Number in an array of 5 students. | [`student_part2_search_roll_number.cpp`](./student_part2_search_roll_number.cpp) |
| **07** | **Student Performance & Ranking** | Part 3 | Sort 5 student marks in descending order to display rankings from highest to lowest. | [`student_part3_sort_marks.cpp`](./student_part3_sort_marks.cpp) |
| **08** | **Student Performance & Ranking** | Part 4 | Menu-driven student system to add Roll Number & Marks, display records, and search by Roll Number. | [`student_part4_student_menu.cpp`](./student_part4_student_menu.cpp) |

### Unit II — Queues, Stacks & Recursion

| # | Case Study System | Part | Problem Specification | Source File |
| :---: | :--- | :---: | :--- | :---: |
| **09** | **Smart Restaurant Order System** | Part 1 | Store 5 customer order numbers in a FIFO Queue and process them in arrival order. | [`restaurant_part1_order_queue.cpp`](./restaurant_part1_order_queue.cpp) |
| **10** | **Smart Restaurant Order System** | Part 2 | Store 5 cancelled order numbers in a LIFO Stack and display starting from the most recent cancellation. | [`restaurant_part2_cancelled_stack.cpp`](./restaurant_part2_cancelled_stack.cpp) |
| **11** | **Smart Restaurant Order System** | Part 3 | Display a restaurant menu repeatedly using recursion until the user selects Exit. | [`restaurant_part3_recursive_menu.cpp`](./restaurant_part3_recursive_menu.cpp) |
| **12** | **Bank Token Management System** | Part 1 | Store 5 customer token numbers in a FIFO Queue and serve customers in arrival order. | [`bank_part1_token_queue.cpp`](./bank_part1_token_queue.cpp) |
| **13** | **Bank Token Management System** | Part 2 | Store 5 served customer tokens in a LIFO Stack and display service history from most recent. | [`bank_part2_service_history_stack.cpp`](./bank_part2_service_history_stack.cpp) |
| **14** | **Bank Token Management System** | Part 3 | Menu-driven bank token queue to issue tokens, display waiting customers, and serve tokens. | [`bank_part3_token_menu.cpp`](./bank_part3_token_menu.cpp) |

### Trees — Binary Tree & Binary Search Tree (BST)

| # | Case Study System | Data Structure | Problem Specification | Source File |
| :---: | :--- | :---: | :--- | :---: |
| **15** | **Folder Management System** | Binary Tree | Model hierarchical folders & subfolders, display via **Preorder Traversal**, and search for a folder. | [`folder_management_binary_tree.cpp`](./folder_management_binary_tree.cpp) |
| **16** | **File Management System** | Binary Search Tree | Insert file names, display alphabetically using **Inorder Traversal**, and search for a target file. | [`file_management_bst.cpp`](./file_management_bst.cpp) |

### Linked Lists & Hashing — Hybrid Case Studies

| # | Case Study System | Data Structures | Problem Specification | Source File |
| :---: | :--- | :---: | :--- | :---: |
| **17** | **Smart Hospital Patient Record System** | Linked List + Hash Table (Chaining) | Register patients dynamically, prevent duplicate IDs, display all records, and retrieve patients by ID in $O(1)$ average time. | [`hospital_patient_management.cpp`](./hospital_patient_management.cpp) |
| **18** | **E-Commerce Product Catalog & Inventory** | Linked List + Hash Table (Chaining) | Full CRUD inventory system to add, search, update, remove, and display products using dynamic chaining. | [`ecommerce_product_inventory.cpp`](./ecommerce_product_inventory.cpp) |

---

## 🛠️ Build & Execution Instructions

Every `.cpp` file in the root directory is standalone and compiles cleanly with any standard C++17 compiler.

### Prerequisites
* **Compiler:** `g++` (MinGW-w64 / GCC), `clang++`, or `MSVC (cl.exe)`
* **Terminal:** PowerShell, Command Prompt, or Bash

### Compile & Run

```bash
# General syntax
g++ -std=c++17 -Wall -Wextra <filename>.cpp -o app

# Run on Windows
./app.exe

# Run on Linux / macOS
./app
```

#### Quick Examples

```bash
# Compile & run Binary Search (Lab Practical 02)
g++ -std=c++17 binary_search.cpp -o binary_search && ./binary_search

# Compile & run Hospital Patient Management (Linked List + Hash Table)
g++ -std=c++17 hospital_patient_management.cpp -o hospital && ./hospital

# Compile & run E-Commerce Inventory System (Linked List + Hash Table)
g++ -std=c++17 ecommerce_product_inventory.cpp -o inventory && ./inventory
```

---

## 📁 Repository Structure

```text
data-structures-cpp/
├── .gitignore                             # Excludes compiled binaries (.exe, .o, .obj) and local IDE configs
├── README.md                              # Project documentation, practicals & assignments directory
│
├── linear_search.cpp                      # Practical 01: Linear Search using 1D Array
├── binary_search.cpp                      # Practical 02: Binary Search on Sorted Array
├── stack_using_array.cpp                  # Practical 03: Stack Implementation using Array
├── linked_list.cpp                        # Practical 04: Stack Implementation using Linked List
│
├── library_part1_store_display.cpp        # Unit I  : Smart Library - Store & Display Books
├── library_part2_search_book.cpp          # Unit I  : Smart Library - Search Book ID
├── library_part3_sort_books.cpp           # Unit I  : Smart Library - Sort Book IDs (Bubble Sort)
├── library_part4_library_menu.cpp         # Unit I  : Smart Library - Menu-Driven System
├── student_part1_store_roll_numbers.cpp   # Unit I  : Student System - Store & Display Roll Numbers
├── student_part2_search_roll_number.cpp   # Unit I  : Student System - Search Roll Number
├── student_part3_sort_marks.cpp           # Unit I  : Student System - Rank Marks Descending
├── student_part4_student_menu.cpp         # Unit I  : Student System - Menu-Driven Records
│
├── restaurant_part1_order_queue.cpp       # Unit II : Smart Restaurant - Order Queue (FIFO)
├── restaurant_part2_cancelled_stack.cpp   # Unit II : Smart Restaurant - Cancelled Orders Stack (LIFO)
├── restaurant_part3_recursive_menu.cpp    # Unit II : Smart Restaurant - Recursive Menu
├── bank_part1_token_queue.cpp             # Unit II : Bank Token System - Customer Queue (FIFO)
├── bank_part2_service_history_stack.cpp   # Unit II : Bank Token System - Service History Stack (LIFO)
├── bank_part3_token_menu.cpp              # Unit II : Bank Token System - Menu-Driven Queue
│
├── folder_management_binary_tree.cpp      # Trees   : Folder Hierarchy using Binary Tree (Preorder)
├── file_management_bst.cpp                # Trees   : Alphabetical File System using BST (Inorder)
│
├── hospital_patient_management.cpp        # Hashing : Hospital Patient System (Linked List + Hash Table)
└── ecommerce_product_inventory.cpp        # Hashing : E-Commerce Inventory (Linked List + Hash Table)
```

---

<div align="center">

Developed & maintained by **[Makarand Bobhate](https://github.com/makarandbobhate)**<br>
<sub>MIT ADT University • School of AI • Data Structures & Algorithms</sub>

</div>
