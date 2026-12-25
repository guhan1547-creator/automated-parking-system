
# Automated Parking Space Detection and Allocation System

## Project Overview
The Automated Parking Space Detection and Allocation System is a C-based application designed to simplify vehicle parking management. It helps manage parking slots, allocate available spaces, track vehicle entry and exit, and calculate parking fees automatically.

The system aims to reduce manual work, avoid duplicate slot allocation, and improve parking space utilization.

## Objectives
- Manage parking slots efficiently.
- Display total, occupied, and available parking spaces.
- Allocate parking slots to incoming vehicles.
- Prevent duplicate vehicle and slot allocation.
- Record vehicle entry and exit times.
- Calculate parking charges based on parking duration.
- Generate daily parking utilization reports.

## Key Features
1. **Parking Slot Management:** Displays the total number of parking slots and their availability.
2. **Vehicle Entry:** Registers incoming vehicles and allocates available parking slots.
3. **Duplicate Prevention:** Prevents the same vehicle from being allocated multiple parking slots.
4. **Vehicle Exit:** Identifies parked vehicles using their vehicle number plates.
5. **Automatic Time Tracking:** Records vehicle entry and exit times using the system clock.
6. **Parking Fee Calculation:** Calculates parking charges based on the duration of parking.
7. **Daily Report:** Provides information about parking usage and slot utilization.

## Technologies Used
- Programming Language: C
- Compiler: GCC
- Development Environment: Visual Studio Code
- Version Control: Git and GitHub

## Concepts Used
- Variables and Data Types
- Conditional Statements
- Loops
- Arrays
- Functions
- String Handling
- Time Handling using `time.h`

## Project Structure
- `main.c` — Unified Automated Parking Management System integrating all team modules (Outputs 1–6) with shared slot state and daily reporting.
- `output1.c` — Individual module for parking slot summary (Output 1).
- `output2.c` — Individual module for basic parking slot allocation (Output 2).
- `output3and4.c` — Individual module for vehicle entry, duplicate prevention, exit, and automatic time-based billing (Outputs 3 & 4).
- `output5and6.c` — Individual module for manual parking charge calculation and daily utilization report generation (Outputs 5 & 6).

## How to Compile and Run
```bash
gcc -Wall -Wextra -std=c11 main.c -o parking_system
./parking_system
```
On Windows (MinGW):
```bash
gcc -Wall -Wextra -std=c11 main.c -o parking_system.exe
parking_system.exe
```

## Unified Menu Options (`main.c`)
1. **Display Parking Slot Summary (Outputs 1 & 2)** — Shows total, occupied, and available slots with individual status and vehicle numbers.
2. **Vehicle Entry (Output 3)** — Registers an incoming vehicle, prevents duplicate parking, allocates the first available slot, and records entry time.
3. **Vehicle Exit & Parking Bill (Output 4)** — Computes parking duration and fee (Rs. 20/hr, min 1 hr rounded up), logs the session into the daily report, and frees the slot.
4. **Calculate Parking Charge (Output 5)** — Calculates fees from manually entered 24-hour (`HH MM`) entry/exit times and logs the record into the daily report.
5. **Generate Daily Utilization Report (Output 6)** — Displays the daily utilization summary and saves it to `daily_report.txt`.
6. **Exit Program** — Saves the daily report and exits.

## Project Team
**Team 11**

## Project Goal
To develop a simple, efficient, and user-friendly parking management application using the C programming language.

