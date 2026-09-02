/*
    Online Course Registration and Management System
    --------------------------------------------------
    A single-file C++ console program.

    Demonstrates:
      - Inheritance      : Student, Faculty, Admin derive from User
      - Virtual functions : displayMenu() is overridden by each role
      - Encapsulation     : private data, public getters/setters

    Data is kept in memory only (resets each time you run the program).

    Compile:  g++ -std=c++17 -Wall course_registration.cpp -o course_registration
    Run:      ./course_registration        (Windows: course_registration.exe)
*/

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

// ------------------------------------------------------------------
// Course
// ------------------------------------------------------------------
class Course {
public:
    string code, name, instructor;
    int credits;
    int totalSeats;
    int availableSeats;

    Course(string code, string name, string instructor, int credits, int seats)
        : code(code), name(name), instructor(instructor),
          credits(credits), totalSeats(seats), availableSeats(seats) {}

    void display() const {
        cout << code << "\t" << name << "\t" << instructor
             << "\tCredits: " << credits
             << "\tSeats: " << availableSeats << "/" << totalSeats << "\n";
    }
};

// ------------------------------------------------------------------
// User (abstract base class)
// ------------------------------------------------------------------
class User {
protected:
    int id;
    string name, password;
public:
    User(int id, string name, string password) : id(id), name(name), password(password) {}
    virtual ~User() {}

    int getId() const { return id; }
    string getName() const { return name; }
    bool checkPassword(const string& pass) const { return password == pass; }

    virtual void displayMenu() = 0;   // pure virtual -> overridden by each role
    virtual string getRole() const = 0;
};

// ------------------------------------------------------------------
// Student (derived)
// ------------------------------------------------------------------
class Student : public User {
public:
    string department, contact;
    vector<string> registeredCourses;

    Student(int id, string name, string password, string department, string contact)
        : User(id, name, password), department(department), contact(contact) {}

    void displayMenu() override {
        cout << "\n--- STUDENT MENU ---\n"
             << "1. View Courses\n2. Register for a Course\n3. Cancel Registration\n"
             << "4. View My Courses\n5. Logout\n";
    }
    string getRole() const override { return "Student"; }

    bool isRegistered(const string& code) const {
        for (auto& c : registeredCourses) if (c == code) return true;
        return false;
    }
};

// ------------------------------------------------------------------
// Faculty (derived)
// ------------------------------------------------------------------
class Faculty : public User {
public:
    string department;
    Faculty(int id, string name, string password, string department)
        : User(id, name, password), department(department) {}

    void displayMenu() override {
        cout << "\n--- FACULTY MENU ---\n"
             << "1. View My Courses\n2. View Enrolled Students\n3. Logout\n";
    }
    string getRole() const override { return "Faculty"; }
};

// ------------------------------------------------------------------
// Admin (derived)
// ------------------------------------------------------------------
class Admin : public User {
public:
    Admin(int id, string name, string password) : User(id, name, password) {}

    void displayMenu() override {
        cout << "\n--- ADMIN MENU ---\n"
             << "1. Add Course\n2. Delete Course\n3. View All Courses\n"
             << "4. Register Student\n5. View All Students\n"
             << "6. Enrollment Report\n7. Logout\n";
    }
    string getRole() const override { return "Admin"; }
};

// ------------------------------------------------------------------
// Global in-memory "database"
// ------------------------------------------------------------------
vector<Course> courses;
vector<Student> students;
vector<Faculty> faculty;
Admin admin(1, "System Administrator", "admin123");
int nextStudentId = 1001;

// ------------------------------------------------------------------
// Small input helpers
// ------------------------------------------------------------------
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
        cout << "Invalid input.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

Course* findCourse(const string& code) {
    for (auto& c : courses) if (c.code == code) return &c;
    return nullptr;
}

// ------------------------------------------------------------------
// Session loops
// ------------------------------------------------------------------
void studentSession(Student& s) {
    bool loggedIn = true;
    while (loggedIn) {
        s.displayMenu();               // virtual function call
        int choice = readInt("Choice: ");
        if (choice == 1) {
            cout << "\n--- Available Courses ---\n";
            for (auto& c : courses) c.display();
        } else if (choice == 2) {
            string code = readLine("Course code: ");
            Course* c = findCourse(code);
            if (!c) cout << "Course not found.\n";
            else if (s.isRegistered(code)) cout << "Already registered.\n";
            else if (c->availableSeats <= 0) cout << "No seats available.\n";
            else { c->availableSeats--; s.registeredCourses.push_back(code); cout << "Registered!\n"; }
        } else if (choice == 3) {
            string code = readLine("Course code to cancel: ");
            if (!s.isRegistered(code)) { cout << "Not registered for that course.\n"; continue; }
            Course* c = findCourse(code);
            if (c) c->availableSeats++;
            s.registeredCourses.erase(remove(s.registeredCourses.begin(), s.registeredCourses.end(), code), s.registeredCourses.end());
            cout << "Cancelled.\n";
        } else if (choice == 4) {
            cout << "\n--- My Courses ---\n";
            if (s.registeredCourses.empty()) cout << "None yet.\n";
            for (auto& code : s.registeredCourses) {
                Course* c = findCourse(code);
                if (c) c->display();
            }
        } else if (choice == 5) {
            loggedIn = false;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void facultySession(Faculty& f) {
    bool loggedIn = true;
    while (loggedIn) {
        f.displayMenu();                // virtual function call
        int choice = readInt("Choice: ");
        if (choice == 1) {
            cout << "\n--- Courses You Teach ---\n";
            bool found = false;
            for (auto& c : courses) if (c.instructor == f.getName()) { c.display(); found = true; }
            if (!found) cout << "No courses assigned to you.\n";
        } else if (choice == 2) {
            string code = readLine("Course code: ");
            cout << "\n--- Students Enrolled in " << code << " ---\n";
            bool found = false;
            for (auto& s : students) if (s.isRegistered(code)) { cout << s.getId() << " - " << s.getName() << "\n"; found = true; }
            if (!found) cout << "No students enrolled.\n";
        } else if (choice == 3) {
            loggedIn = false;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void adminSession(Admin& a) {
    bool loggedIn = true;
    while (loggedIn) {
        a.displayMenu();                 // virtual function call
        int choice = readInt("Choice: ");
        if (choice == 1) {
            string code = readLine("Course code: ");
            if (findCourse(code)) { cout << "Course code already exists.\n"; continue; }
            string name = readLine("Course name: ");
            string instr = readLine("Instructor: ");
            int credits = readInt("Credits: ");
            int seats = readInt("Total seats: ");
            courses.push_back(Course(code, name, instr, credits, seats));
            cout << "Course added.\n";
        } else if (choice == 2) {
            string code = readLine("Course code to delete: ");
            auto it = remove_if(courses.begin(), courses.end(), [&](Course& c) { return c.code == code; });
            if (it == courses.end()) cout << "Course not found.\n";
            else { courses.erase(it, courses.end()); cout << "Deleted.\n"; }
        } else if (choice == 3) {
            cout << "\n--- All Courses ---\n";
            if (courses.empty()) cout << "No courses yet.\n";
            for (auto& c : courses) c.display();
        } else if (choice == 4) {
            string name = readLine("Student name: ");
            string pass = readLine("Password: ");
            string dept = readLine("Department: ");
            string contact = readLine("Contact: ");
            students.push_back(Student(nextStudentId, name, pass, dept, contact));
            cout << "Student registered. Assigned ID: " << nextStudentId << "\n";
            nextStudentId++;
        } else if (choice == 5) {
            cout << "\n--- All Students ---\n";
            if (students.empty()) cout << "No students yet.\n";
            for (auto& s : students) cout << s.getId() << " - " << s.getName() << " (" << s.department << ")\n";
        } else if (choice == 6) {
            cout << "\n=== Enrollment Report ===\n";
            cout << "Total Students: " << students.size() << "\n";
            cout << "Total Courses: " << courses.size() << "\n";
            for (auto& c : courses)
                cout << c.code << " - Enrolled: " << (c.totalSeats - c.availableSeats)
                     << " / " << c.totalSeats << "\n";
        } else if (choice == 7) {
            loggedIn = false;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

// ------------------------------------------------------------------
// Main
// ------------------------------------------------------------------
int main() {
    cout << "=====================================================\n";
    cout << "  ONLINE COURSE REGISTRATION AND MANAGEMENT SYSTEM\n";
    cout << "=====================================================\n";
    cout << "Default Admin -> ID: 1 | Password: admin123\n";

    bool running = true;
    while (running) {
        cout << "\n1. Login as Student\n2. Login as Faculty\n3. Login as Admin\n4. Exit\n";
        int choice = readInt("Choice: ");

        if (choice == 4) { running = false; break; }
        if (choice < 1 || choice > 3) { cout << "Invalid choice.\n"; continue; }

        int id = readInt("ID: ");
        string pass = readLine("Password: ");

        if (choice == 1) {
            bool found = false;
            for (auto& s : students) {
                if (s.getId() == id && s.checkPassword(pass)) { cout << "Welcome, " << s.getName() << "!\n"; studentSession(s); found = true; break; }
            }
            if (!found) cout << "Invalid ID or password.\n";
        } else if (choice == 2) {
            bool found = false;
            for (auto& f : faculty) {
                if (f.getId() == id && f.checkPassword(pass)) { cout << "Welcome, " << f.getName() << "!\n"; facultySession(f); found = true; break; }
            }
            if (!found) cout << "Invalid ID or password.\n";
        } else if (choice == 3) {
            if (admin.getId() == id && admin.checkPassword(pass)) { cout << "Welcome, " << admin.getName() << "!\n"; adminSession(admin); }
            else cout << "Invalid ID or password.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
