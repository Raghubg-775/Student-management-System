#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
using namespace std;

struct Student {
    int rollNo;
    char name[50];
    char department[30];
    float marks;
};

// Add Student
void addStudent() {
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    // Check duplicate roll number
    ifstream check("students.dat", ios::binary);
    Student temp;

    while (check.read((char*)&temp, sizeof(temp))) {
        if (temp.rollNo == s.rollNo) {
            cout << "Roll Number already exists!\n";
            return;
        }
    }
    check.close();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    cin.getline(s.name, 50);

    cout << "Enter Department: ";
    cin.getline(s.department, 30);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent Added Successfully!\n";
}

// Display Students
void displayStudents() {
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n------ STUDENT RECORDS ------\n";

    while (file.read((char*)&s, sizeof(s))) {
        cout << "\nRoll Number: " << s.rollNo;
        cout << "\nName: " << s.name;
        cout << "\nDepartment: " << s.department;
        cout << "\nMarks: " << s.marks;
        cout << "\n-----------------------------\n";
    }

    file.close();
}

// Search Student
void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "\nStudent Found!";
            cout << "\nName: " << s.name;
            cout << "\nDepartment: " << s.department;
            cout << "\nMarks: " << s.marks << endl;
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent Not Found!\n";
}

// Update Student
void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    fstream file("students.dat",
                 ios::binary | ios::in | ios::out);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Name: ";
            cin.getline(s.name, 50);

            cout << "Enter New Department: ";
            cin.getline(s.department, 30);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            file.seekp(-static_cast<streamoff>(sizeof(s)),
                       ios::cur);

            file.write((char*)&s, sizeof(s));

            found = true;
            break;
        }
    }

    file.close();

    if (found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

// Delete Student
void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            found = true;
        }
        else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        cout << "\nStudent Deleted Successfully!\n";
    }
    else {
        remove("temp.dat");
         cout << "\nStudent Not Found!\n";
    }
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n================================";
        cout << "\n     STUDENT MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\n================================";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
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
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You for Using the System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}