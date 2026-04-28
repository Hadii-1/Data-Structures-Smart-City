# Smart City Infrastructure Simulation
## FAST University - Data Structures Assignment 2

A comprehensive C++ simulation of modern urban infrastructure, focusing on multi-layered transportation networks and emergency response systems. This project implements complex non-linear linked structures without the use of the C++ Standard Template Library (STL).

---

## 🚩 Project Overview
This project is divided into two primary modules:

### 1. Multi-Layer Smart Transportation Network
A simulation of Islamabad’s transit system using a **Multi-Dimensional Linked List**. 
* **Layers:** HyperLoop (Fastest), Metro, Bus, Bike Sharing, and Walking (Slowest).
* **Dynamics:** Nodes are linked horizontally (same mode) and vertically (same station, different mode).
* **Pathfinding:** A greedy algorithm that prioritizes speed but allows for "down-switching" when stations are unavailable.
* **Backtracking:** Stack-based implementation to undo moves and track journey history.

### 2. Smart Emergency Response System
A **2D Linked List** management system for city zones and emergency units (Ambulances, Fire Trucks, Police).
* **Queue Management:** FCFS (First-Come, First-Served) processing for emergency requests.
* **Cross-Zone Dispatch:** If a zone is out of units, the system searches neighboring zones.
* **Optimization:** Analytical functions to detect high-load zones and recommend resource redistribution.

---

## 🛠 Features & Data Structures
This project emphasizes manual memory management and custom data structure implementation:
* **Multi-Dimensional Linked Lists:** For the 5-layer transit grid.
* **2D Linked Lists:** For Zone-to-Unit emergency mapping.
* **Custom Stack:** To handle route backtracking and incident history.
* **Custom Queue:** To manage emergency service requests.
* **Pointer Manipulation:** Direct handling of `up`, `down`, `next`, and `prev` pointers.

---

## 📂 Class Structure
- `TransportNode`: Represents a station with 4-way connectivity.
- `TransportNetwork`: Manages layers, station insertion/deletion, and pathfinding.
- `EmergencyUnit`: Represents specific response vehicles and their status.
- `EmergencySystem`: Manages zones, unit dispatching, and load analysis.
- `Stack`: A template-ready or manual implementation for undo operations.
- `Queue`: For managing incoming emergency calls.

---
