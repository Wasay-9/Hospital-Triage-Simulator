// ==================================================
// MUBEEN'S PART - PATIENT INPUT AND MANAGEMENT
// ==================================================

#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAX_PATIENTS = 100;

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
// TEMPORARY STAND-INS FOR WASAY'S FUNCTIONS
// (Delete this whole block when joining with Wasay's real code)
// ==================================================
int calculateScore(const Patient *p) {
    int s = 0;
    if (p->heartRate > 120 || p->heartRate < 50) s += 2;
    if (p->systolicBP < 90) s += 2;
    if (p->oxygen < 92) s += 3;
    if (p->temperature > 39.0f) s += 1;
    s += p->painLevel / 4;
    return s;
}

int getPriority(int score) {
    if (score >= 5) return 1;
    if (score >= 3) return 2;
    return 3;
}

string priorityName(int priority) {
    if (priority == 1) return "CRITICAL";
    if (priority == 2) return "URGENT";
    return "NORMAL";
}

void sortPatients(Patient *arr, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j].score < arr[j + 1].score) {
                Patient t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
}

// ---------- FUNCTION 1: INTEGER INPUT VALIDATION ----------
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

// ---------- FUNCTION 2: DECIMAL INPUT VALIDATION ----------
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

// ---------- FUNCTION 3: CHECK DUPLICATE PATIENT ID ----------
bool idExists(const Patient *arr, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (arr[i].id == id) {
            return true;
        }
    }

    return false;
}

// ---------- FUNCTION 4: REGISTER NEW PATIENT ----------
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

    // Connect with Wasay's scoring functions
    p.score = calculateScore(&p);
    p.priority = getPriority(p.score);

    // Add patient to array
    arr[*n] = p;
    (*n)++;

    // Sort using Wasay's function
    sortPatients(arr, *n);

    cout << "\nPatient Registered Successfully!" << endl;
    cout << "Risk Score: " << p.score << endl;
    cout << "Priority: " << priorityName(p.priority) << endl;
}

// ---------- FUNCTION 5: SEARCH PATIENT ----------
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

// ---------- FUNCTION 6: DISPLAY MAIN MENU ----------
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
