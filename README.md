# Multi-Level Parking Management System

A console-based **Multi-Level Parking Management System** developed in C++ using Object-Oriented Programming (OOP) principles and Standard Template Library (STL) data structures. This project automates vehicle entry/exit, floor-wise slot allocation, waiting queue handling, billing analytics, and administrative rate management.

---

## Features

- **Vehicle Management & Factory Pattern:** Supports multiple vehicle categories (`SUV`, `Sedan`, `TwoWheeler`) with dynamic creation via `VehicleFactory` and custom exception handling (`VehicleException`).
- **Multi-Level Grid & VIP Slots:** Manages 4 floors with 15 slots per floor (including dedicated VIP slots) and renders a visual ASCII parking map (`[X]` Occupied, `[V]` VIP Available, `[ ]` Regular Available).
- **Real-Time Vehicle Tracking:** Uses `std::map` to track active vehicles by license plate number along with their exact floor and slot coordinates.
- **Waiting Queue System:** Automatically queues incoming vehicles using `std::queue` when parking capacity is full and notifies the next vehicle upon slot release.
- **Billing & Revenue Analytics:** Generates itemized exit bills, tracks revenue by vehicle category, sorts records by amount or duration, and identifies highest-paying and longest-parked vehicles.
- **Admin Dashboard:** Password-protected administrative panel (`jiit_admin`) allowing authorized personnel to inspect and dynamically update hourly parking rates.

---

## Team Members & Contributions

| Team Member | Role / Module Contribution |
| :--- | :--- |
| **Divyansh Mishra** | Vehicle Hierarchy (`Vehicle`, `SUV`, `Sedan`, `TwoWheeler`), `VehicleFactory`, and `VehicleException` |
| **Vipul Goel** | Multi-Level Slot Grid (`ParkingSlot`, `ParkingGrid`), `WaitingQueue`, and `VehicleTracker` |
| **Nidhish Gupta** | Billing Engine (`Bill`, `BillingSystem`), Revenue Analytics, and Report Sorting |
| **Shivansh Agrawal** | Admin Authentication & Dashboard (`AdminSystem`), Custom Exceptions, and Main System Integration |

---

## Tech Stack

- **Language:** C++ (C++11 or later)
- **Concepts Used:** Inheritance, Polymorphism, Abstract Base Classes, Factory Design Pattern, Exception Handling
- **STL Containers & Algorithms:** `vector`, `map`, `queue`, `pair`, `sort`, `accumulate`, `max_element`, `find_if`, `count_if`

---

## Getting Started

### Prerequisites
- A C++ compiler supporting C++11 or higher (`g++`, `clang++`, or MSVC)

### Compilation & Execution
1. Clone or download the repository files.
2. Compile the C++ source file:
   ```bash
   g++ -std=c++11 parking_management_system.cpp -o parking_system
   ```
3. Run the executable:
   ```bash
   ./parking_system
   ```
   *(On Windows, run `parking_system.exe`)*

---

## Default Credentials & Configuration

- **Admin Password:** `jiit_admin`
- **Total Floors:** `4`
- **Slots per Floor:** `15` (First `2` slots per floor reserved as VIP)
- **Default Hourly Exit Rates:**
  - **SUV:** Rs 50 / hour
  - **Sedan:** Rs 40 / hour
  - **TwoWheeler:** Rs 20 / hour
