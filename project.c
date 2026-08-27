#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdio>

using namespace std;

struct Student {
    int rollNo;
    char name[50];
    int age;
    char course[50];
    float marks;
};

const char* FILE_NAME = "students.dat";

// Function prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
bool rollNoExists(int rollNo);

int main() {
    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "-------------------------------------\n";
        cout << "Enter your choice: ";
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
                cout << "\nThank you for using the Student Management System!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}

// Check whether a roll number already exists
bool rollNoExists(int rollNo) {
    ifstream file(FILE_NAME, ios::binary);

    if (!file) {
        return false;
    }

    Student student;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student))) {
        if (student.rollNo == rollNo) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Add a new student
void addStudent() {
    Student student;

    cout << "\n========== ADD STUDENT ==========\n";

    cout << "Enter Roll Number: ";
    cin >> student.rollNo;

    if (rollNoExists(student.rollNo)) {
        cout << "A student with this roll number already exists.\n";
        return;
    }

    cin.ignore();

    cout << "Enter Name: ";
    cin.getline(student.name, 50);

    cout << "Enter Age: ";
    cin >> student.age;

    cin.ignore();

    cout << "Enter Course: ";
    cin.getline(student.course, 50);

    cout << "Enter Marks: ";
    cin >> student.marks;

    ofstream file(FILE_NAME, ios::binary | ios::app);

    if (!file) {
        cout << "Error opening file.\n";
        return;
    }

    file.write(reinterpret_cast<char*>(&student), sizeof(Student));
    file.close();

    cout << "\nStudent added successfully!\n";
}

// Display all students
void displayStudents() {
    ifstream file(FILE_NAME, ios::binary);

    if (!file) {
        cout << "\nNo student records found.\n";
        return;
    }

    Student student;
    bool found = false;

    cout << "\n================ STUDENT RECORDS ================\n";

    cout << left
         << setw(10) << "Roll No"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course"
         << setw(10) << "Marks" << endl;

    cout << "---------------------------------------------------------------\n";

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student))) {
        found = true;

        cout << left
             << setw(10) << student.rollNo
             << setw(25) << student.name
             << setw(10) << student.age
             << setw(20) << student.course
             << setw(10) << student.marks
             << endl;
    }

    file.close();

    if (!found) {
        cout << "No student records found.\n";
    }
}

// Search for a student
void searchStudent() {
    int rollNo;
    bool found = false;

    cout << "\n========== SEARCH STUDENT ==========\n";
    cout << "Enter Roll Number: ";
    cin >> rollNo;

    ifstream file(FILE_NAME, ios::binary);

    if (!file) {
        cout << "No student records found.\n";
        return;
    }

    Student student;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student))) {
        if (student.rollNo == rollNo) {
            cout << "\nStudent Found!\n";
            cout << "--------------------------------\n";
            cout << "Roll Number : " << student.rollNo << endl;
            cout << "Name        : " << student.name << endl;
            cout << "Age         : " << student.age << endl;
            cout << "Course      : " << student.course << endl;
            cout << "Marks       : " << student.marks << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found) {
        cout << "\nStudent with Roll Number "
             << rollNo << " not found.\n";
    }
}

// Update an existing student
void updateStudent() {
    int rollNo;
    bool found = false;

    cout << "\n========== UPDATE STUDENT ==========\n";
    cout << "Enter Roll Number to update: ";
    cin >> rollNo;

    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "No student records found.\n";
        return;
    }

    Student student;

    while (file.read(reinterpret_cast<char*>(&student), sizeof(Student))) {
        if (student.rollNo == rollNo) {
            cout << "\nEnter new details:\n";

            cin.ignore();

            cout << "Enter Name: ";
            cin.getline(student.name, 50);

            cout << "Enter Age: ";
            cin >> student.age;

            cin.ignore();

            cout << "Enter Course: ";
            cin.getline(student.course, 50);

            cout << "Enter Marks: ";
            cin >> student.marks;

            // Move the write pointer to the beginning of this record
            streampos position = file.tellg();
            file.seekp(position - static_cast<streamoff>(sizeof(Student)));

            file.write(reinterpret_cast<char*>(&student), sizeof(Student));

            found = true;
            break;
        }
    }

    file.close();

    if (found) {
        cout << "\nStudent record updated successfully!\n";
    } else {
        cout << "\nStudent with Roll Number "
             << rollNo << " not found.\n";
    }
}

// Delete a student
void deleteStudent() {
    int rollNo;
    bool found = false;

    cout << "\n========== DELETE STUDENT ==========\n";
    cout << "Enter Roll Number to delete: ";
    cin >> rollNo;

    ifstream inputFile(FILE_NAME, ios::binary);

    if (!inputFile) {
        cout << "No student records found.\n";
        return;
    }

    ofstream tempFile("temp.dat", ios::binary);

    Student student;

    while (inputFile.read(reinterpret_cast<char*>(&student), sizeof(Student))) {
        if (student.rollNo == rollNo) {
            found = true;
        } else {
            tempFile.write(reinterpret_cast<char*>(&student), sizeof(Student));
        }
    }

    inputFile.close();
    tempFile.close();

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        cout << "\nStudent deleted successfully!\n";
    } else {
        remove("temp.dat");
        cout << "\nStudent with Roll Number "
             << rollNo << " not found.\n";
    }
}
