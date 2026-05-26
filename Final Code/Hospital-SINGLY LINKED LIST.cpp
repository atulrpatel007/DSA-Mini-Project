//
// Created by atulr on 26-05-2026.
//
#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
using namespace std;

// ================= SEVERITY =================
#define CRITICAL 1
#define HIGH 2
#define MEDIUM 3
#define LOW 4

string severityStr(int s) {
    switch (s) {
        case 1: return "CRITICAL";
        case 2: return "HIGH";
        case 3: return "MEDIUM";
        case 4: return "LOW";
        default: return "UNKNOWN";
    }
}

// ================= PATIENT =================
struct Patient {
    int id;
    string name;
    int severity;
    time_t arrival;
    string condition;
};

// ================= NODE =================
struct Node {
    Patient data;
    Node* next;
    Node(Patient p) : data(p), next(nullptr) {}
};

// ================= DOCTOR =================
struct Doctor {
    int id;
    bool busy;
    Patient currentPatient;
};

// ================= SYSTEM =================
class EmergencySystem {
    Node* head;
    int idCounter;

    static const int MAX_DOCTORS = 3;
    Doctor doctors[MAX_DOCTORS];

    bool higherPriority(Patient a, Patient b) {
        if (a.severity != b.severity)
            return a.severity < b.severity;
        return a.arrival < b.arrival;
    }

public:
    EmergencySystem() {
        head = nullptr;
        idCounter = 1;

        for (int i = 0; i < MAX_DOCTORS; i++) {
            doctors[i].id = i + 1;
            doctors[i].busy = false;
        }
    }

    // ================= ADD =================
    void addPatient() {
        Patient p;
        p.id = idCounter++;

        cout << "\nEnter Name: ";
        cin >> ws;
        getline(cin, p.name);

        cout << "Severity (1-CRITICAL, 2-HIGH, 3-MEDIUM, 4-LOW): ";
        cin >> p.severity;

        cout << "Condition: ";
        cin >> ws;
        getline(cin, p.condition);

        p.arrival = time(0);

        Node* newNode = new Node(p);

        if (!head || higherPriority(p, head->data)) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next && !higherPriority(p, temp->next->data))
                temp = temp->next;

            newNode->next = temp->next;
            temp->next = newNode;
        }

        cout << "[ADDED] ID: " << p.id << "\n";
    }

    // ================= ASSIGN =================
    void assignDoctors() {
        for (int i = 0; i < MAX_DOCTORS; i++) {
            if (!doctors[i].busy && head) {
                Node* temp = head;
                head = head->next;

                doctors[i].currentPatient = temp->data;
                doctors[i].busy = true;

                cout << "Doctor " << doctors[i].id
                     << " treating " << temp->data.name
                     << " (" << severityStr(temp->data.severity) << ")\n";

                delete temp;
            }
        }
    }

    // ================= COMPLETE =================
    void completeTreatment() {
        int id;
        cout << "Enter Doctor ID: ";
        cin >> id;

        if (id < 1 || id > MAX_DOCTORS) {
            cout << "Invalid\n";
            return;
        }

        Doctor &d = doctors[id - 1];

        if (!d.busy) {
            cout << "Doctor already free\n";
            return;
        }

        cout << "Patient " << d.currentPatient.name << " treated\n";
        d.busy = false;
    }

    // ================= DISPLAY QUEUE =================
    void displayQueue() {
        if (!head) {
            cout << "\n[QUEUE EMPTY]\n";
            return;
        }

        cout << "\nPATIENT QUEUE (PRIORITY ORDER)\n";
        cout << "---------------------------------------------\n";

        Node* temp = head;
        while (temp) {
            cout << setw(3) << temp->data.id << " | "
                 << setw(15) << temp->data.name << " | "
                 << setw(8) << severityStr(temp->data.severity) << " | "
                 << temp->data.condition << "\n";
            temp = temp->next;
        }

        cout << "---------------------------------------------\n";
    }

    // ================= DISPLAY DOCTORS =================
    void displayDoctors() {
        cout << "\nDOCTORS:\n";
        for (int i = 0; i < MAX_DOCTORS; i++) {
            cout << "Doctor " << doctors[i].id << ": ";
            if (doctors[i].busy)
                cout << "BUSY (" << doctors[i].currentPatient.name << ")\n";
            else
                cout << "FREE\n";
        }
    }

    // ================= UPDATE =================
    void updatePatient() {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;

        Node* temp = head;
        Node* prev = nullptr;

        while (temp && temp->data.id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (!temp) {
            cout << "Not found in waiting queue\n";
            return;
        }

        int sev;
        cout << "New Severity: ";
        cin >> sev;

        string cond;
        cout << "New Condition: ";
        cin >> ws;
        getline(cin, cond);

        Patient p = temp->data;

        if (prev) prev->next = temp->next;
        else head = temp->next;

        delete temp;

        p.severity = sev;
        p.condition = cond;
        p.arrival = time(0);

        Node* newNode = new Node(p);

        if (!head || higherPriority(p, head->data)) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* t = head;
            while (t->next && !higherPriority(p, t->next->data))
                t = t->next;

            newNode->next = t->next;
            t->next = newNode;
        }

        cout << "Updated\n";
    }

    // ================= DELETE =================
    void deletePatient() {
        int id;
        cout << "Enter Patient ID: ";
        cin >> id;

        Node* temp = head;
        Node* prev = nullptr;

        while (temp && temp->data.id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (!temp) {
            cout << "Not found\n";
            return;
        }

        if (prev) prev->next = temp->next;
        else head = temp->next;

        cout << "Deleted " << temp->data.name << "\n";
        delete temp;
    }
};

// ================= MENU =================
void menu() {
    cout << "\n===== HOSPITAL SYSTEM =====\n";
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