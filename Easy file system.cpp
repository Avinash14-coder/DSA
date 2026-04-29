#include<iostream>
#include<fstream>
using namespace std;

struct emp{
    int roll;
    char post[100];
    char name[100];
    int salary;

};

class empsystem{
     string file="emp1.dat";
    public: 

    void add(){
        emp e;
         cout<<"Enter Roll No";
        cin>>e.roll;
        if(search(e.roll)){
            cout<<"ID already exists\n";
            return;
        }
        cout<<"Enter Name : "; cin>>e.name;
        cout<<"Enter post : "; cin>>e.post;
        cout<<"Enter salary : "; cin>>e.salary;
        ofstream f(file , ios::binary | ios::app);
        f.write((char*)&e,sizeof(e));
        f.close();
    }


    bool search(int roll){
        emp e;
        
        ifstream f(file,ios::binary);
        while(f.read((char*)&e,sizeof(e))){
            if(e.roll==roll){
                
                f.close();
                return true;
                
            }
        }
        f.close();
        return false;
    }

    void display(){
         emp e;
         ifstream f(file,ios::binary);
         while(f.read((char*)&e,sizeof(e))){
            cout<<"Name "<<e.name;
            cout<<"Salary "<<e.salary;
         }
         f.close();

    }


};
int main(){
    empsystem obj;
    int choice ;
    do {
        cout<<"\n1.add\n2.search\n3.display\n0.Exit;";
        cin>>choice;
        switch (choice)
        {
        case 1 :  obj.add();
            break;
        case 2 : 
        int r;
        cout<<"Enter roll ";
        cin>>r;
        obj.search(r);
        break;
        case 3 : obj.display();
        break;
        case 4 : choice=0;
        break;
        }
    }while (choice !=0);
    
}
