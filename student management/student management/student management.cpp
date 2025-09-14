#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

// ==================== Person Class ====================
class Person {
protected:
    string name;
    string address;
    string contact;
public:
    Person(string n = "", string a = "", string c = "") : name(n), address(a), contact(c) {}
    void updateDetails(string n, string a, string c) {
        name = n; address = a; contact = c;
    }
    void getDetails() const {
        cout << "Name: " << name << " | Address: " << address << " | Contact: " << contact << endl;
    }
    string getName() const { return name; }
};

// ==================== Student Class ====================
class Student : public Person {
    int rollNumber;
    vector<string> courses;
public:
    Student(int r = 0, string n = "", string a = "", string c = "") : Person(n, a, c), rollNumber(r) {}
    int getRollNumber() const { return rollNumber; }
    void registerStudent() {
        cout << "Student Registered: Roll " << rollNumber << " - " << name << endl;
    }
    void enrollCourse(string courseCode) {
        courses.push_back(courseCode);
        cout << name << " enrolled in course: " << courseCode << endl;
    }
    void viewCourses() const {
        cout << "Courses for Roll " << rollNumber << ": ";
        for (auto& c : courses) cout << c << " ";
        cout << endl;
    }
};

// ==================== Teacher Class ====================
class Teacher : public Person {
    int employeeID;
    string specialization;
public:
    Teacher(int id = 0, string n = "", string a = "", string c = "", string s = "") : Person(n, a, c), employeeID(id), specialization(s) {}
    void assignCourse(string course) {
        cout << "Teacher " << name << " assigned to course: " << course << endl;
    }
    void enterMarks(unordered_map<int, pair<float, float>>& marks, int studentRoll, float internal, float final) {
        marks[studentRoll] = { internal, final };
    }
};

// ==================== Grade Class ====================
class Grade {
public:
    static char calculateGrade(float internal, float final) {
        float total = (internal * 0.3f) + (final * 0.7f);
        if (total >= 85) return 'A';
        else if (total >= 70) return 'B';
        else if (total >= 55) return 'C';
        else if (total >= 40) return 'D';
        else return 'F';
    }
};

// ==================== Report Class ====================
class Report {
public:
    static void generateReport(const Student& s, unordered_map<int, pair<float, float>>& marks) {
        cout << "\n===== Report for Student: " << s.getName() << " =====\n";
        if (marks.find(s.getRollNumber()) != marks.end()) {
            float internal = marks[s.getRollNumber()].first;
            float final = marks[s.getRollNumber()].second;
            char grade = Grade::calculateGrade(internal, final);
            cout << "Internal: " << internal << ", Final: " << final << ", Grade: " << grade << endl;
        }
        else {
            cout << "No marks entered yet." << endl;
        }
    }
};

// ==================== Main Program ====================
int main() {
    vector<Student> students;
    vector<Teacher> teachers;
    unordered_map<int, pair<float, float>> marks;

    int choice;
    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n2. View Students\n3. Edit Student\n4. Delete Student\n";
        cout << "5. Add Teacher\n6. View Teachers\n7. Enroll Student in Course\n8. Enter Marks\n9. Generate Report\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int roll; string name, address, contact;
            cout << "Enter Roll, Name, Address, Contact: ";
            cin >> roll >> name >> address >> contact;
            students.push_back(Student(roll, name, address, contact));
            students.back().registerStudent();
        }
        else if (choice == 2) {
            for (auto& s : students) s.getDetails();
        }
        else if (choice == 3) {
            int roll; cout << "Enter Roll to Edit: "; cin >> roll;
            for (auto& s : students) {
                if (s.getRollNumber() == roll) {
                    string n, a, c; cout << "Enter new Name, Address, Contact: "; cin >> n >> a >> c;
                    s.updateDetails(n, a, c);
                }
            }
        }
        else if (choice == 4) {
            int roll; cout << "Enter Roll to Delete: "; cin >> roll;
            for (auto it = students.begin(); it != students.end(); ++it) {
                if (it->getRollNumber() == roll) { students.erase(it); break; }
            }
        }
        else if (choice == 5) {
            int id; string n, a, c, s;
            cout << "Enter ID, Name, Address, Contact, Specialization: ";
            cin >> id >> n >> a >> c >> s;
            teachers.push_back(Teacher(id, n, a, c, s));
        }
        else if (choice == 6) {
            for (auto& t : teachers) t.getDetails();
        }
        else if (choice == 7) {
            int roll; string course;
            cout << "Enter Roll and Course: "; cin >> roll >> course;
            for (auto& s : students) if (s.getRollNumber() == roll) s.enrollCourse(course);
        }
        else if (choice == 8) {
            int roll; float internal, final;
            cout << "Enter Roll, Internal(100), Final(100): "; cin >> roll >> internal >> final;
            marks[roll] = { internal, final };
        }
        else if (choice == 9) {
            int roll; cout << "Enter Roll for Report: "; cin >> roll;
            for (auto& s : students) if (s.getRollNumber() == roll) Report::generateReport(s, marks);
        }
    } while (choice != 0);

    return 0;
}
