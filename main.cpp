
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    string course;
    float marks;
};

vector<Student> students;

// Save records in file
void saveData() {
    ofstream file("students.txt");

    for (const Student& s : students) {
        file << s.rollNo << "\n";
        file << s.name << "\n";
        file << s.course << "\n";
        file << s.marks << "\n";
    }

    file.close();
}

// Load records from file
void loadData() {
    ifstream file("students.txt");

    Student s;

    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        getline(file, s.course);
        file >> s.marks;
        students.push_back(s);
    }

    file.close();
}

// Add student
void addStudent() {
    Student s;

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    for (const Student& student : students) {
        if (student.rollNo == s.rollNo) {
            cout << "Roll number already exists!\n";
            return;
        }
    }

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    students.push_back(s);
    saveData();

    cout << "\nStudent added successfully!\n";
}

// View all students
void viewStudents() {
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n------ STUDENT RECORDS ------\n";

    for (const Student& s : students) {
        cout << "\nRoll Number: " << s.rollNo;
        cout << "\nName: " << s.name;
        cout << "\nCourse: " << s.course;
        cout << "\nMarks: " << s.marks << "\n";
    }
}

// Search student
void searchStudent() {
    int roll;
    cout << "\nEnter Roll Number to search: ";
    cin >> roll;

    for (const Student& s : students) {
        if (s.rollNo == roll) {
            cout << "\nStudent Found!\n";
            cout << "Name: " << s.name << "\n";
            cout << "Course: " << s.course << "\n";
            cout << "Marks: " << s.marks << "\n";
            return;
        }
    }

    cout << "\nStudent not found!\n";
}

// Update student
void updateStudent() {
    int roll;
    cout << "\nEnter Roll Number to update: ";
    cin >> roll;

    for (Student& s : students) {
        if (s.rollNo == roll) {
            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Course: ";
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            saveData();

            cout << "\nRecord updated successfully!\n";
            return;
        }
    }

    cout << "\nStudent not found!\n";
}

// Delete student
void deleteStudent() {
    int roll;
    cout << "\nEnter Roll Number to delete: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].rollNo == roll) {
            students.erase(students.begin() + i);
            saveData();

            cout << "\nRecord deleted successfully!\n";
            return;
        }
    }

    cout << "\nStudent not found!\n";
}

// Main function
int main() {
    loadData();

    int choice;

    do {
        cout << "\n========== STUDENT MINI RECORD SYSTEM ==========\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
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
                cout << "\nThank you for using Student Mini Record System!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
