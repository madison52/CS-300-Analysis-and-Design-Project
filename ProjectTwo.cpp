//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Madison Macachor
// Course      : CS 300 Data Structures and Algorithms
// Description : ABCU advising assistance program. Loads course data from a
//               CSV file into a vector, then lets an advisor print a sorted
//               course list or look up one course and its prerequisites.
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Holds the data from one line of the input file
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;  // course numbers only, may be empty
};

/**
 * Remove leading and trailing whitespace (including a stray '\r' from
 * Windows line endings) from a string.
 */
string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

/**
 * Return an uppercase copy of a string so lookups ignore case.
 */
string toUpper(string text) {
    for (char& letter : text) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return text;
}

/**
 * Split one line of the file on commas and trim each token.
 */
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    stringstream stream(line);
    string token;
    while (getline(stream, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

/**
 * Comparison used for sorting: alphanumeric order by course number.
 */
bool compareByCourseNumber(const Course& left, const Course& right) {
    return left.courseNumber < right.courseNumber;
}

/**
 * Binary search a vector that is already sorted by course number.
 * Returns the index of the course, or -1 if it isn't there.
 */
int findCourse(const vector<Course>& courses, const string& courseNumber) {
    int low = 0;
    int high = static_cast<int>(courses.size()) - 1;

    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (courses[middle].courseNumber == courseNumber) {
            return middle;
        } else if (courses[middle].courseNumber < courseNumber) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

/**
 * Read the course file into the vector and validate it.
 * Checks that every line has at least a course number and a title, that
 * course numbers aren't repeated, and that every prerequisite is a course
 * that appears in the file. On any problem the vector is cleared so the
 * program never works with partial data.
 *
 * @return true if the file loaded and passed every check
 */
bool loadCourses(const string& fileName, vector<Course>& courses) {
    courses.clear();

    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: cannot open file \"" << fileName << "\"." << endl;
        return false;
    }

    bool isValid = true;
    string line;
    int lineNumber = 0;

    // Pass 1: read every line, check its format, and build the Course objects
    while (getline(file, line)) {
        ++lineNumber;

        // Strip a UTF-8 byte order mark if the file starts with one
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line = line.substr(3);
        }

        line = trim(line);
        if (line.empty()) {
            continue;  // ignore blank lines
        }

        vector<string> tokens = splitLine(line);

        // A course needs at least a course number and a title
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error on line " << lineNumber
                 << ": each line needs a course number and a title." << endl;
            isValid = false;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(tokens[0]);
        course.title = tokens[1];
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpper(tokens[i]));
            }
        }
        courses.push_back(course);
    }
    file.close();

    // Sort now so the list prints in order and lookups can use binary search
    sort(courses.begin(), courses.end(), compareByCourseNumber);

    // Pass 2: look for repeated course numbers
    for (size_t i = 1; i < courses.size(); ++i) {
        if (courses[i].courseNumber == courses[i - 1].courseNumber) {
            cout << "Error: course " << courses[i].courseNumber
                 << " appears more than once." << endl;
            isValid = false;
        }
    }

    // Pass 3: every prerequisite must be a course in the file
    for (const Course& course : courses) {
        for (const string& prerequisite : course.prerequisites) {
            if (findCourse(courses, prerequisite) == -1) {
                cout << "Error: prerequisite " << prerequisite << " of "
                     << course.courseNumber << " is not a course in the file."
                     << endl;
                isValid = false;
            }
        }
    }

    if (courses.empty() && isValid) {
        cout << "Error: the file has no course data." << endl;
        isValid = false;
    }

    if (!isValid) {
        courses.clear();
        return false;
    }

    cout << courses.size() << " courses loaded." << endl;
    return true;
}

/**
 * Print every course in alphanumeric order. The vector is sorted when it
 * loads, so this only has to walk it.
 */
void printCourseList(const vector<Course>& courses) {
    cout << "Computer Science course list:" << endl << endl;
    for (const Course& course : courses) {
        cout << course.courseNumber << ", " << course.title << endl;
    }
}

/**
 * Print one course's title and its prerequisites (number and title).
 */
void printCourse(const vector<Course>& courses, const string& courseNumber) {
    int index = findCourse(courses, courseNumber);

    if (index == -1) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    const Course& course = courses[index];
    cout << course.courseNumber << ", " << course.title << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: none" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;
    for (const string& prerequisite : course.prerequisites) {
        // Load already confirmed every prerequisite exists
        int prerequisiteIndex = findCourse(courses, prerequisite);
        cout << "  " << prerequisite << ", "
             << courses[prerequisiteIndex].title << endl;
    }
}

/**
 * Show the menu options.
 */
void printMenu() {
    cout << endl;
    cout << "  1. Load Data Structure." << endl;
    cout << "  2. Print Course List." << endl;
    cout << "  3. Print Course." << endl;
    cout << "  9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

/**
 * Read one line of input and convert it to a menu choice.
 * Returns -1 when the input isn't a whole number.
 */
int readChoice() {
    string input;
    if (!getline(cin, input)) {
        return 9;  // input stream closed, so exit cleanly
    }
    input = trim(input);
    if (input.empty() || input.size() > 4 ||
        !all_of(input.begin(), input.end(), ::isdigit)) {
        return -1;
    }
    return stoi(input);
}

int main() {
    vector<Course> courses;
    bool isLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        printMenu();
        choice = readChoice();

        switch (choice) {
        case 1: {
            string fileName;
            cout << "Enter the name of the course data file: ";
            getline(cin, fileName);
            isLoaded = loadCourses(trim(fileName), courses);
            break;
        }
        case 2:
            if (!isLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            } else {
                printCourseList(courses);
            }
            break;
        case 3:
            if (!isLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            } else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);
                printCourse(courses, toUpper(trim(courseNumber)));
            }
            break;
        case 9:
            break;
        default:
            cout << "That isn't a valid option. Please enter 1, 2, 3, or 9." << endl;
            break;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}
