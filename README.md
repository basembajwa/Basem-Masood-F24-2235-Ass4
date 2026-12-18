# Haripur City Information and Navigation System

**Data Structures and Algorithms — Assignment 4 (C++)**  
Implementation of Hashing, Binary Search Trees, Graphs, Binary Min-Heap, Dijkstra's Shortest-Path Algorithm, and Topological Sorting (Kahn's Algorithm) **without** STL data structure containers (`std::queue`, `std::deque`, `std::priority_queue`, `std::list`, `std::map`, `std::set`, `std::unordered_map`) or pre-built DSA libraries.

Only standard headers `<iostream>`, `<string>`, and `<ctime>` are used alongside custom classes, structs, pointers, dynamic memory allocation, and fixed-size arrays.

---

## Student Information

| Field | Details |
| :--- | :--- |
| **University** | University of Haripur — Department of Information Technology |
| **Course** | Data Structures and Algorithms (Post-Midterm Practical Assignment, 10 Marks) |
| **Assignment** | ASSIGNMENT 4 |
| **Student Name** | Basem Masood |
| **Roll Number** | F24-2235 |
| **Section** | A |
| **Submission Date** | 18 December 2026 |
| **Graph Travel Mode** | Driving (Google Maps) |
| **Repository URL** | https://github.com/basembajwa/Basem-Masood-F24-2235-Ass4 |

> On every launch, `displayBanner()` prints `DATA STRUCTURES AND ALGORITHMS`, `ASSIGNMENT 4`, `Basem Masood`, `F24-2235`, and the live local system date/time using `<ctime>` (`time()`, `localtime_r` / `localtime_s` / `localtime`, and `strftime()`).

---

## Personalized Parameters (Roll No: `F24-2235`)

All sizing, keys, and graph endpoints are derived from the last two digits `RR = 35`:

| Parameter | Formula / Rule | Calculation | Value |
| :--- | :--- | :--- | :--- |
| `RR` | Last two digits of roll number | Digits `"35"` | `35` |
| `T` | Tens digit of `RR` | `35 / 10` | `3` |
| `U` | Units digit of `RR` | `35 mod 10` | `5` |
| Hash Table Size (`m`) | `11 + (RR mod 5)` | `11 + (35 mod 5)` | `11` |
| Hash Function | `(ASCII Sum(key) + RR) mod m` | `(ASCII Sum(key) + 35) mod 11` | `0..10` |
| BST Keys (`i = 0..
