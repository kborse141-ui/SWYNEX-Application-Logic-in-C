#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

const string DATA_FILE = "students.txt";

struct Student {
    int id{};
    string name;
    double marks{};
};

string trim(const string& value) {
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

string readNonEmpty(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        value = trim(value);

        if (cin.eof()) {
            cout << "\nInput closed. Exiting safely.\n";
            exit(0);
        }
        if (value.empty()) {
            cout << "Error: This field cannot be empty. Try again.\n";
            continue;
        }
        if (value.find('|') != string::npos) {
            cout << "Error: The character '|' is not allowed. Try again.\n";
            continue;
        }
        return value;
    }
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);

        if (cin.eof()) {
            cout << "\nInput closed. Exiting safely.\n";
            exit(0);
        }

        stringstream ss(line);
        int value;
        char extra;
        if ((ss >> value) && !(ss >> extra) &&
            value >= minValue && value <= maxValue) {
            return value;
        }
        cout << "Error: Enter a whole number from " << minValue
             << " to " << maxValue << ".\n";
    }
}

double readMarks(const string& prompt) {
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);

        if (cin.eof()) {
            cout << "\nInput closed. Exiting safely.\n";
            exit(0);
        }

        stringstream ss(line);
        double value;
        char extra;
        if ((ss >> value) && !(ss >> extra) &&
            value >= 0.0 && value <= 100.0) {
            return value;
        }
        cout << "Error: Enter a valid mark between 0 and 100.\n";
    }
}

string gradeFor(double marks) {
    if (marks >= 90) return "A+";
    if (marks >= 80) return "A";
    if (marks >= 70) return "B";
    if (marks >= 60) return "C";
    if (marks >= 50) return "D";
    if (marks >= 40) return "E";
    return "F";
}

vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(DATA_FILE);

    if (!file) return students; // First run: file may not exist yet.

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string idText, name, marksText;

        if (!getline(ss, idText, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, marksText)) {
            continue; // Ignore malformed records.
        }

        try {
            Student student;
            size_t idUsed = 0, marksUsed = 0;
            student.id = stoi(idText, &idUsed);
            student.marks = stod(marksText, &marksUsed);
            student.name = trim(name);

            if (idUsed == idText.size() && marksUsed == marksText.size() &&
                student.id > 0 && !student.name.empty() &&
                student.marks >= 0 && student.marks <= 100) {
                students.push_back(student);
            }
        } catch (...) {
            // Ignore invalid lines rather than stopping the application.
        }
    }
    return students;
}

bool saveStudents(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file) {
        cerr << "Error: Could not open " << DATA_FILE
             << " for writing. Check folder permissions.\n";
        return false;
    }

    for (const Student& student : students) {
        file << student.id << '|'
             << student.name << '|'
             << fixed << setprecision(2) << student.marks << '\n';
    }

    if (!file.good()) {
        cerr << "Error: A problem occurred while saving the records.\n";
        return false;
    }
    return true;
}

int findStudentIndex(const vector<Student>& students, int id) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

void printStudent(const Student& student) {
    cout << left << setw(10) << student.id
         << setw(25) << student.name
         << right << setw(10) << fixed << setprecision(2) << student.marks
         << setw(10) << gradeFor(student.marks) << '\n';
}

void showAll(const vector<Student>& students) {
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n" << left << setw(10) << "ID"
         << setw(25) << "Name"
         << right << setw(10) << "Marks"
         << setw(10) << "Grade" << '\n';
    cout << string(55, '-') << '\n';

    for (const Student& student : students) printStudent(student);
    cout << "\nTotal records: " << students.size() << '\n';
}

void addStudent(vector<Student>& students) {
    cout << "\n--- Add Student ---\n";
    int id = readInt("Enter student ID (1-999999): ", 1, 999999);

    if (findStudentIndex(students, id) != -1) {
        cout << "Error: A student with this ID already exists.\n";
        return;
    }

    string name = readNonEmpty("Enter student name: ");
    double marks = readMarks("Enter marks (0-100): ");

    Student student;
    student.id = id;
    student.name = name;
    student.marks = marks;
    students.push_back(student);
    if (saveStudents(students)) cout << "Student added and saved successfully.\n";
}

void searchStudent(const vector<Student>& students) {
    cout << "\n--- Search Student ---\n";
    int id = readInt("Enter student ID: ", 1, 999999);
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "No student found with ID " << id << ".\n";
        return;
    }

    cout << "\n" << left << setw(10) << "ID"
         << setw(25) << "Name"
         << right << setw(10) << "Marks"
         << setw(10) << "Grade" << '\n';
    cout << string(55, '-') << '\n';
    printStudent(students[index]);
}

void updateStudent(vector<Student>& students) {
    cout << "\n--- Update Student ---\n";
    int id = readInt("Enter student ID to update: ", 1, 999999);
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "No student found with ID " << id << ".\n";
        return;
    }

    cout << "Current details:\n";
    printStudent(students[index]);
    cout << "Enter the new details.\n";

    string newName = readNonEmpty("New name: ");
    double newMarks = readMarks("New marks (0-100): ");

    students[index].name = newName;
    students[index].marks = newMarks;
    if (saveStudents(students)) cout << "Student record updated successfully.\n";
}

void deleteStudent(vector<Student>& students) {
    cout << "\n--- Delete Student ---\n";
    int id = readInt("Enter student ID to delete: ", 1, 999999);
    int index = findStudentIndex(students, id);

    if (index == -1) {
        cout << "No student found with ID " << id << ".\n";
        return;
    }

    cout << "Delete record for " << students[index].name << "? (1 = Yes, 0 = No): ";
    int confirm = readInt("", 0, 1);
    if (confirm == 0) {
        cout << "Delete cancelled.\n";
        return;
    }

    students.erase(students.begin() + index);
    if (saveStudents(students)) cout << "Student record deleted successfully.\n";
}

void showMenu() {
    cout << "\n====================================\n";
    cout << "     STUDENT RECORD MANAGEMENT\n";
    cout << "====================================\n";
    cout << "1. Add student\n";
    cout << "2. View all students\n";
    cout << "3. Search student by ID\n";
    cout << "4. Update student\n";
    cout << "5. Delete student\n";
    cout << "6. Exit\n";
    cout << "------------------------------------\n";
}

int main() {
    vector<Student> students = loadStudents();
    cout << "Welcome to Student Record Management System!\n";
    cout << "Loaded " << students.size() << " record(s) from " << DATA_FILE << ".\n";

    while (true) {
        showMenu();
        int choice = readInt("Choose an option (1-6): ", 1, 6);

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: showAll(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6:
                cout << "Thank you for using the application. Goodbye!\n";
                return 0;
            default:
                cout << "Unexpected menu option.\n";
        }
    }
}
