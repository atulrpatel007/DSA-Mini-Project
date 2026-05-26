//
// Created by atulr on 26-05-2026.
//
#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

// ================= PATIENT =================
struct Patient {
    int id;
    string name;
    int severity;
    time_t arrival;
    string condition;
};

// ================= COMPARATOR =================
struct Compare {
    bool operator()(const Patient &a, const Patient &b) {
        if (a.severity == b.severity)
            return a.arrival > b.arrival;
        return a.severity > b.severity;
    }
};

// ================= DOCTOR =================
struct Doctor {
    int id;
    bool busy;
    Patient current;
};

// ================= SYSTEM =================
class EmergencySystem {
    priority_queue<Patient, vector<Patient>, Compare> pq;
    vector<Patient> storage; // for update/delete/display
    static const int MAX_DOCTORS = 3;
    Doctor doctors[MAX_DOCTORS];
    int idCounter;

public:
    EmergencySystem() {
        idCounter = 1;
        for (int i = 0; i < MAX_DOCTORS; i++) {
            doctors[i].id = i + 1;
            doctors[i].busy = false;
        }
    }

    // ================= REBUILD HEAP =================
    void rebuildHeap() {
        while (!pq.empty()) pq.pop();
        for (auto &p : storage)
            pq.push(p);
    }

    // ================= ADD =================
    void addPatient() {
        Patient p;
        p.id = idCounter++;

        cout << "\nEnter Name: ";
        cin >> ws;
        getline(cin, p.name);

        cout << "Severity (1-CRITICAL,2-HIGH,3-MEDIUM,4-LOW): ";
        cin >> p.severity;

        cout << "Condition: ";
        cin >> ws;
        getline(cin, p.condition);

        p.arrival = time(0);

        storage.push_back(p);
        pq.push(p);

        cout << "[ADDED] ID: " << p.id << "\n";
    }

    // ================= ASSIGN =================
    void assignDoctors() {
        for (int i = 0; i < MAX_DOCTORS; i++) {
            if (!doctors[i].busy && !pq.empty()) {

                Patient p = pq.top();
                pq.pop();

                doctors[i].current = p;
                doctors[i].busy = true;

                // remove from storage
                for (auto it = storage.begin(); it != storage.end(); it++) {
                    if (it->id == p.id) {
                        storage.erase(it);
                        break;
                    }
                }

                cout << "Doctor " << doctors[i].id
                     << " treating " << p.name << "\n";
            }
        }
    }

    // ================= COMPLETE =================
    void completeTreatment() {
        int id;
        cout << "Doctor ID: ";
        cin >> id;

        if (id < 1 || id > MAX_DOCTORS) {
            cout << "Invalid\n";
            return;
        }

        Doctor &d = doctors[id - 1];

        if (!d.busy) {
            cout << "Already free\n";
            return;
        }

        cout << d.current.name << " treated\n";
        d.busy = false;
    }

    // ================= DISPLAY =================
    void displayQueue() {
        if (storage.empty()) {
            cout << "No waiting patients\n";
            return;
        }

        cout << "\nWAITING QUEUE:\n";
        for (auto &p : storage) {
            cout << p.id << " | " << p.name
                 << " | Severity: " << p.severity << "\n";
        }
    }

    // ================= DOCTORS =================
    void displayDoctors() {
        cout << "\nDOCTORS:\n";
        for (int i = 0; i < MAX_DOCTORS; i++) {
            cout << "Doctor " << doctors[i].id << ": ";
            if (doctors[i].busy)
                cout << "BUSY (" << doctors[i].current.name << ")\n";
            else
                cout << "FREE\n";
        }
    }

    // ================= UPDATE =================
    void updatePatient() {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;

        for (auto &p : storage) {
            if (p.id == id) {

                cout << "New Severity: ";
                cin >> p.severity;

                cout << "New Condition: ";
                cin >> ws;
                getline(cin, p.condition);

                p.arrival = time(0);
                rebuildHeap();

                cout << "Updated\n";
                return;
            }
        }

        cout << "Not found (maybe under treatment)\n";
    }

    // ================= DELETE =================
    void deletePatient() {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;

        for (auto it = storage.begin(); it != storage.end(); it++) {
            if (it->id == id) {
                cout << "Deleted " << it->name << "\n";
                storage.erase(it);
                rebuildHeap();
                return;
            }
        }

        cout << "Not found\n";
    }
};

// ================= MENU =================
void menu() {
    cout << "\n===== HOSPITAL SYSTEM (HEAP) =====\n";
    cout << "1. Add Patient\n";
    cout << "2. Assign Doctors\n";
    cout << "3. Complete Treatment\n";
    cout << "4. Show Queue\n";
    cout << "5. Show Doctors\n";
    cout << "6. Update Patient\n";
    cout << "7. Delete Patient\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

// ================= MAIN =================
int main() {
    EmergencySystem system;
    int ch;

    do {
        menu();
        cin >> ch;

        switch (ch) {
            case 1: system.addPatient(); break;
            case 2: system.assignDoctors(); break;
            case 3: system.completeTreatment(); break;
            case 4: system.displayQueue(); break;
            case 5: system.displayDoctors(); break;
            case 6: system.updatePatient(); break;
            case 7: system.deletePatient(); break;
            case 0: cout << "Exit\n"; break;
            default: cout << "Invalid\n";
        }

    } while (ch != 0);

    return 0;
}