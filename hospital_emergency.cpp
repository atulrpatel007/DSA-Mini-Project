/*
 * Hospital Emergency Patient Handling System
 * Group 5 - DSA Project
 * Roll No.: U24ev035, U24ev029, U24ev039, U24ev043, U24ev046
 *
 * Approaches Implemented:
 * 1. FIFO Queue (Simple arrival-order processing)
 * 2. Priority Queue / Min-Heap (Severity-based processing) [FINAL CHOICE]
 */

#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────
//  PATIENT STRUCTURE
// ─────────────────────────────────────────────
struct Patient {
    int    id;
    string name;
    int    severity;      // 1 = Life-Critical, 2 = High, 3 = Medium, 4 = Low
    int    arrivalTime;   // simulated time in minutes
    int    waitTime;      // filled after serving
    bool   isServed;

    // For Priority Queue: lower severity number = higher priority
    // Tie-break by arrivalTime (FIFO within same severity)
    bool operator>(const Patient& other) const {
        if (severity != other.severity) return severity > other.severity;
        return arrivalTime > other.arrivalTime;
    }
};

string severityLabel(int s) {
    switch(s) {
        case 1: return "LIFE-CRITICAL";
        case 2: return "HIGH         ";
        case 3: return "MEDIUM       ";
        case 4: return "LOW          ";
        default: return "UNKNOWN      ";
    }
}

void printSeparator() {
    cout << string(72, '=') << "\n";
}
void printLine() {
    cout << string(72, '-') << "\n";
}

// ─────────────────────────────────────────────
//  APPROACH 1: FIFO QUEUE
// ─────────────────────────────────────────────
void simulateFIFO(vector<Patient> patients) {
    printSeparator();
    cout << "  APPROACH 1: FIFO QUEUE SIMULATION\n";
    printSeparator();
    cout << left
         << setw(5)  << "ID"
         << setw(16) << "Name"
         << setw(15) << "Severity"
         << setw(14) << "Arrival(min)"
         << setw(12) << "Served@"
         << "Wait(min)\n";
    printLine();

    queue<Patient> fifoQ;
    // Sort by arrival time
    sort(patients.begin(), patients.end(), [](const Patient& a, const Patient& b){
        return a.arrivalTime < b.arrivalTime;
    });
    for (auto& p : patients) fifoQ.push(p);

    int currentTime = 0;
    int totalWait   = 0;
    int criticalDelays = 0;

    while (!fifoQ.empty()) {
        Patient p = fifoQ.front(); fifoQ.pop();
        int servedAt = max(currentTime, p.arrivalTime);
        int wait     = servedAt - p.arrivalTime;
        totalWait   += wait;
        currentTime  = servedAt + 10; // each treatment takes 10 min

        if (p.severity == 1 && wait > 0) criticalDelays++;

        cout << left
             << setw(5)  << p.id
             << setw(16) << p.name
             << setw(15) << severityLabel(p.severity)
             << setw(14) << p.arrivalTime
             << setw(12) << servedAt
             << wait << " min\n";
    }
    printLine();
    cout << "  Total patients   : " << patients.size() << "\n";
    cout << "  Avg wait time    : " << fixed << setprecision(1)
         << (double)totalWait / patients.size() << " min\n";
    cout << "  Critical delays  : " << criticalDelays << " patient(s)\n";
    printSeparator();
    cout << "\n";
}

// ─────────────────────────────────────────────
//  APPROACH 2: PRIORITY QUEUE (MIN-HEAP)  ← FINAL CHOICE
// ─────────────────────────────────────────────
void simulatePriorityQueue(vector<Patient> patients) {
    printSeparator();
    cout << "  APPROACH 2: PRIORITY QUEUE / MIN-HEAP SIMULATION  [FINAL CHOICE]\n";
    printSeparator();
    cout << left
         << setw(5)  << "ID"
         << setw(16) << "Name"
         << setw(15) << "Severity"
         << setw(14) << "Arrival(min)"
         << setw(12) << "Served@"
         << "Wait(min)\n";
    printLine();

    // Min-heap (lower value = higher priority)
    priority_queue<Patient, vector<Patient>, greater<Patient>> pq;

    // Sort by arrival so we can add them in order
    sort(patients.begin(), patients.end(), [](const Patient& a, const Patient& b){
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime   = 0;
    int totalWait     = 0;
    int criticalDelays = 0;
    int idx = 0;
    int n   = patients.size();

    while (idx < n || !pq.empty()) {
        // Admit all patients who have arrived by currentTime
        while (idx < n && patients[idx].arrivalTime <= currentTime) {
            pq.push(patients[idx++]);
        }

        if (pq.empty()) {
            // Jump time to next patient arrival
            currentTime = patients[idx].arrivalTime;
            pq.push(patients[idx++]);
        }

        Patient p = pq.top(); pq.pop();
        int servedAt = max(currentTime, p.arrivalTime);
        int wait     = servedAt - p.arrivalTime;
        totalWait   += wait;
        currentTime  = servedAt + 10; // 10 min treatment

        if (p.severity == 1 && wait > 0) criticalDelays++;

        cout << left
             << setw(5)  << p.id
             << setw(16) << p.name
             << setw(15) << severityLabel(p.severity)
             << setw(14) << p.arrivalTime
             << setw(12) << servedAt
             << wait << " min\n";
    }
    printLine();
    cout << "  Total patients   : " << patients.size() << "\n";
    cout << "  Avg wait time    : " << fixed << setprecision(1)
         << (double)totalWait / patients.size() << " min\n";
    cout << "  Critical delays  : " << criticalDelays << " patient(s)\n";
    printSeparator();
    cout << "\n";
}

// ─────────────────────────────────────────────
//  INTERACTIVE MENU
// ─────────────────────────────────────────────
void interactiveMenu() {
    priority_queue<Patient, vector<Patient>, greater<Patient>> pq;
    int nextId      = 1;
    int currentTime = 0;

    printSeparator();
    cout << "  HOSPITAL EMERGENCY PATIENT HANDLING SYSTEM - INTERACTIVE MODE\n";
    printSeparator();

    int choice;
    do {
        cout << "\n  MENU:\n";
        cout << "  1. Add New Patient\n";
        cout << "  2. Treat Next Patient\n";
        cout << "  3. View Waiting Queue\n";
        cout << "  4. Update Patient Priority\n";
        cout << "  5. Exit Interactive Mode\n";
        cout << "  Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Patient p;
            p.id         = nextId++;
            p.arrivalTime = currentTime;
            p.isServed   = false;
            p.waitTime   = 0;
            cin.ignore();
            cout << "  Patient Name   : "; getline(cin, p.name);
            cout << "  Severity (1=Life-Critical, 2=High, 3=Medium, 4=Low): ";
            cin >> p.severity;
            while (p.severity < 1 || p.severity > 4) {
                cout << "  Invalid. Enter 1-4: "; cin >> p.severity;
            }
            pq.push(p);
            cout << "  Patient #" << p.id << " (" << p.name << ") added. Severity: "
                 << severityLabel(p.severity) << "\n";

        } else if (choice == 2) {
            if (pq.empty()) {
                cout << "  No patients waiting.\n";
            } else {
                Patient p = pq.top(); pq.pop();
                int wait  = currentTime - p.arrivalTime;
                currentTime += 10;
                cout << "\n  Treating: " << p.name
                     << " | Severity: " << severityLabel(p.severity)
                     << " | Wait: " << wait << " min\n";
                cout << "  Treatment started at T=" << currentTime - 10
                     << ", completed at T=" << currentTime << "\n";
            }

        } else if (choice == 3) {
            if (pq.empty()) {
                cout << "  Queue is empty.\n";
            } else {
                auto tmp = pq; // copy to iterate
                cout << "\n  --- Waiting Queue (ordered by priority) ---\n";
                cout << left << setw(5) << "ID" << setw(16) << "Name"
                     << setw(15) << "Severity" << "Arrival\n";
                printLine();
                while (!tmp.empty()) {
                    Patient p = tmp.top(); tmp.pop();
                    cout << left << setw(5) << p.id << setw(16) << p.name
                         << setw(15) << severityLabel(p.severity)
                         << "T=" << p.arrivalTime << "\n";
                }
            }

        } else if (choice == 4) {
            if (pq.empty()) { cout << "  Queue is empty.\n"; continue; }
            int tid, newSev;
            cout << "  Enter Patient ID to update: "; cin >> tid;
            cout << "  New severity (1-4): ";          cin >> newSev;
            // Rebuild queue with updated severity
            vector<Patient> tmp;
            bool found = false;
            while (!pq.empty()) {
                Patient p = pq.top(); pq.pop();
                if (p.id == tid) { p.severity = newSev; found = true; }
                tmp.push_back(p);
            }
            for (auto& p : tmp) pq.push(p);
            if (found) cout << "  Updated Patient #" << tid << " severity to "
                            << severityLabel(newSev) << "\n";
            else cout << "  Patient ID not found.\n";
        }
    } while (choice != 5);
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    cout << "\n";
    printSeparator();
    cout << "  HOSPITAL EMERGENCY PATIENT HANDLING SYSTEM\n";
    cout << "  Group 5 | DSA Project\n";
    cout << "  Roll No: U24ev035 U24ev029 U24ev039 U24ev043 U24ev046\n";
    printSeparator();
    cout << "\n";

    // ── Pre-loaded demo patients ──
    vector<Patient> patients = {
        {1,  "Ravi Sharma",    3,  0,  0, false},
        {2,  "Priya Mehta",    1,  2,  0, false},  // Life-critical arrives at T=2
        {3,  "Ankit Patel",    2,  5,  0, false},
        {4,  "Sunita Joshi",   4, 10,  0, false},
        {5,  "Deepak Verma",   1, 12,  0, false},  // Life-critical
        {6,  "Kavya Nair",     3, 15,  0, false},
        {7,  "Rahul Gupta",    2, 18,  0, false},
        {8,  "Neha Singh",     4, 20,  0, false},
        {9,  "Arjun Das",      1, 22,  0, false},  // Life-critical
        {10, "Meena Rao",      3, 25,  0, false},
    };

    cout << "  Demo dataset: 10 patients loaded.\n";
    cout << "  (Severities: 3x LIFE-CRITICAL, 2x HIGH, 3x MEDIUM, 2x LOW)\n\n";

    simulateFIFO(patients);
    simulatePriorityQueue(patients);

    cout << "  *** COMPARISON SUMMARY ***\n";
    printLine();
    cout << "  FIFO Queue:\n";
    cout << "   - Simple implementation, O(1) enqueue/dequeue\n";
    cout << "   - Life-critical patients may wait behind non-critical ones\n";
    cout << "   - NOT suitable for emergency wards\n\n";
    cout << "  Priority Queue (Min-Heap): [CHOSEN APPROACH]\n";
    cout << "   - O(log n) insert, O(log n) extract-min\n";
    cout << "   - Always serves most critical first\n";
    cout << "   - Tie-broken by arrival time (fairness)\n";
    cout << "   - Best response time for life-critical patients\n";
    printLine();

    cout << "\n  ─── Launching Interactive Mode ───\n";
    interactiveMenu();

    cout << "\n  Thank you! System exiting.\n\n";
    return 0;
}
