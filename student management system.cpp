#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Course: " << course << endl;
        cout << "------------------------\n";
    }
};

// Add student
void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    s.input();
    file << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;

    file.close();
    cout << "Student added successfully!\n";
}

// Display all students
void displayStudents() {
    ifstream file("students.txt");
    Student s;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        s.display();
    }

    file.close();
}

// Search & update student
void updateStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    int searchId;
    bool found = false;

    cout << "Enter ID to update: ";
    cin >> searchId;

    Student s;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == searchId) {
            cout << "Enter new details:\n";
            s.input();
            found = true;
        }

        temp << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record updated successfully!\n";
    else
        cout << "Student not found!\n";
}

// Delete student
void deleteStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");
    int searchId;
    bool found = false;

    cout << "Enter ID to delete: ";
    cin >> searchId;

    Student s;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == searchId) {
            found = true;
            continue;
        }

        temp << s.id << "|" << s.name << "|" << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record deleted successfully!\n";
    else
        cout << "Student not found!\n";
}

// Menu
int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}