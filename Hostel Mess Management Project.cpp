#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int id;
    string name;
    int meals = 0;
    int guestMeals = 0;
    int leaveDays = 0;
};

vector<Student> students;
double mealRate = 150, guestRate = 300, rebatePerDay = 450;

void loadRates() {
    ifstream f("rates.txt");
    if (f) f >> mealRate >> guestRate >> rebatePerDay;
}
void saveRates() {
    ofstream f("rates.txt");
    f << mealRate << " " << guestRate << " " << rebatePerDay;
}

void loadStudents() {
    ifstream f("students.csv");
    Student s; char comma;
    while (f >> s.id >> comma) {
        getline(f, s.name, ',');
        f >> s.meals >> comma >> s.guestMeals >> comma >> s.leaveDays;
        students.push_back(s);
    }
}
void saveStudents() {
    ofstream f("students.csv");
    for (auto &s : students)
        f << s.id << "," << s.name << "," << s.meals << ","
          << s.guestMeals << "," << s.leaveDays << "\n";
}

Student* findStudent(int id) {
    for (auto &s : students)
        if (s.id == id) return &s;
    return nullptr;
}

void registerStudent() {
    Student s;
    cout << "Enter ID: "; cin >> s.id;
    if (s.id <= 0 || findStudent(s.id)) {
        cout << "Invalid or duplicate ID.\n"; return;
    }
    cin.ignore();
    cout << "Enter name: "; getline(cin, s.name);
    if (s.name.empty()) { cout << "Name cannot be empty.\n"; return; }
    students.push_back(s);
    saveStudents();
    cout << "Student registered.\n";
}

void recordMeal(bool guest) {
    int id; cout << "Enter student ID: "; cin >> id;
    Student* s = findStudent(id);
    if (!s) { cout << "Student not found.\n"; return; }
    if (guest) s->guestMeals++; else s->meals++;
    saveStudents();
    cout << "Meal recorded for " << s->name << ".\n";
}

void markLeave() {
    int id, days;
    cout << "Enter student ID: "; cin >> id;
    Student* s = findStudent(id);
    if (!s) { cout << "Student not found.\n"; return; }
    cout << "Enter leave days: "; cin >> days;
    if (days <= 0 || days > 31) { cout << "Invalid days.\n"; return; }
    s->leaveDays += days;
    saveStudents();
    cout << "Leave rebate added.\n";
}

double bill(Student &s) {
    double total = s.meals * mealRate + s.guestMeals * guestRate
                 - s.leaveDays * rebatePerDay;
    return total < 0 ? 0 : total;
}

void showBill() {
    int id; cout << "Enter student ID: "; cin >> id;
    Student* s = findStudent(id);
    if (!s) { cout << "Student not found.\n"; return; }
    cout << "\nName: " << s->name
         << "\nMeals: " << s->meals << " x " << mealRate
         << "\nGuest meals: " << s->guestMeals << " x " << guestRate
         << "\nLeave days: " << s->leaveDays << " x " << rebatePerDay
         << "\nTotal bill: Rs. " << bill(*s) << "\n";
}

void monthlyReport() {
    double grand = 0; int totalMeals = 0;
    cout << "\nID\tName\tMeals\tGuest\tLeave\tBill\n";
    for (auto &s : students) {
        cout << s.id << "\t" << s.name << "\t" << s.meals << "\t"
             << s.guestMeals << "\t" << s.leaveDays << "\t" << bill(s) << "\n";
        grand += bill(s); totalMeals += s.meals + s.guestMeals;
    }
    cout << "Total meals served: " << totalMeals
         << "\nTotal collection: Rs. " << grand << "\n";

    ofstream f("monthly_report.txt");
    for (auto &s : students)
        f << s.id << " " << s.name << " Bill: " << bill(s) << "\n";
    cout << "Report saved in monthly_report.txt\n";
}

void changeRates() {
    cout << "Meal rate: "; cin >> mealRate;
    cout << "Guest rate: "; cin >> guestRate;
    cout << "Rebate per leave day: "; cin >> rebatePerDay;
    if (mealRate < 0 || guestRate < 0 || rebatePerDay < 0) {
        cout << "Rates cannot be negative.\n"; loadRates(); return;
    }
    saveRates();
    cout << "Rates updated.\n";
}

int main() {
    loadRates();
    loadStudents();
    int choice;
    do {
        cout << "\n--- Hostel Mess Management System ---\n"
             << "1. Register student\n2. Record daily meal\n"
             << "3. Record guest meal\n4. Mark leave\n"
             << "5. Show student bill\n6. Monthly report\n"
             << "7. Change rates\n0. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: registerStudent(); break;
            case 2: recordMeal(false); break;
            case 3: recordMeal(true); break;
            case 4: markLeave(); break;
            case 5: showBill(); break;
            case 6: monthlyReport(); break;
            case 7: changeRates(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
