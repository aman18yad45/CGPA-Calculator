// CGPA_Calculator
// Calculates semester GPA and overall CGPA (10-point grading scale).
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Course {
    string name;
    string grade;
    double points;
    double credits;
};

// Convert letter grade to grade points (10-point scale)
double gradeToPoints(string g) {
    transform(g.begin(), g.end(), g.begin(), ::toupper);
    if (g == "O")  return 10;
    if (g == "A+") return 9;
    if (g == "A")  return 8;
    if (g == "B+") return 7;
    if (g == "B")  return 6;
    if (g == "C")  return 5;
    if (g == "P")  return 4;
    if (g == "F")  return 0;
    return -1; // invalid
}

int readPositiveInt(const string& msg) {
    int n;
    while (true) {
        cout << msg;
        if (cin >> n && n > 0) return n;
        cout << "Invalid input. Enter a positive number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double readCredits() {
    double c;
    while (true) {
        cout << "  Credit hours: ";
        if (cin >> c && c > 0 && c <= 10) return c;
        cout << "  Invalid credits (1-10 expected).\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int main() {
    cout << "=====================================\n";
    cout << "        CGPA CALCULATOR\n";
    cout << "=====================================\n";
    cout << "Grades: O=10 A+=9 A=8 B+=7 B=6 C=5 P=4 F=0\n\n";

    int semesters = readPositiveInt("Number of semesters: ");
    double totalCredits = 0, totalPoints = 0;

    for (int s = 1; s <= semesters; s++) {
        cout << "\n--- Semester " << s << " ---\n";
        int n = readPositiveInt("Number of courses: ");
        vector<Course> courses;
        double semCredits = 0, semPoints = 0;

        for (int i = 1; i <= n; i++) {
            Course c;
            cout << "Course " << i << " name: ";
            cin >> ws;
            getline(cin, c.name);
            while (true) {
                cout << "  Grade: ";
                cin >> c.grade;
                c.points = gradeToPoints(c.grade);
                if (c.points >= 0) break;
                cout << "  Invalid grade. Try again.\n";
            }
            c.credits = readCredits();
            semCredits += c.credits;
            semPoints += c.points * c.credits;
            courses.push_back(c);
        }

        cout << "\nCourse Report - Semester " << s << "\n";
        cout << left << setw(22) << "Course" << setw(8) << "Grade"
             << setw(8) << "Points" << setw(8) << "Credits" << "\n";
        cout << string(46, '-') << "\n";
        for (const auto& c : courses)
            cout << left << setw(22) << c.name << setw(8) << c.grade
                 << setw(8) << c.points << setw(8) << c.credits << "\n";

        cout << fixed << setprecision(2);
        cout << "Total Credits     : " << semCredits << "\n";
        cout << "Total Grade Points: " << semPoints << "\n";
        cout << "Semester GPA (SGPA): " << semPoints / semCredits << "\n";

        totalCredits += semCredits;
        totalPoints += semPoints;
    }

    cout << fixed << setprecision(2);
    cout << "\n=====================================\n";
    cout << "Overall Credits : " << totalCredits << "\n";
    cout << "Overall CGPA    : " << totalPoints / totalCredits << "\n";
    cout << "=====================================\n";
    return 0;
}
