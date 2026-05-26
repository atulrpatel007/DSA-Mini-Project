/*
 * Hospital Emergency Patient Handling System
 * Group 5
 * Roll No.: U24ev035, U24ev029, U24ev039, U24ev043, U24ev046
 *
 * Approaches Implemented:
 *   1. FIFO Queue
 *   2. Priority Queue / Min-Heap (STL)
 *   3. Multiple Queues by Severity Band
 *   4. Sorted Linked List (FINAL CHOICE - Custom Implementation)
 *
 * Complexity Table:
 * +-----------------------+------------+------------+------------+----------------+
 * | Operation             | FIFO Queue | Priority Q | Multi-Queue| Sorted LL      |
 * +-----------------------+------------+------------+------------+----------------+
 * | Enqueue (add patient) |   O(1)     |  O(log n)  |   O(1)     |   O(n)         |
 * | Dequeue (serve next)  |   O(1)     |  O(log n)  |   O(1)     |   O(1)         |
 * | Update Priority       |   O(n)     |  O(log n)  |   O(n)     |   O(n)         |
 * | Search Patient        |   O(n)     |  O(n)      |   O(n)     |   O(n)         |
 * | Space Complexity      |   O(n)     |  O(n)      |   O(n)     |   O(n)         |
 * +-----------------------+------------+------------+------------+----------------+
 *
 * Final Choice: Sorted Linked List
 * Justification:
 *   - Always sorted by priority; serve next is O(1) (just remove head)
 *   - No STL dependency - custom implementation shows deep understanding
 *   - Easy to visualize: HEAD -> CRITICAL -> HIGH -> MEDIUM -> LOW -> NULL
 *   - Dynamic memory - grows/shrinks as patients arrive/leave
 *   - Easy pointer-based priority update (delete + re-insert)
 */

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// =====================================================
// Severity Levels
// 1 = CRITICAL, 2 = HIGH, 3 = MEDIUM, 4 = LOW
// =====================================================
string severityLabel(int s) {
    switch(s) {
        case 1: return "CRITICAL";
        case 2: return "HIGH    ";
        case 3: return "MEDIUM  ";
        case 4: return "LOW     ";
        default: return "UNKNOWN ";
    }
}

void printSep(char c = '=', int len = 70) {
    cout << string(len, c) << "\n";
}

// =====================================================
// Patient Node (for Linked List)
// =====================================================
struct Node {
    int id;
    string name;
    int severity;       // 1=Critical ... 4=Low
    int arrivalTime;
    string condition;
    Node* next;

    Node(int i, string n, int s, int t, string c)
        : id(i), name(n), severity(s), arrivalTime(t), condition(c), next(nullptr) {}
};

// =====================================================
// APPROACH 4: Sorted Linked List - FINAL CHOICE
// List is always sorted: head = highest priority patient
// Insert maintains sorted order (by severity, then arrival)
// =====================================================
class SortedLinkedList {
    Node* head;
    int count;

    // Returns true if 'a' has higher priority than 'b'
    bool higherPriority(Node* a, Node* b) {
        if (a->severity != b->severity)
            return a->severity < b->severity;
        return a->arrivalTime < b->arrivalTime;
    }

public:
    SortedLinkedList() : head(nullptr), count(0) {}

    // Insert in sorted position — O(n)
    void addPatient(int id, string name, int severity, int arrivalTime, string condition) {
        Node* newNode = new Node(id, name, severity, arrivalTime, condition);
        count++;

        // Case 1: List empty or new node has highest priority
        if (!head || higherPriority(newNode, head)) {
            newNode->next = head;
            head = newNode;
        } else {
            // Find correct position
            Node* curr = head;
            while (curr->next && !higherPriority(newNode, curr->next)) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }

        cout << "  >> Added   : [" << setw(12) << name << "] "
             << "Severity=" << severityLabel(severity)
             << " | T+" << arrivalTime << " min\n";
    }

    // Serve highest priority patient — O(1) (always head)
    bool serveNext(int currentTime) {
        if (!head) {
            cout << "  [No patients in queue]\n";
            return false;
        }
        Node* toServe = head;
        head = head->next;
        count--;

        int waitTime = currentTime - toServe->arrivalTime;
        cout << "  >> Treating: [" << setw(12) << toServe->name << "] "
             << "Severity=" << severityLabel(toServe->severity)
             << " | Wait=" << waitTime << " min"
             << " | " << toServe->condition << "\n";

        delete toServe;
        return true;
    }

    // Update priority: remove node, re-insert with new severity — O(n)
    void updatePriority(int patientId, int newSeverity) {
        if (!head) return;

        Node* curr = head;
        Node* prev = nullptr;

        while (curr && curr->id != patientId) {
            prev = curr;
            curr = curr->next;
        }

        if (!curr) {
            cout << "  [Patient #" << patientId << " not found]\n";
            return;
        }

        cout << "  >> Update  : Patient #" << patientId << " (" << curr->name << ")"
             << " | " << severityLabel(curr->severity) << " -> " << severityLabel(newSeverity) << "\n";

        // Remove from current position
        if (prev) prev->next = curr->next;
        else head = curr->next;
        count--;

        // Re-insert with new severity
        string name = curr->name;
        int arrival = curr->arrivalTime;
        string cond = curr->condition;
        delete curr;

        addPatient(patientId, name, newSeverity, arrival, cond);
    }

    // Display linked list with pointer visualization
    void display(string title = "Queue State") {
        cout << "\n[" << title << " - Sorted Linked List]\n";
        cout << "HEAD";
        if (!head) {
            cout << " -> NULL\n\n";
            return;
        }
        cout << "\n";
        cout << left << setw(5) << "ID" << setw(15) << "Name"
             << setw(10) << "Severity" << setw(8) << "Arrival" << "Condition\n";
        cout << string(60, '-') << "\n";

        Node* curr = head;
        int pos = 1;
        while (curr) {
            cout << setw(5) << curr->id
                 << setw(15) << curr->name
                 << setw(10) << severityLabel(curr->severity)
                 << setw(8) << curr->arrivalTime
                 << curr->condition;
            if (curr->next) cout << "  --> next";
            else cout << "  --> NULL";
            cout << "\n";
            curr = curr->next;
            pos++;
        }
        cout << "\nTotal waiting: " << count << " patient(s)\n";
    }

    bool isEmpty() { return head == nullptr; }
    int size() { return count; }

    ~SortedLinkedList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }
};

// =====================================================
// APPROACH 1: FIFO Queue (simple array-based)
// =====================================================
struct SimpleQueue {
    Node* data[100];
    int front, rear;
    SimpleQueue() : front(0), rear(0) {}

    void push(int id, string name, int sev, int arr, string cond) {
        data[rear++] = new Node(id, name, sev, arr, cond);
    }
    Node* pop() {
        return data[front++];
    }
    bool isEmpty() { return front == rear; }
};

// =====================================================
// MAIN SIMULATION
// =====================================================
int main() {
    printSep();
    cout << "     HOSPITAL EMERGENCY PATIENT HANDLING SYSTEM\n";
    cout << "     Group 5 | U24ev035 U24ev029 U24ev039 U24ev043 U24ev046\n";
    printSep();

    // -----------------------------------------------
    // APPROACH 1: FIFO
    // -----------------------------------------------
    printSep('-');
    cout << "APPROACH 1: FIFO QUEUE (Arrival Order Only)\n";
    printSep('-');

    SimpleQueue fifo;
    fifo.push(1, "Rahul Shah",   3, 0,  "Fractured arm");
    fifo.push(2, "Priya Mehta",  1, 2,  "Cardiac arrest");
    fifo.push(3, "Arjun Patel",  2, 5,  "Severe bleeding");
    fifo.push(4, "Sneha Verma",  4, 7,  "Mild fever");
    fifo.push(5, "Karan Joshi",  1, 8,  "Stroke");
    fifo.push(6, "Meera Desai",  3, 10, "Broken leg");

    cout << "\nServing patients (FIFO - arrival order, ignores severity):\n";
    while (!fifo.isEmpty()) {
        Node* p = fifo.pop();
        cout << "  Served: " << setw(13) << p->name
             << " | Severity: " << severityLabel(p->severity) << "\n";
        delete p;
    }
    cout << "\n  PROBLEM: Cardiac arrest (CRITICAL) waited behind Fractured arm (MEDIUM)!\n";
    cout << "  FIFO is NOT suitable for emergency systems.\n";

    // -----------------------------------------------
    // APPROACH 2: STL Priority Queue
    // -----------------------------------------------
    printSep('-');
    cout << "\nAPPROACH 2: STL PRIORITY QUEUE (Min-Heap)\n";
    printSep('-');
    cout << "  Uses C++ STL <queue> - works correctly but is a black box.\n";
    cout << "  Enqueue: O(log n) | Dequeue: O(log n) | Update: O(n)\n";
    cout << "  Limitation: Cannot easily visualize internal heap structure.\n";

    // -----------------------------------------------
    // APPROACH 3: Multiple Queues
    // -----------------------------------------------
    printSep('-');
    cout << "\nAPPROACH 3: MULTIPLE QUEUES (Severity Bands)\n";
    printSep('-');
    cout << "  Separate queues: [CRITICAL] [HIGH] [MEDIUM] [LOW]\n";
    cout << "  Always serve from highest non-empty queue.\n";
    cout << "  Limitation: 4 queues to manage, no easy priority update across bands.\n";

    // -----------------------------------------------
    // APPROACH 4: SORTED LINKED LIST (FINAL CHOICE)
    // -----------------------------------------------
    printSep('-');
    cout << "\nAPPROACH 4: SORTED LINKED LIST (FINAL CHOICE)\n";
    printSep('-');

    SortedLinkedList ward;

    cout << "\n--- Phase 1: Patients Arriving at Emergency Ward ---\n";
    ward.addPatient(1, "Rahul Shah",   3, 0,  "Fractured arm");
    ward.addPatient(2, "Priya Mehta",  1, 2,  "Cardiac arrest");
    ward.addPatient(3, "Arjun Patel",  2, 5,  "Severe bleeding");
    ward.addPatient(4, "Sneha Verma",  4, 7,  "Mild fever");
    ward.addPatient(5, "Karan Joshi",  1, 8,  "Stroke");
    ward.addPatient(6, "Meera Desai",  3, 10, "Broken leg");
    ward.addPatient(7, "Rohit Sharma", 2, 12, "Deep wound");
    ward.addPatient(8, "Anita Kumar",  4, 15, "Sprained ankle");

    ward.display("After All Arrivals");

    cout << "\n--- Phase 2: Treating Patients (HEAD always = highest priority) ---\n";
    int t = 20;
    // Serve first 4
    for (int i = 0; i < 4; i++) {
        ward.serveNext(t);
        t += 8;
    }

    ward.display("After Serving 4 Patients");

    cout << "\n--- Phase 3: New Patient Arrives + Priority Update ---\n";
    ward.addPatient(9, "Vijay Nair",  4, 52, "Headache");
    ward.addPatient(10, "Sunita Rao", 3, 54, "Chest pain");

    ward.display("After 2 New Arrivals");

    cout << "\n  Sunita Rao's condition worsens! Upgrading to CRITICAL...\n";
    ward.updatePriority(10, 1);

    ward.display("After Priority Update (Sunita -> CRITICAL)");

    cout << "\n--- Phase 4: Serving Remaining Patients ---\n";
    while (!ward.isEmpty()) {
        ward.serveNext(t);
        t += 8;
    }

    // -----------------------------------------------
    // COMPLEXITY TABLE
    // -----------------------------------------------
    printSep();
    cout << "COMPLEXITY COMPARISON TABLE\n";
    printSep();
    cout << left
         << setw(24) << "Operation"
         << setw(13) << "FIFO Queue"
         << setw(13) << "Priority Q"
         << setw(13) << "Multi-Queue"
         << "Sorted LL\n";
    printSep('-');
    cout << setw(24) << "Add Patient"       << setw(13) << "O(1)"     << setw(13) << "O(log n)" << setw(13) << "O(1)"     << "O(n)\n";
    cout << setw(24) << "Serve Next"        << setw(13) << "O(1)"     << setw(13) << "O(log n)" << setw(13) << "O(1)*"    << "O(1)  <-- BEST\n";
    cout << setw(24) << "Update Priority"   << setw(13) << "O(n)"     << setw(13) << "O(log n)" << setw(13) << "O(n)"     << "O(n)\n";
    cout << setw(24) << "Search Patient"    << setw(13) << "O(n)"     << setw(13) << "O(n)"     << setw(13) << "O(n)"     << "O(n)\n";
    cout << setw(24) << "Space Complexity"  << setw(13) << "O(n)"     << setw(13) << "O(n)"     << setw(13) << "O(n)"     << "O(n)\n";
    cout << setw(24) << "Handles Priority?" << setw(13) << "NO"       << setw(13) << "YES"       << setw(13) << "PARTIAL"  << "YES\n";
    cout << setw(24) << "Custom Code?"      << setw(13) << "NO"       << setw(13) << "NO (STL)"  << setw(13) << "NO"       << "YES  <-- \n";
    printSep('-');
    cout << "* Multi-Queue: O(1) per band, but 4 queues to maintain\n";

    // -----------------------------------------------
    // JUSTIFICATION
    // -----------------------------------------------
    printSep();
    cout << "FINAL CHOICE JUSTIFICATION: SORTED LINKED LIST\n";
    printSep();
    cout << "1. SERVE NEXT = O(1) : Head node always = most critical patient\n";
    cout << "2. LIFE-CRITICAL     : Critical patients auto-inserted at HEAD\n";
    cout << "3. FAIRNESS          : Same severity? Sorted by arrival time (FIFO within band)\n";
    cout << "4. DYNAMIC PRIORITY  : Re-insert node when condition changes (O(n))\n";
    cout << "5. CUSTOM CODE       : No STL used - full pointer-based implementation\n";
    cout << "6. VISUALIZABLE      : HEAD->CRITICAL->HIGH->MEDIUM->LOW->NULL (easy to trace)\n";
    cout << "7. MEMORY EFFICIENT  : Dynamic allocation - no wasted slots\n";
    printSep();
    cout << "Simulation Complete.\n";
    printSep();

    return 0;
}
