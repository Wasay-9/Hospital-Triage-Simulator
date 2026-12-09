
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

const int MAX_PATIENTS = 100;

// ==================================================
// STRUCTURE - WASAY
// ==================================================

struct Patient {
    int id;
    string name;
    int age;
    int heartRate;
    int systolicBP;
    int oxygen;
    float temperature;
    int painLevel;
    int score;
    int priority;
};

// ==================================================
// WASAY'S PART - TRIAGE FUNCTIONS
// ==================================================

// FUNCTION 1: Calculate score

int calculateScore(const Patient *p) {
    int score = 0;

    if (p->heartRate > 130 || p->heartRate < 40)
        score += 3;
    else if (p->heartRate > 110 || p->heartRate < 50)
        score += 2;
    else if (p->heartRate > 100)
        score += 1;

    if (p->oxygen < 90)
        score += 3;
    else if (p->oxygen < 94)
        score += 2;
    else if (p->oxygen < 96)
        score += 1;

    if (p->systolicBP < 90)
        score += 3;
    else if (p->systolicBP < 100 || p->systolicBP > 180)
        score += 2;

    if (p->temperature >= 39.5 || p->temperature < 35.0)
        score += 2;
    else if (p->temperature >= 38.0)
        score += 1;

    if (p->painLevel >= 8)
        score += 2;
    else if (p->painLevel >= 5)
        score += 1;

    if (p->age < 5 || p->age >= 65)
        score += 1;

    return score;
}

// FUNCTION 2: Convert score to priority

int getPriority(int score) {
    if (score >= 8) return 1;
    else if (score >= 6) return 2;
    else if (score >= 4) return 3;
    else if (score >= 2) return 4;
    else return 5;
}

// FUNCTION 3: Priority name

string priorityName(int priority) {
    if (priority == 1) return "RED (Immediate)";
    if (priority == 2) return "ORANGE (Very Urgent)";
    if (priority == 3) return "YELLOW (Urgent)";
    if (priority == 4) return "GREEN (Standard)";
    return "BLUE (Non-urgent)";
}

// FUNCTION 4: Sort patients

void sortPatients(Patient *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Patient *a = arr + j;
            Patient *b = arr + j + 1;

            bool swapNeeded = false;

            if (a->priority > b->priority)
                swapNeeded = true;
            else if (a->priority == b->priority &&
                     a->score < b->score)
                swapNeeded = true;

            if (swapNeeded) {
                Patient temp = *a;
                *a = *b;
                *b = temp;
            }
        }
    }
}

// FUNCTION 5: Print waiting queue

void printQueue(const Patient *arr, int n) {
    if (n == 0) {
        cout << "No patients in the waiting queue." << endl;
        return;
    }

    cout << left << setw(5) << "ID"
         << setw(10) << "Name"
         << setw(6) << "Age"
         << setw(8) << "Score"
         << "Priority" << endl;

    cout << "-------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        const Patient *p = arr + i;

        cout << left << setw(5) << p->id
             << setw(10) << p->name
             << setw(6) << p->age
             << setw(8) << p->score
             << p->priority << " - "
             << priorityName(p->priority) << endl;
    }
}

// FUNCTION 6: Treat next patient

void treatNext(Patient *arr, int *n) {
    if (*n == 0) {
        cout << "No patients waiting." << endl;
        return;
    }

    cout << "Treating: " << arr->name << " - "
         << priorityName(arr->priority) << endl;

    for (int i = 0; i < *n - 1; i++) {
        *(arr + i) = *(arr + i + 1);
    }

    (*n)--;
}

// FUNCTION 7: Show statistics

void showStatistics(const Patient *arr, int n) {
    int counts[5] = {0, 0, 0, 0, 0};
    int totalScore = 0;

    for (int i = 0; i < n; i++) {
        if ((arr + i)->priority >= 1 &&
            (arr + i)->priority <= 5) {
            counts[(arr + i)->priority - 1]++;
        }

        totalScore += (arr + i)->score;
    }

    cout << "\n=== Statistics ===" << endl;
    cout << "Patients waiting : " << n << endl;
    cout << "RED (Immediate)  : " << counts[0] << endl;
    cout << "ORANGE           : " << counts[1] << endl;
    cout << "YELLOW           : " << counts[2] << endl;
    cout << "GREEN            : " << counts[3] << endl;
    cout << "BLUE             : " << counts[4] << endl;

    if (n > 0) {
        cout << "Average score    : "
             << (float)totalScore / n << endl;
    }
}

// ==================================================
// MUBEEN'S PART - INPUT AND MANAGEMENT FUNCTIONS
// ==================================================

// FUNCTION 1: Integer input validation

int readIntRange(string message, int minValue, int maxValue) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value && value >= minValue &&
            value <= maxValue) {
            return value;
        }

        cout << "Invalid input! Please try again." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// FUNCTION 2: Decimal input validation

float readFloatRange(string message, float minValue,
                     float maxValue) {
    float value;

    while (true) {
        cout << message;

        if (cin >> value && value >= minValue &&
            value <= maxValue) {
            return value;
        }

        cout << "Invalid input! Please enter a valid value."
             << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// FUNCTION 3: Check duplicate patient ID

bool idExists(const Patient *arr, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) {
            return true;
        }
    }

    return false;
}

// FUNCTION 4: Register new patient

void registerPatient(Patient *arr, int *n) {
    if (*n >= MAX_PATIENTS) {
        cout << "Patient limit reached!" << endl;
        return;
    }

    Patient p;

    cout << "\n========== PATIENT REGISTRATION =========="
         << endl;

    p.id = readIntRange("Enter Patient ID (1-999999): ",
                        1, 999999);

    if (idExists(arr, *n, p.id)) {
        cout << "This Patient ID already exists!" << endl;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    do {
        cout << "Enter Patient Name: ";
        getline(cin, p.name);

        if (p.name.empty()) {
            cout << "Name cannot be empty!" << endl;
        }

    } while (p.name.empty());

    p.age = readIntRange("Enter Age (0-120): ", 0, 120);

    p.heartRate = readIntRange(
        "Enter Heart Rate (20-250): ", 20, 250);

    p.systolicBP = readIntRange(
        "Enter Systolic Blood Pressure (40-250): ",
        40, 250);

    p.oxygen = readIntRange(
        "Enter Oxygen Level (0-100): ", 0, 100);

    p.temperature = readFloatRange(
        "Enter Temperature (25-45): ", 25.0, 45.0);

    p.painLevel = readIntRange(
        "Enter Pain Level (0-10): ", 0, 10);

    p.score = calculateScore(&p);
    p.priority = getPriority(p.score);

    arr[*n] = p;
    (*n)++;

    sortPatients(arr, *n);

    cout << "\nPatient Registered Successfully!" << endl;
    cout << "Risk Score: " << p.score << endl;
    cout << "Priority: " << priorityName(p.priority) << endl;
}

// FUNCTION 5: Search patient

void searchPatient(const Patient *arr, int n) {
    if (n == 0) {
        cout << "\nNo patients available!" << endl;
        return;
    }

    int id = readIntRange(
        "Enter Patient ID to Search: ", 1, 999999);

    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) {
            cout << "\n========== PATIENT DETAILS =========="
                 << endl;

            cout << "Patient ID: " << arr[i].id << endl;
            cout << "Name: " << arr[i].name << endl;
            cout << "Age: " << arr[i].age << endl;
            cout << "Heart Rate: " << arr[i].heartRate << endl;
            cout << "Blood Pressure: " << arr[i].systolicBP << endl;
            cout << "Oxygen Level: " << arr[i].oxygen << "%" << endl;
            cout << "Temperature: " << arr[i].temperature << endl;
            cout << "Pain Level: " << arr[i].painLevel << endl;
            cout << "Risk Score: " << arr[i].score << endl;

            cout << "Priority: "
                 << priorityName(arr[i].priority) << endl;

            return;
        }
    }

    cout << "\nPatient Not Found!" << endl;
}

// FUNCTION 6: Display main menu

void displayMenu() {
    cout << "\n====================================" << endl;
    cout << "       HOSPITAL TRIAGE SIMULATOR" << endl;
    cout << "====================================" << endl;

    cout << "1. Register New Patient" << endl;
    cout << "2. Display Waiting Queue" << endl;
    cout << "3. Search Patient" << endl;
    cout << "4. Treat Next Patient" << endl;
    cout << "5. Show Statistics" << endl;
    cout << "0. Exit" << endl;

    cout << "====================================" << endl;
}

// ==================================================
// MAIN FUNCTION - SHARED
// ==================================================

int main() {
    Patient patients[MAX_PATIENTS];

    int count = 0;
    int choice;

    do {
        displayMenu();

        choice = readIntRange(
            "Enter your choice (0-5): ", 0, 5);

        switch (choice) {
            case 1:
                registerPatient(patients, &count);
                break;

            case 2:
                printQueue(patients, count);
                break;

            case 3:
                searchPatient(patients, count);
                break;

            case 4:
                treatNext(patients, &count);
                break;

            case 5:
                showStatistics(patients, count);
                break;

            case 0:
                cout << "\nThank you for using "
                     << "Hospital Triage Simulator."
                     << endl;
                break;
        }

    } while (choice != 0);

    return 0;
}
