#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;
struct student{
    int roll;
    char name[50];
    int age;
};
void addStudent(){
    student s;
    cout<<"Enter Student Roll No. - ";
    cin>>s.roll;
    cout<<"Enter Student Name - ";
    cin.ignore();
    cin.getline(s.name,50);
    cout<<"Enter Student Age - ";
    cin>>s.age;

    ofstream out("student.data", ios::binary | ios::app);
    out.write((char*)&s,sizeof(s));
    out.close();
    cout<<"Student data added successfully\n";
}
void displayAll(){
    ifstream in("student.data", ios::binary);
    student s;
    cout<<"All Student:\n";
    while(in.read((char*)&s,sizeof(s))){
        cout<<"Name - "<<s.name<<", Roll no. - "<<s.roll<<", Age - "<<s.age<<endl;
    }
    in.close();
}
void searchStudent(){
    int roll;
    cout<<"Enter te roll number of Student - ";
    cin>>roll;
    ifstream in("student.data",ios::binary);
    student s;
    bool found = false;
    while(in.read((char*)&s, sizeof(s))){
        if(s.roll == roll){
            cout<<"Record found Successfully \n";
            cout<<"Name - "<<s.name<<", Roll no. - "<<s.roll<<", Age - "<<s.age<<endl;
            found = true;
            break; 
        }
    }
    if(!found) cout << "Record not found\n";
    in.close();

}

void deleteStudent(){
    int roll;
    cout<<"Enter the roll number of that student - ";
    cin>>roll;
    ifstream in("Student.data", ios::binary);
    ofstream temp("temp.data", ios::binary);
    student s;
    bool detected = false;
    while(in.read((char*)&s,sizeof(s))){
        if(s.roll == roll){
            detected = true;

        }else{
            temp.write((char*)&s,sizeof(s));
        }
    }
    in.close();
    temp.close();
    remove("Student.data");
    rename("temp.data", "student.data");
    if(detected) cout<<"Record deleted successfully\n";
    else cout<<"Record not found ";
}
int main(){
    int choice;
    do{
        cout<<"\n--- Student Management Menu ---\n";
        cout<<"1. Add Student\n";
        cout<<"2. Display AllStudent\n";
        cout<<"3. Search Student \n";
        cout<<"4. Delete Student\n";
        cout<<"5. Exit\n";
        cout<<"Enter your Choice - ";
        cin>>choice;
        switch(choice){
            case 1: addStudent();
            break;
            case 2: displayAll();
            break;
            case 3: searchStudent();
            break;
            case 4: deleteStudent();
            break;
            case 5: cout<<"Exiting.......\n";
            default: cout<<"Invalid choice !";
        }

    }while(choice!= 5);
    return 0;
}