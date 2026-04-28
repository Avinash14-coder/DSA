#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string branch;
    float cgpa;
};

class StudentERP {
    int size;
    list<Student>* table;

    int hashFunction(int rollNo) {
        return rollNo % size;
    }

public:
    StudentERP(int s) {
        size = s;
        table = new list<Student>[size];
    }

    void insert() {
        Student s;
        cout << "Enter Roll No: "; cin >> s.rollNo;
        cout << "Enter Name: "; cin >> s.name;
        cout << "Enter Branch: "; cin >> s.branch;
        cout << "Enter CGPA: "; cin >> s.cgpa;

        int idx = hashFunction(s.rollNo);
        for (auto& st : table[idx]) {
            if (st.rollNo == s.rollNo) {
                cout << "Student with this Roll No already exists!\n";
                return;
            }
        }
        table[idx].push_back(s);
        cout << "Student inserted at index " << idx << endl;
    }

    void search() {
        int roll;
        cout << "Enter Roll No to search: "; cin >> roll;
        int idx = hashFunction(roll);

        for (auto& s : table[idx]) {
            if (s.rollNo == roll) {
                cout << "\n--- Student Found ---\n";
                cout << "Roll No : " << s.rollNo << endl;
                cout << "Name    : " << s.name << endl;
                cout << "Branch  : " << s.branch << endl;
                cout << "CGPA    : " << s.cgpa << endl;
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void deleteStudent() {
        int roll;
        cout << "Enter Roll No to delete: "; cin >> roll;
        int idx = hashFunction(roll);

        for (auto it = table[idx].begin(); it != table[idx].end(); it++) {
            if (it->rollNo == roll) {
                table[idx].erase(it);
                cout << "Student deleted successfully!\n";
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void update() {
        int roll;
        cout << "Enter Roll No to update: "; cin >> roll;
        int idx = hashFunction(roll);

        for (auto& s : table[idx]) {
            if (s.rollNo == roll) {
                cout << "Enter new Name: "; cin >> s.name;
                cout << "Enter new Branch: "; cin >> s.branch;
                cout << "Enter new CGPA: "; cin >> s.cgpa;
                cout << "Record updated!\n";
                return;
            }
        }
        cout << "Student not found!\n";
    }

    void display() {
        cout << "\n====== All Student Records ======\n";
        bool empty = true;
        for (int i = 0; i < size; i++) {
            for (auto& s : table[i]) {
                cout << "Index " << i << " | Roll: " << s.rollNo
                     << " | Name: " << s.name
                     << " | Branch: " << s.branch
                     << " | CGPA: " << s.cgpa << endl;
                empty = false;
            }
        }
        if (empty) cout << "No records found.\n";
    }
};

int main() {
    StudentERP erp(10);
    int choice;

    do {
        cout << "\n====== Student ERP ======\n";
        cout << "1. Add Student\n";
        cout << "2. Search Student\n";
        cout << "3. Delete Student\n";
        cout << "4. Update Student\n";
        cout << "5. Display All\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: erp.insert(); break;
            case 2: erp.search(); break;
            case 3: erp.deleteStudent(); break;
            case 4: erp.update(); break;
            case 5: erp.display(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}