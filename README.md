# Hospital Emergency Patient Handling System

A C++ Data Structures and Algorithms (DSA) mini-project implementing and comparing emergency department patient scheduling approaches. Developed by **Group 5**.

---

## 👥 Group Members & Roll Numbers
* **U24ev035**
* **U24ev029**
* **U24ev039**
* **U24ev043**
* **U24ev046**

---

## 📝 Project Overview

In an emergency department, processing patients strictly in the order of their arrival (First-In, First-Out) can have catastrophic consequences for those with life-critical conditions. This project designs, implements, and compares two patient handling systems:

1. **Approach 1: FIFO Queue (Baseline)**
   * Processes patients in order of their arrival.
   * Simple implementation with $O(1)$ operations, but fails to prioritize high-severity cases.
   
2. **Approach 2: Priority Queue / Min-Heap (Final Choice)**
   * Leverages a Min-Heap structure to always treat the patient with the highest medical severity first.
   * Employs arrival-time tie-breaking for patients with equal severity.
   * Ensures $O(\log n)$ insertion and removal operations, vastly improving critical patient outcomes.

---

## 🛠️ Tech Stack & Features

* **Language:** C++11 (using STL structures: `<queue>`, `<vector>`, `<iomanip>`, and sorting algorithms).
* **Simulations:** Fully automated comparative simulation on a demo dataset of 10 patients.
* **Interactive Mode:** Command-line dashboard allowing live addition, queue updates, dynamic priority adjustment, and sequential treatment of patients.

---

## 🚀 How to Run the Project

1. **Compile the source code:**
   ```bash
   g++ -std=c++11 hospital_emergency.cpp -o hospital_emergency
   ```
2. **Execute the compiled binary:**
   ```bash
   ./hospital_emergency
   ```
