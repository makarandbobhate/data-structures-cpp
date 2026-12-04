<div align="center">

# 🏛️ Data Structures in C++
### Practical Laboratory Portfolio & Implementation Log

[![Language](https://img.shields.io/badge/Language-C%2B%2B17%20%2F%20C%2B%2B20-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://en.cppreference.com/)
[![Standard](https://img.shields.io/badge/Standard-ISO%2FIEC%2014882-blue?style=for-the-badge)](https://isocpp.org/)
[![Compiler](https://img.shields.io/badge/Compiler-GCC%20%7C%20Clang%20%7C%20MSVC-orange?style=for-the-badge)](https://gcc.gnu.org/)
[![Platform](https://img.shields.io/badge/Platform-Cross--Platform-lightgrey?style=for-the-badge)](https://github.com/makarandbobhate/data-structures-cpp)

<p align="center">
  A structured, modular laboratory repository illustrating fundamental-to-advanced paradigms of <b>Data Structures & Algorithms (DSA)</b> in modern C++, focusing on memory layout efficiency, asymptotic complexity analysis, and clean algorithmic architecture.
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

## 🎯 Curriculum Objectives & Competencies

This laboratory suite targets mastery over foundational computational structures and algorithmic problem-solving paradigms:
* **Linear Data Structures:** Memory layout, contiguous indexing, and pointer structures across 1D/2D Arrays, Singly/Doubly Linked Lists, Stacks (LIFO), and Queues (FIFO).
* **Searching Algorithms:** Systematic element lookup comparing sequential search ($O(n)$) against divide-and-conquer logarithmic binary search ($O(\log n)$).
* **Sorting Techniques:** Algorithmic stability, in-place exchanges, and divide-and-conquer partition strategies (Bubble, Insertion, Selection, Merge, and Quick Sort).
* **Non-Linear Hierarchies & Hashing:** Tree traversals (Inorder, Preorder, Postorder), Binary Search Trees (BST), and Hash Tables with collision resolution (Chaining).
* **Asymptotic Complexity:** Rigorous evaluation of Time and Auxiliary Space complexities across Best, Average, and Worst-case runtime regimes.

---

## 📑 Lab Practicals Index

| Practical | Core DSA Paradigm | Problem Statement & Specification | Code Source | Output |
| :---: | :--- | :--- | :---: | :---: |
| **01** | **Linear Search** | **Sequential Array Lookup:** Sequential element lookup in a 1D array with match flag, target index retrieval, and boundary termination. | [`linear_search.cpp`](./linear_search.cpp) | [📸 View](./outputs/linear_search.png) |
| **02** | **Binary Search** | **Logarithmic Divide & Conquer:** Search on a sorted array using pointer bounding (`low`, `mid`, `high`) achieving $O(\log n)$ complexity. | [`binary_search.cpp`](./binary_search.cpp) | [📸 View](./outputs/binary_search.png) |
| **03** | **Stack (Array)** | **Stack Implementation using Array:** Fixed-size LIFO buffer with push, pop, peek, and display operations, including overflow and underflow detection. | [`stack_using_array.cpp`](./stack_using_array.cpp) | [📸 View](./outputs/stack_using_array.png) |
| **04** | **Stack (Linked List)** | **Stack Implementation using Linked List:** Dynamic LIFO structure using singly linked nodes with menu-driven push, pop, peek, and display operations. | [`linked_list.cpp`](./linked_list.cpp) | — |

---

## 📚 Coursework Assignments Index

### Unit I — Arrays, Searching & Sorting

| # | System / Module | Part & Problem Specification | Code Source |
| :---: | :--- | :--- | :---: |
| **01** | **Smart Library Book Management** | **Part 1:** Store and display Book IDs and titles of 3 library books. | [`library_part1_store_display.cpp`](./assignments/unit-1/library_part1_store_display.cpp) |
| **02** | **Smart Library Book Management** | **Part 2:** Store 5 Book IDs in an array and search for a target Book ID. | [`library_part2_search_book.cpp`](./assignments/unit-1/library_part2_search_book.cpp) |
| **03** | **Smart Library Book Management** | **Part 3:** Arrange 5 Book IDs in ascending order using Bubble Sort. | [`library_part3_sort_books.cpp`](./assignments/unit-1/library_part3_sort_books.cpp) |
| **04** | **Smart Library Book Management** | **Part 4:** Menu-driven library system (Add, Display, Search, Exit). | [`library_part4_library_menu.cpp`](./assignments/unit-1/library_part4_library_menu.cpp) |
| **05** | **Student Performance & Ranking** | **Part 1:** Store and display Roll Numbers of 5 students. | [`student_part1_store_roll_numbers.cpp`](./assignments/unit-1/student_part1_store_roll_numbers.cpp) |
| **06** | **Student Performance & Ranking** | **Part 2:** Store 5 student Roll Numbers and search for a given Roll Number. | [`student_part2_search_roll_number.cpp`](./assignments/unit-1/student_part2_search_roll_number.cpp) |
| **07** | **Student Performance & Ranking** | **Part 3:** Rank 5 students from highest to lowest marks (descending Bubble Sort). | [`student_part3_sort_marks.cpp`](./assignments/unit-1/student_part3_sort_marks.cpp) |
| **08** | **Student Performance & Ranking** | **Part 4:** Menu-driven student record system (Add Roll & Marks, Display, Search, Exit). | [`student_part4_student_menu.cpp`](./assignments/unit-1/student_part4_student_menu.cpp) |

### Unit II — Queues, Stacks & Recursion

| # | System / Module | Part & Problem Specification | Code Source |
| :---: | :--- | :--- | :---: |
| **09** | **Smart Restaurant Order Management** | **Part 1:** Store 5 customer order numbers in a FIFO Queue and process sequentially. | [`restaurant_part1_order_queue.cpp`](./assignments/unit-2/restaurant_part1_order_queue.cpp) |
| **10** | **Smart Restaurant Order Management** | **Part 2:** Store 5 cancelled orders in a LIFO Stack and display from most recent. | [`restaurant_part2_cancelled_stack.cpp`](./assignments/unit-2/restaurant_part2_cancelled_stack.cpp) |
| **11** | **Smart Restaurant Order Management** | **Part 3:** Recursive restaurant menu selection until user chooses Exit. | [`restaurant_part3_recursive_menu.cpp`](./assignments/unit-2/restaurant_part3_recursive_menu.cpp) |
| **12** | **Bank Token Management** | **Part 1:** Store 5 customer token numbers in a Queue and serve in arrival order. | [`bank_part1_token_queue.cpp`](./assignments/unit-2/bank_part1_token_queue.cpp) |
| **13** | **Bank Token Management** | **Part 2:** Store 5 served tokens in a Stack and display service history (most recent first). | [`bank_part2_service_history_stack.cpp`](./assignments/unit-2/bank_part2_service_history_stack.cpp) |
| **14** | **Bank Token Management** | **Part 3:** Menu-driven bank token queue system (Issue Token, Display Waiting, Serve, Exit). | [`bank_part3_token_menu.cpp`](./assignments/unit-2/bank_part3_token_menu.cpp) |

### Trees — Binary Tree & Binary Search Tree (BST)

| # | System / Module | Problem Specification | Code Source |
| :---: | :--- | :--- | :---: |
| **15** | **Folder Management System** | Hierarchical folder tree using Binary Tree with **Preorder Traversal** and recursive search. | [`folder_management_binary_tree.cpp`](./assignments/trees/folder_management_binary_tree.cpp) |
| **16** | **File Management System** | Alphabetical file organization using **Binary Search Tree (BST)** with **Inorder Traversal** and search. | [`file_management_bst.cpp`](./assignments/trees/file_management_bst.cpp) |

### Linked List & Hashing — Case Studies

| # | System / Module | Problem Specification | Code Source |
| :---: | :--- | :--- | :---: |
| **17** | **Smart Hospital Patient Record System** | Dynamic patient records using **Linked List** and fast ID lookup via **Hash Table with Chaining**. | [`hospital_patient_management.cpp`](./assignments/linked-list-hashing/hospital_patient_management.cpp) |
| **18** | **E-Commerce Product Catalog & Inventory** | Full CRUD product inventory using **Linked List** and **Hash Table with Chaining** (Add, Search, Update, Remove, Display). | [`ecommerce_product_inventory.cpp`](./assignments/linked-list-hashing/ecommerce_product_inventory.cpp) |

---

## 🛠️ Build & Execution Instructions

All practical and assignment files are self-contained and require standard ISO C++ compilation.

### Prerequisites
* **Compiler:** `g++` (MinGW-w64 on Windows or native GCC on Linux/macOS) / `clang++` / `MSVC (cl.exe)`
* **Terminal:** PowerShell, Command Prompt, or Bash

### Compilation Command

```bash
# General syntax
g++ -std=c++17 -Wall -Wextra "<path/to/filename>.cpp" -o output

# Windows execution
./output.exe

# Linux/macOS execution
./output
```

---

## 📁 Repository Directory Structure

```text
data-structure/
├── .gitignore                                         # Ignores build artifacts, executables (.exe, .o), and IDE configs
├── README.md                                          # Comprehensive documentation, practicals & assignments index
├── linear_search.cpp                                  # Practical 1: Linear Search Algorithm
├── binary_search.cpp                                  # Practical 2: Binary Search Algorithm
├── stack_using_array.cpp                              # Practical 3: Stack Implementation using Array
├── linked_list.cpp                                    # Practical 4: Stack Implementation using Linked List
├── assignments/
│   ├── unit-1/                                        # Arrays, Searching & Sorting
│   │   ├── library_part1_store_display.cpp
│   │   ├── library_part2_search_book.cpp
│   │   ├── library_part3_sort_books.cpp
│   │   ├── library_part4_library_menu.cpp
│   │   ├── student_part1_store_roll_numbers.cpp
│   │   ├── student_part2_search_roll_number.cpp
│   │   ├── student_part3_sort_marks.cpp
│   │   └── student_part4_student_menu.cpp
│   ├── unit-2/                                        # Queues, Stacks & Recursion
│   │   ├── restaurant_part1_order_queue.cpp
│   │   ├── restaurant_part2_cancelled_stack.cpp
│   │   ├── restaurant_part3_recursive_menu.cpp
│   │   ├── bank_part1_token_queue.cpp
│   │   ├── bank_part2_service_history_stack.cpp
│   │   └── bank_part3_token_menu.cpp
│   ├── trees/                                         # Binary Tree & Binary Search Tree
│   │   ├── folder_management_binary_tree.cpp
│   │   └── file_management_bst.cpp
│   └── linked-list-hashing/                           # Linked List & Hash Table Case Studies
│       ├── hospital_patient_management.cpp
│       └── ecommerce_product_inventory.cpp
└── outputs/                                           # Terminal output screenshots
    ├── linear_search.png
    ├── binary_search.png
    └── stack_using_array.png
```

---

<div align="center">

Developed & maintained by **[Makarand Bobhate](https://github.com/makarandbobhate)**<br>
<sub>Released for academic reference and software engineering practice.</sub>

</div>
