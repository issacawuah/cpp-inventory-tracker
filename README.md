# C++ Inventory & Expense Tracker System

## Overview
This software is a console-based Inventory and Expense Tracker built in **C++** for CSE 310 Applied Programming. It allows users to track items, record quantities and unit prices, calculate inventory valuation, search records, and securely persist data across program executions using file streams.

## Software Demo & Code Walkthrough
A video demonstration showcasing the software running, explaining the code architecture, and featuring a face/code walkthrough is available here:
- **YouTube Video Link:** [Insert Your YouTube Link Here]

## Development Environment & Technologies
- **Language:** C++ (Standard C++11/C++17)
- **Compiler:** MinGW-w64 (`g++` 16.2.0)
- **Editor:** Visual Studio Code on Windows 11
- **Storage:** Local text-based persistence via `<fstream>` (`inventory_data.txt`)

## Features & Module Requirements Met
- **Variables & Expressions:** Utilizes integers, doubles, and strings to compute item totals and portfolio valuations.
- **Conditionals & Loops:** Implements `do-while` menu loops and `if-else` branching for robust navigation and error checking.
- **Functions:** Modular design with parameter passing (`viewAllRecords`, `addItem`, `searchRecords`, `saveToFile`, `loadFromFile`).
- **STL Data Structures:** Uses `std::vector<Record>` to dynamically manage records in memory.
- **File I/O:** Automatically reads and writes records to text files to ensure data persistence.

## How to Compile and Run
1. Ensure a C++ compiler (`g++`) is installed and added to your PATH.
2. Open your terminal in the project directory (`C:\Users\user\Desktop\cpp-inventory-tracker\cpp-inventory-tracker`).
3. Compile and run the program:
   ```powershell
   g++ inventory_tracker.cpp -o inventory_tracker
   ./inventory_tracker.exe