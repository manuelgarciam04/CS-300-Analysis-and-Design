//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Manuel Garcia
// Date        : December 2026
// Description : CS 300 Project Two - Course Planner using a Vector
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//============================================================================
// Data Structures
//============================================================================

/**
 * Structure to hold individual course information
 */
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

//============================================================================
// Helper Functions
//============================================================================

/**
 * Trims leading and trailing whitespace (including '\r' and '\n') from a string
 */
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

/**
 * Converts a string to uppercase for case-insensitive comparisons
 */
string toUpperCase(string str) {
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
        return static_cast<char>(toupper(c));
        });
    return str;
}

//============================================================================
// Course Management Functions (Vector Implementation)
//============================================================================

/**
 * Searches the vector for a specific course by courseNumber
 *
 * @param courses Vector of loaded Course objects
 * @param courseNumber Course number to search for
 * @return Matching Course object, or an empty Course if not found
 */
Course searchCourse(const vector<Course>& courses, const string& courseNumber) {
    string target = toUpperCase(trim(courseNumber));

    for (const Course& course : courses) {
        if (course.courseNumber == target) {
            return course;
        }
    }

    // Return an empty Course object if not found
    return Course();
}

/**
 * Reads course records from a CSV file and loads them into the vector
 *
 * @param csvPath Path/filename of the CSV input file
 * @param courses Reference to the vector storing Course objects
 * @return true if file loaded successfully, false otherwise
 */
bool loadCourses(const string& csvPath, vector<Course>& courses) {
    ifstream file(csvPath);
    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << csvPath << "\"." << endl;
        return false;
    }

    // Clear existing data before loading a new file
    courses.clear();

    string line;
    bool isFirstLine = true;

    while (getline(file, line)) {
        // Strip UTF-8 Byte Order Mark (BOM) if exported from Excel
        if (isFirstLine) {
            if (line.size() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF) {
                line = line.substr(3);
            }
            isFirstLine = false;
        }

        line = trim(line);
        if (line.empty()) {
            continue; // Skip blank lines
        }

        stringstream ss(line);
        string token;
        vector<string> tokens;

        // Parse comma-separated fields
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // Each valid row must have at least a course number and course title
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Warning: Skipping malformed line -> " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.courseTitle = tokens[1];

        // Add any non-empty prerequisite course numbers (handles trailing commas from Excel)
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpperCase(tokens[i]));
            }
        }

        courses.push_back(course);
    }

    file.close();

    // Validate that every listed prerequisite exists in the loaded dataset
    for (const Course& course : courses) {
        for (const string& prereq : course.prerequisites) {
            if (searchCourse(courses, prereq).courseNumber.empty()) {
                cout << "Warning: Prerequisite " << prereq << " for "
                    << course.courseNumber << " was not found in the file." << endl;
            }
        }
    }

    return !courses.empty();
}

/**
 * Sorts the courses alphanumerically and prints the complete course list
 *
 * @param courses Reference to the vector of Course objects
 */
void printCourseList(vector<Course>& courses) {
    // Sort courses alphanumerically from lowest to highest by courseNumber
    sort(courses.begin(), courses.end(), [](const Course& a, const Course& b) {
        return a.courseNumber < b.courseNumber;
        });

    cout << "Here is a sample schedule:" << endl;
    for (const Course& course : courses) {
        cout << course.courseNumber << ", " << course.courseTitle << endl;
    }
}

/**
 * Prints the title and prerequisites for a single course
 *
 * @param courses Vector of loaded Course objects
 * @param courseNumber Course number entered by the user
 */
void printCourseInfo(const vector<Course>& courses, const string& courseNumber) {
    Course course = searchCourse(courses, courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course " << trim(courseNumber) << " not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseTitle << endl;
    cout << "Prerequisites: ";

    if (course.prerequisites.empty()) {
        cout << "None" << endl;
    }
    else {
        for (size_t i = 0; i < course.prerequisites.size(); ++i) {
            cout << course.prerequisites[i];
            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

//============================================================================
// Main Program Loop
//============================================================================

int main() {
    vector<Course> courses;
    string input;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        getline(cin, input);
        input = trim(input);

        // Safely parse integer choice to prevent infinite loops on non-numeric input
        try {
            size_t idx = 0;
            choice = stoi(input, &idx);
            if (idx != input.length()) {
                choice = 0; // Reject partial numbers like "2abc"
            }
        }
        catch (...) {
            choice = 0;
        }

        switch (choice) {
        case 1: {
            cout << "What file do you want to load? ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);

            if (loadCourses(fileName, courses)) {
                cout << "Courses loaded successfully." << endl;
            }
            break;
        }

        case 2: {
            if (courses.empty()) {
                cout << "Please load the data structure first (Option 1)." << endl;
            }
            else {
                printCourseList(courses);
            }
            break;
        }

        case 3: {
            if (courses.empty()) {
                cout << "Please load the data structure first (Option 1)." << endl;
            }
            else {
                cout << "What course do you want to know about? ";
                string courseNumber;
                getline(cin, courseNumber);
                printCourseInfo(courses, courseNumber);
            }
            break;
        }

        case 9: {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }

        default: {
            cout << input << " is not a valid option." << endl;
            break;
        }
        }
    }

    return 0;
}