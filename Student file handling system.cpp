#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>

using namespace std;

void addStudent();
void displayStudents();
void searchStudent();
void deleteStudent();

int main() {
    int choice;

    do {
        cout << "\n--- Student File Handling System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: 
                addStudent(); 
                break;
            case 2: 
                displayStudents(); 
                break;
            case 3: 
                searchStudent(); 
                break;
            case 4: 
                deleteStudent(); 
                break;
            case 5: 
                cout << "Exiting...\n"; 
                break;
            default: 
                cout << "Invalid choice!\n"; 
        }

    } while(choice != 5);

    return 0;
}


void addStudent() {
    ofstream file("students.txt", ios::app);

    if (file) {
        int roll, age, marks;
        string name;

        cout << "Enter Roll No: ";
        cin >> roll;
        cin.ignore(); 

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Marks: ";
        cin >> marks;

        file << roll << " " << name << " " << age << " " << marks << endl;
        file.close();

        cout << "Student record added successfully!\n";
    } else {
        cout << "Error opening file.\n";
    }
}


void displayStudents() {
    ifstream file("students.txt");

    if (file) {
        int roll, age, marks;
        string name;

        cout << "\nRoll\tName\t\tAge\tMarks\n";
        cout << "--------------------------------------\n";

        while (file >> roll >> name >> age >> marks) {
            cout << roll << "\t" << name << "\t\t" << age << "\t" << marks << endl;
        }

        file.close();
    } else {
        cout << "No records found.\n";
    }
}


void searchStudent() {
    ifstream file("students.txt");

    if (file) {
        int searchRoll, roll, age, marks;
        string name;
        bool found = false;

        cout << "Enter Roll No to search: ";
        cin >> searchRoll;

        while (file >> roll >> name >> age >> marks) {
            if (roll == searchRoll) {
                cout << "\nRecord Found!\n";
                cout << "Name: " << name << endl;
                cout << "Age: " << age << endl;
                cout << "Marks: " << marks << endl;
                found = true;
                break;
            }
        }

        if (found) {
            
        } else {
            cout << "Student not found.\n";
        }

        file.close();
    } else {
        cout << "File not found.\n";
    }
}


void deleteStudent() {
    ifstream file("students.txt");

    if (file) {
        ofstream temp("temp.txt");

        int delRoll, roll, age, marks;
        string name;
        bool found = false;

        cout << "Enter Roll No to delete: ";
        cin >> delRoll;

        while (file >> roll >> name >> age >> marks) {
            if (roll != delRoll) {
                temp << roll << " " << name << " " << age << " " << marks << endl;
            } else {
                found = true;
            }
        }

        file.close();
        temp.close();

        if (found) {
            remove("students.txt");
            rename("temp.txt", "students.txt");
            cout << "Record deleted successfully.\n";
        } else {
            remove("temp.txt");
            cout << "Record not found.\n";
        }
    } else {
        cout << "File not found.\n";
    }
}

