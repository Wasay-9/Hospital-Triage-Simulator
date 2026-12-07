#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ---------- STRUCTURE ----------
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

// ---------- FUNCTION 1: calculate the score ----------
int calculateScore(const Patient *p) {
    int score = 0;

    // Heart rate
    if (p->heartRate > 130 || p->heartRate < 40) score += 3;
    else if (p->heartRate > 110 || p->heartRate < 50) score += 2;
    else if (p->heartRate > 100) score += 1;

    // Oxygen level
    if (p->oxygen < 90) score += 3;
    else if (p->oxygen < 94) score += 2;
    else if (p->oxygen < 96) score += 1;

    // Blood pressure
    if (p->systolicBP < 90) score += 3;
    else if (p->systolicBP < 100 || p->systolicBP > 180) score += 2;

    // Temperature
    if (p->temperature >= 39.5 || p->temperature < 35.0) score += 2;
    else if (p->temperature >= 38.0) score += 1;

    // Pain level
    if (p->painLevel >= 8) score += 2;
    else if (p->painLevel >= 5) score += 1;

    // Age (very young or elderly)
    if (p->age < 5 || p->age >= 65) score += 1;

    return score;
}

// ---------- FUNCTION 2: convert score to priority ----------
int getPriority(int score) {
    if (score >= 8) return 1;
    else if (score >= 6) return 2;
    else if (score >= 4) return 3;
    else if (score >= 2) return 4;
    else return 5;
}

// ---------- FUNCTION 3: priority number to text ----------
string priorityName(int priority) {
    if (priority == 1) return "RED (Immediate)";
    if (priority == 2) return "ORANGE (Very Urgent)";
    if (priority == 3) return "YELLOW (Urgent)";
    if (priority == 4) return "GREEN (Standard)";
    return "BLUE (Non-urgent)";
}
// ---------- FUNCTION 4: sort patients, most urgent first ----------
void sortPatients(Patient *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Patient *a = arr + j;
            Patient *b = arr + j + 1;

            bool swapNeeded = false;
            if (a->priority > b->priority) swapNeeded = true;
            else if (a->priority == b->priority && a->score < b->score) swapNeeded = true;

            if (swapNeeded) {
                Patient temp = *a;
                *a = *b;
                *b = temp;
            }
        }
    }
}

// ---------- MAIN: test with 3 sample patients ----------
int main() {
    Patient patients[3] = {
        {1, "Ali",    45, 125,  85, 88, 39.6, 9, 0, 0},
        {2, "Sara",   30,  95, 120, 98, 37.0, 3, 0, 0},
        {3, "Hamza",  70, 105, 150, 93, 38.2, 6, 0, 0}
    };

    // Calculate score and priority for each patient
    for (int i = 0; i < 3; i++) {
        Patient *p = &patients[i];
        p->score = calculateScore(p);
        p->priority = getPriority(p->score);
    }

    
    // Sort so the most urgent patient is first
    sortPatients(patients, 3);

    // Print results
    cout << left << setw(5) << "ID" << setw(10) << "Name"
         << setw(6) << "Age" << setw(8) << "Score" << "Priority" << endl;
    cout << "-------------------------------------------" << endl;

    for (int i = 0; i < 3; i++) {
        Patient *p = &patients[i];
        cout << left << setw(5) << p->id << setw(10) << p->name
             << setw(6) << p->age << setw(8) << p->score
             << p->priority << " - " << priorityName(p->priority) << endl;
    }

    return 0;
}