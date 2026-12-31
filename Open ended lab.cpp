// Open-Ended Lab: Farm Record Keeping Program
// Course: CS-303 Programming Fundamentals
// Name: Mahnoor Faheem
// Roll Number: 10

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct Record {
    string date;
    string type;
    string item;
    double amount;
};

vector<Record> records;

void loadFile() {
    ifstream file("farm.csv");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Record r;
        string amountText;

        if (!getline(ss, r.date, ',')) continue;
        if (!getline(ss, r.type, ',')) continue;
        if (!getline(ss, r.item, ',')) continue;
        if (!getline(ss, amountText)) continue;

        r.amount = stod(amountText);
        records.push_back(r);
    }
}

void saveFile() {
    ofstream file("farm.csv");
    for (auto r : records) {
        file << r.date << "," << r.type << ","
             << r.item << "," << r.amount << endl;
    }
}

void addRecord() {
    Record r;
    cout << "Enter date (2026-12-31): ";
    cin >> r.date;

    int choice;
    cout << "1. Expense\n2. Sale\nEnter choice: ";
    cin >> choice;

    if (choice == 1) r.type = "Expense";
    else if (choice == 2) r.type = "Sale";
    else {
        cout << "Invalid choice\n";
        return;
    }

    cout << "Enter item: ";
    cin >> r.item;

    cout << "Enter amount: ";
    cin >> r.amount;

    if (r.amount < 0) {
        cout << "Invalid amount\n";
        return;
    }

    records.push_back(r);
    saveFile();
    cout << "Record saved\n";
}

void showRecords() {
    if (records.empty()) {
        cout << "No records found\n";
        return;
    }

    for (auto r : records) {
        cout << r.date << " " << r.type << " "
             << r.item << " " << r.amount << endl;
    }
}

void showProfitLoss() {
    double expense = 0, sale = 0;

    for (auto r : records) {
        if (r.type == "Expense") expense += r.amount;
        else if (r.type == "Sale") sale += r.amount;
    }

    cout << "Total Expense = " << expense << endl;
    cout << "Total Sale = " << sale << endl;

    if (sale >= expense)
        cout << "Profit = " << sale - expense << endl;
    else
        cout << "Loss = " << expense - sale << endl;
}

int main() {
    cout << "Open-Ended Lab: Farm Record Keeping Program\n";
    cout << "Name: Abdullah Faheem\n";
    cout << "Roll Number: 10\n";

    loadFile();
    int choice;

    do {
        cout << "\n--- Farm Record Keeping ---\n";
        cout << "1. Add Record\n";
        cout << "2. Show Records\n";
        cout << "3. Show Profit/Loss\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) addRecord();
        else if (choice == 2) showRecords();
        else if (choice == 3) showProfitLoss();
        else if (choice == 4) cout << "Goodbye\n";
        else cout << "Invalid choice\n";

    } while (choice != 4);

    return 0;
}
