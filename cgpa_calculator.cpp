#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

// Converts a letter grade to grade points (4.0 scale)
double gradeToPoints(const string& grade) {
    if (grade == "A+" || grade == "A") return 4.0;
    if (grade == "A-") return 3.7;
    if (grade == "B+") return 3.3;
    if (grade == "B") return 3.0;
    if (grade == "B-") return 2.7;
    if (grade == "C+") return 2.3;
    if (grade == "C") return 2.0;
    if (grade == "C-") return 1.7;
    if (grade == "D") return 1.0;
    if (grade == "F") return 0.0;
    return -1.0;
}

struct Course {
    string grade;
    double creditHours;
    double gradePoints;
};

int main() {
    int numCourses;
    cout << "===== CGPA Calculator =====\n";
    cout << "Enter number of courses: ";
    cin >> numCourses;

    while (numCourses <= 0) {
        cout << "Please enter a positive number: ";
        cin >> numCourses;
    }

    vector<Course> courses(numCourses);
    double totalCredits = 0.0;
    double totalGradePoints = 0.0;

    for (int i = 0; i < numCourses; i++) {
        string grade;
        double credits;
        double points;

        cout << "\nCourse " << i + 1 << ":\n";

        do {
            cout << "  Enter grade (A+, A, A-, B+, B, B-, C+, C, C-, D, F): ";
            cin >> grade;
            points = gradeToPoints(grade);
            if (points < 0) cout << "  Invalid grade, try again.\n";
        } while (points < 0);

        do {
            cout << "  Enter credit hours: ";
            cin >> credits;
            if (credits <= 0) cout << "  Credit hours must be positive.\n";
        } while (credits <= 0);

        courses[i].grade = grade;
        courses[i].creditHours = credits;
        courses[i].gradePoints = points;

        totalCredits += credits;
        totalGradePoints += (points * credits);
    }

    double semesterGPA = totalGradePoints / totalCredits;

    cout << "\n===== Result =====\n";
    cout << left << setw(10) << "Course" << setw(10) << "Grade"
         << setw(15) << "Credit Hrs" << setw(15) << "Grade Pts" << "\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < numCourses; i++) {
        cout << left << setw(10) << ("Course " + to_string(i + 1))
             << setw(10) << courses[i].grade
             << setw(15) << courses[i].creditHours
             << setw(15) << courses[i].gradePoints << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Credit Hours : " << totalCredits << "\n";
    cout << "Total Grade Points : " << totalGradePoints << "\n";
    cout << "Semester GPA       : " << semesterGPA << "\n";

    cout << "Overall CGPA       : " << semesterGPA << "\n";

    return 0;
}
