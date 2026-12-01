/**
 * @file inventory_tracker.cpp
 * @brief C++ Console Application for Managing Inventory and Expenses
 * @author Awuah Isaac
 * @date 2026-11
 * @note Developed for CSE coursework requirements.
 */

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Structure to represent a single inventory item or expense record
struct Record {
    int id;
    string name;
    string category;
    int quantity;
    double price;
};

// Global vector to hold records in memory during runtime
vector<Record> records;
const string DATA_FILE = "inventory_data.txt";

/**
 * @brief Saves all current records from memory to a text file.
 */
void saveToFile() {
    ofstream outFile(DATA_FILE);
    if (!outFile) {
        cout << "[Error] Could not open file for writing!\n";
        return;
    }
    for (const auto& r : records) {
        outFile << r.id << "|" << r.name << "|" << r.category << "|" << r.quantity << "|" << r.price << "\n";
    }
    outFile.close();
    cout << "[Success] Data saved successfully to " << DATA_FILE << "!\n";
}

/**
 * @brief Loads existing records from the text file into memory upon startup.
 */
void loadFromFile() {
    ifstream inFile(DATA_FILE);
    if (!inFile) return; // If file doesn't exist yet, skip

    records.clear();
    Record r;
    char delimiter;
    string line;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);

        if (p1 != string::npos && p2 != string::npos && p3 != string::npos && p4 != string::npos) {
            r.id = stoi(line.substr(0, p1));
            r.name = line.substr(p1 + 1, p2 - p1 - 1);
            r.category = line.substr(p2 + 1, p3 - p2 - 1);
            r.quantity = stoi(line.substr(p3 + 1, p4 - p3 - 1));
            r.price = stod(line.substr(p4 + 1));
            records.push_back(r);
        }
    }
    inFile.close();
}

/**
 * @brief Displays all inventory items and expenses in a formatted table.
 */
void viewAllRecords() {
    if (records.empty()) {
        cout << "\n[Info] No records found in the system.\n";
        return;
    }

    cout << "\n=================================================================\n";
    cout << left << setw(6) << "ID" 
         << setw(18) << "Name" 
         << setw(15) << "Category" 
         << setw(10) << "Qty" 
         << setw(10) << "Price" 
         << "Total Value\n";
    cout << "=================================================================\n";

    double grandTotal = 0;
    for (const auto& r : records) {
        double totalVal = r.quantity * r.price;
        grandTotal += totalVal;
        cout << left << setw(6) << r.id 
             << setw(18) << r.name 
             << setw(15) << r.category 
             << setw(10) << r.quantity 
             << "$" << setw(9) << fixed << setprecision(2) << r.price 
             << " | Total: $" << totalVal << "\n";
    }
    cout << "=================================================================\n";
    cout << "Grand Total Portfolio Value: $" << fixed << setprecision(2) << grandTotal << "\n";
}

/**
 * @brief Prompts the user to add a new inventory item or expense record.
 */
void addItem() {
    Record r;
    cout << "\nEnter Item ID (integer): ";
    while (!(cin >> r.id)) {
        cout << "Invalid input. Enter an integer ID: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore();

    cout << "Enter Item Name: ";
    getline(cin, r.name);

    cout << "Enter Category (e.g., Office, Hardware, Supplies): ";
    getline(cin, r.category);

    cout << "Enter Quantity: ";
    while (!(cin >> r.quantity)) {
        cout << "Invalid input. Enter quantity: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "Enter Unit Price ($): ";
    while (!(cin >> r.price)) {
        cout << "Invalid input. Enter unit price: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    records.push_back(r);
    saveToFile();
    cout << "[Success] Item added and saved successfully!\n";
}

/**
 * @brief Searches for records by name or category.
 */
void searchRecords() {
    if (records.empty()) {
        cout << "\n[Info] No records to search.\n";
        return;
    }

    cin.ignore();
    cout << "\nEnter keyword to search (Name or Category): ";
    string query;
    getline(cin, query);

    bool found = false;
    cout << "\n--- Search Results ---\n";
    for (const auto& r : records) {
        if (r.name.find(query) != string::npos || r.category.find(query) != string::npos) {
            cout << "ID: " << r.id << " | Name: " << r.name << " | Category: " << r.category 
                 << " | Qty: " << r.quantity << " | Price: $" << r.price << "\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No matching records found for \"" << query << "\".\n";
    }
}

/**
 * @brief Main execution loop displaying the interactive menu.
 */
int main() {
    loadFromFile(); // Load saved records on startup
    int choice;

    do {
        cout << "\n=== C++ INVENTORY & EXPENSE TRACKER ===\n";
        cout << "1. View All Records\n";
        cout << "2. Add New Item / Expense\n";
        cout << "3. Search Records\n";
        cout << "4. Save & Refresh Data\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        
        if (!(cin >> choice)) {
            cout << "Invalid choice. Please enter a number between 1 and 5.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                viewAllRecords();
                break;
            case 2:
                addItem();
                break;
            case 3:
                searchRecords();
                break;
            case 4:
                saveToFile();
                break;
            case 5:
                saveToFile();
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please select between 1 and 5.\n";
        }
    } while (choice != 5);

    return 0;
}