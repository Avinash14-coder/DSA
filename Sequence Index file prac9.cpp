#include<iostream>
#include<fstream>
#include<string>
#include<cstring>
#include<limits>
using namespace std;
struct Employee{
    int id;
    char name[20];
    char designation[20];
    double salary;
};

struct IndexRecord{
    int id;
    streampos position;
};

class EmployeeSystem{
    string datafile="employee.dat";
    string indexfile="index.dat";

public:
  void addEmployee(){
        Employee emp;

        cout<<"Enter Employee ID: ";
        cin>>emp.id;

        if(searchIndex(emp.id)!=streampos(-1)){
            cout<<"Employee with this ID already exists."<<endl;
            return;  }
       cout<<"Enter Employee Name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.getline(emp.name,20);

        cout<<"Enter Employee Designation: ";
        cin.getline(emp.designation,20);

        cout<<"Enter Employee Salary: ";
        cin>>emp.salary;

        ofstream outData(datafile, ios::binary | ios::ate);
        streampos pos = outData.tellp();
        outData.write((char*)&emp, sizeof(emp));
        outData.close();

        ofstream outIndex(indexfile, ios::binary | ios::app);
        IndexRecord idx;
        idx.id = emp.id;
        idx.position = pos;
        outIndex.write((char*)&idx, sizeof(idx));
        outIndex.close();

        cout<<"Employee added successfully."<<endl;
    }

    streampos searchIndex(int id){
        ifstream inIndex(indexfile, ios::binary);
        IndexRecord idx;

        while(inIndex.read((char*)&idx, sizeof(idx))){
            if(idx.id == id){
                inIndex.close();
                return idx.position;
            }
        }

        inIndex.close();
        return streampos(-1);
    }

    void displayEmployee(){
        int id;
        cout<<"Enter Employee ID to display: ";
        cin>>id;

        streampos pos = searchIndex(id);

        if(pos == streampos(-1)){
            cout<<"Employee not found."<<endl;
            return;
        }

        ifstream inData(datafile, ios::binary);
        inData.seekg(pos);

        Employee emp;
        inData.read((char*)&emp, sizeof(emp));
        inData.close();

        cout<<"Employee ID: "<<emp.id<<endl;
        cout<<"Employee Name: "<<emp.name<<endl;
        cout<<"Employee Designation: "<<emp.designation<<endl;
        cout<<"Employee Salary: "<<emp.salary<<endl;
    }

    void deleteEmployee(){
        int id;
        cout<<"Enter Employee ID to delete: ";
        cin>>id;

        ifstream inData(datafile, ios::binary);
        ofstream tempData("temp.dat", ios::binary);

        Employee emp;
        bool found = false;

        while(inData.read((char*)&emp, sizeof(emp))){
            if(emp.id == id){
                found = true;
                continue;
            }
            tempData.write((char*)&emp, sizeof(emp));
        }

        inData.close();
        tempData.close();

        if(!found){
            remove("temp.dat");
            cout<<"Employee not found."<<endl;
            return;
        }

        remove(datafile.c_str());
        rename("temp.dat", datafile.c_str());

        rebuildIndex();

        cout<<"Employee deleted successfully."<<endl;
    }

    void rebuildIndex(){
        ifstream inData(datafile, ios::binary);
        ofstream outIndex(indexfile, ios::binary);

        Employee emp;
        streampos pos;

        while(true){
            pos = inData.tellg();

            if(!inData.read((char*)&emp, sizeof(emp)))
                break;

            IndexRecord idx;
            idx.id = emp.id;
            idx.position = pos;

            outIndex.write((char*)&idx, sizeof(idx));
        }

        inData.close();
        outIndex.close();
    }
};

int main(){
    EmployeeSystem system;
    int choice;

    do{
        cout<<"1. Add Employee"<<endl;
        cout<<"2. Display Employee"<<endl;
        cout<<"3. Delete Employee"<<endl;
        cout<<"4. Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                system.addEmployee();
                break;
            case 2:
                system.displayEmployee();
                break;
            case 3:
                system.deleteEmployee();
                break;
            case 4:
                cout<<"Exiting..."<<endl;
                break;
            default:
                cout<<"Invalid choice. Please try again."<<endl;
        }

    }while(choice!=4);

    return 0;
}
