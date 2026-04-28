#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int id;
    string name;
    int priority;
    string ward;
};

struct Bed {
    bool isOccupied;
    Patient patient;
};

struct Ward {
    string name;
    
    Bed* beds;
    int totalBeds;
    int occupiedCount;
};

class PriorityQueue {
    Patient heap[100];
    int size;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[parent].priority > heap[i].priority) {
                swap(heap[parent], heap[i]);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int largest = i;
            int left  = 2 * i + 1;
            int right = 2 * i + 2;
            if (left  < size && heap[left].priority  < heap[largest].priority) largest = left;
            if (right < size && heap[right].priority < heap[largest].priority) largest = right;
            if (largest != i) {
                swap(heap[i], heap[largest]);
                i = largest;
            } else break;
        }
    }

public:
    PriorityQueue() { size = 0; }

    void insert(Patient p) {
        heap[size] = p;
        heapifyUp(size);
        size++;
    }

    Patient removeTop() {
        Patient top = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return top;
    }

    bool isEmpty() { return size == 0; }

    Patient peekTop() { return heap[0]; }

    void display() {
        if (isEmpty()) { cout << "  Queue is empty.\n"; return; }
        for (int i = 0; i < size; i++) {
            cout << "  " << i+1 << ". " << heap[i].name
                 << " | Priority: " << heap[i].priority
                 << " | Ward: " << heap[i].ward << endl;
        }
    }

    int getSize() { return size; }
};

class Hospital {
    Ward wards[3];
    PriorityQueue waitingQueue;
    int patientCount;
    int numWards;

    int findWard(string name) {
        for (int i = 0; i < numWards; i++)
            if (wards[i].name == name) return i;
        return -1;
    }

    void tryAutoAllocate(int wardIdx) {
        Ward& w = wards[wardIdx];
        if (waitingQueue.isEmpty()) return;

        for (int i = 0; i < waitingQueue.getSize(); i++) {
            Patient top = waitingQueue.peekTop();
            if (top.ward == w.name) {
                for (int j = 0; j < w.totalBeds; j++) {
                    if (!w.beds[j].isOccupied) {
                        waitingQueue.removeTop();
                        w.beds[j].isOccupied = true;
                        w.beds[j].patient = top;
                        w.occupiedCount++;
                        cout << "\n  [AUTO] Bed " << j+1 << " in " << w.name
                             << " allocated to waiting patient: " << top.name
                             << " (Priority " << top.priority << ")\n";
                        return;
                    }
                }
                return;
            }
        }
    }

public:
    Hospital() { patientCount = 0; numWards = 3; }

    void setupWards() {
        string wardNames[3] = {"ICU", "General", "Pediatric"};
        cout << "\n====== Ward Setup ======\n";
        for (int i = 0; i < numWards; i++) {
            int beds;
            cout << "Enter number of beds for " << wardNames[i] << ": ";
            cin >> beds;
            wards[i].name = wardNames[i];
            wards[i].totalBeds = beds;
            wards[i].occupiedCount = 0;
            wards[i].beds = new Bed[beds];
            for (int j = 0; j < beds; j++)
                wards[i].beds[j].isOccupied = false;
        }
        cout << "Wards configured successfully!\n";
    }

    void addPatient() {
        Patient p;
        p.id = ++patientCount;

        cout << "\nEnter Name: "; cin >> p.name;
        cout << "Priority (1=Critical, 2=Serious, 3=Stable): "; cin >> p.priority;

        cout << "Select Ward:\n";
        for (int i = 0; i < numWards; i++)
            cout << "  " << i+1 << ". " << wards[i].name << endl;
        int choice;
        cout << "Choice: "; cin >> choice;
        if (choice < 1 || choice > numWards) { cout << "Invalid choice!\n"; return; }
        p.ward = wards[choice - 1].name;

        int idx = findWard(p.ward);
        Ward& w = wards[idx];

        if (w.occupiedCount < w.totalBeds) {
            for (int j = 0; j < w.totalBeds; j++) {
                if (!w.beds[j].isOccupied) {
                    w.beds[j].isOccupied = true;
                    w.beds[j].patient = p;
                    w.occupiedCount++;
                    cout << "Bed " << j+1 << " in " << p.ward
                         << " allocated to " << p.name << " directly.\n";
                    return;
                }
            }
        }

        waitingQueue.insert(p);
        cout << "No free beds in " << p.ward << ". "
             << p.name << " added to waiting queue.\n";
    }

    void dischargePatient() {
        string name;
        cout << "\nEnter patient name to discharge: "; cin >> name;

        for (int i = 0; i < numWards; i++) {
            for (int j = 0; j < wards[i].totalBeds; j++) {
                if (wards[i].beds[j].isOccupied &&
                    wards[i].beds[j].patient.name == name) {

                    wards[i].beds[j].isOccupied = false;
                    wards[i].occupiedCount--;
                    cout << name << " discharged from "
                         << wards[i].name << " bed " << j+1 << ".\n";

                    tryAutoAllocate(i);
                    return;
                }
            }
        }
        cout << "Patient not found.\n";
    }

    void displayWards() {
        cout << "\n====== Ward Status ======\n";
        for (int i = 0; i < numWards; i++) {
            cout << "\nWard: " << wards[i].name
                 << " (" << wards[i].occupiedCount << "/"
                 << wards[i].totalBeds << " occupied)\n";
            for (int j = 0; j < wards[i].totalBeds; j++) {
                cout << "  Bed " << j+1 << ": ";
                if (wards[i].beds[j].isOccupied)
                    cout << wards[i].beds[j].patient.name
                         << " (Priority " << wards[i].beds[j].patient.priority << ")";
                else
                    cout << "Empty";
                cout << endl;
            }
        }
    }

    void displayQueue() {
        cout << "\n====== Waiting Queue ======\n";
        waitingQueue.display();
    }
};

int main() {
    Hospital hospital;
    hospital.setupWards();

    int choice;
    do {
        cout << "\n====== Hospital Bed Management ======\n";
        cout << "1. Add Patient\n";
        cout << "2. Discharge Patient\n";
        cout << "3. Display Ward Status\n";
        cout << "4. Display Waiting Queue\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: hospital.addPatient(); break;
            case 2: hospital.dischargePatient(); break;
            case 3: hospital.displayWards(); break;
            case 4: hospital.displayQueue(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 0);

    return 0;
}