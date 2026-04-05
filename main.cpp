#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdlib>

using namespace std;

const int MAX = 100;

struct Attendance {
    int id;
    string name;
    string date;
    string status; 
};

Attendance records[MAX];
int count = 0;

void add_record();
void mark_attendance();
void view_attendance();
void search_record();
void save();
void load();

void add_record() {
    if (count >= MAX) {
        cout << "Record list is full." << endl;
        return;
    }

    int newId;
    cout << "Enter ID: ";
    cin >> newId;
    cin.ignore();

    // Check for duplicate ID
    for (int i = 0; i < count; i++) {
        if (records[i].id == newId) {
            cout << "Error: ID already exists!" << endl;
            return;
        }
    }

    records[count].id = newId;

    cout << "Enter Name: ";
    getline(cin, records[count].name);

    cout << "Enter Date: ";
    getline(cin, records[count].date);

    records[count].status = "Absent";
    count++;

    cout << "Student record added successfully." << endl;
}

void mark_attendance() {
    if (count == 0) {
        cout << "No records available." << endl;
        return;
    }

    cout << "\n--- Select a record to mark ---" << endl;
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". ID: " << records[i].id 
             << " | Name: " << records[i].name 
             << " | Date: " << records[i].date 
             << " | Status: " << records[i].status << endl;
    }

    int choice;
    cout << "Enter record number (1-" << count << "): ";
    cin >> choice;
    cin.ignore();

    if (choice >= 1 && choice <= count) {
        int idx = choice - 1;

        cout << "Enter status (Present/Absent): ";
        string input;
        getline(cin, input);

        // Normalize input
        if (input == "present" || input == "PRESENT")
            records[idx].status = "Present";
        else if (input == "absent" || input == "ABSENT")
            records[idx].status = "Absent";
        else
            records[idx].status = input;

        cout << "Attendance updated." << endl;
    } else {
        cout << "Invalid selection." << endl;
    }
}

void view_attendance() {
    if (count == 0) {
        cout << "No records available." << endl;
        return;
    }

    cout << "Current Attendance List:" << endl;
    for (int i = 0; i < count; i++) {
        cout << "ID: " << records[i].id
             << " | Name: " << records[i].name
             << " | Date: " << records[i].date
             << " | Status: " << records[i].status << endl;
    }
}

void search_record() {
    int searchId;
    cout << "Enter ID to search: ";
    cin >> searchId;

    bool found = false;
    for (int i = 0; i < count; i++) {
        if (records[i].id == searchId) {
            cout << "Found: ID " << records[i].id
                 << " | Name: " << records[i].name
                 << " | Status: " << records[i].status << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Record not found." << endl;
    }
}

void attendance_summary() {
    int present = 0, absent = 0;

    for (int i = 0; i < count; i++) {
        if (records[i].status == "Present")
            present++;
        else
            absent++;
    }

    cout << "\n--- Attendance Summary ---" << endl;
    cout << "Present: " << present << endl;
    cout << "Absent: " << absent << endl;
}

void save() {
    ofstream file("attendance.txt");
    if (!file) {
        cout << "Error opening file." << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        file << records[i].id << "|"
             << records[i].name << "|"
             << records[i].date << "|"
             << records[i].status << endl;
    }
    file.close();
    cout << "Attendance saved successfully." << endl;
}

void load() {
    ifstream file("attendance.txt");
    if (!file) {
        cout << "No previous records found." << endl;
        return;
    }

    count = 0;
    string line;

    while (count < MAX && getline(file, line, '|')) {
        try {
            records[count].id = stoi(line);
        } catch (...) {
            cout << "Error reading ID. Skipping record." << endl;
            continue;
        }

        getline(file, records[count].name, '|');
        getline(file, records[count].date, '|');
        getline(file, records[count].status);

        count++;
    }

    file.close();
    cout << "Attendance records loaded successfully." << endl;
}

void delete_record() {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    for (int i = 0; i < count; i++) {
        if (records[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                records[j] = records[j + 1];
            }
            count--;
            cout << "Record deleted." << endl;
            return;
        }
    }
    cout << "Record not found." << endl;
}

int main() {
    int choice;
    load();

    do {
        cout << endl;
        cout << "--- Attendance Management System ---" << endl;
        cout << "1. Add Record" << endl;
        cout << "2. Mark Attendance" << endl;
        cout << "3. View Attendance" << endl;
        cout << "4. Search Record by ID" << endl;
        cout << "5. Save & Exit" << endl;
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) add_record();
        else if (choice == 2) mark_attendance();
        else if (choice == 3) view_attendance();
        else if (choice == 4) search_record();
        else if (choice == 5) {
            save();
            cout << "System closed successfully." << endl;
        } else {
            cout << "Invalid choice. Choose between 1-5." << endl;
        }
        
    } while (choice != 5);

    return 0;
}