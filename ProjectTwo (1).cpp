//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Cainan George
// Course      : CS 300 Data Structures and Algorithms
// Description : ABCU Advising Assistance Program. Loads course data from a
//               CSV file into a binary search tree, prints an alphanumeric
//               course list, and looks up a course with its prerequisites.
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
// Course structure
//============================================================================

// Holds the data from one line of the course file
struct Course {
    string courseNumber;            // for example "CSCI300"
    string title;                   // for example "Introduction to Algorithms"
    vector<string> prerequisites;   // course numbers only, may be empty
};

//============================================================================
// String helper functions
//============================================================================

/**
 * Remove leading and trailing whitespace (including the '\r' left behind
 * by files saved with Windows line endings)
 */
string trim(const string& text) {
    const string whitespace = " \t\r\n";
    size_t start = text.find_first_not_of(whitespace);
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

/**
 * Return an uppercase copy of a string so "csci400" matches "CSCI400"
 */
string toUpperCase(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return text;
}

/**
 * Split one line on commas into trimmed tokens
 */
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    stringstream lineStream(line);
    string token;

    while (getline(lineStream, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

//============================================================================
// Binary search tree class definition
//============================================================================

// One node in the tree: a course plus links to its children
struct Node {
    Course course;
    Node* left;
    Node* right;

    explicit Node(const Course& aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

/**
 * Binary search tree of courses, ordered by course number.
 * An in-order traversal visits the courses in alphanumeric order,
 * so the course list never needs a separate sort.
 */
class BinarySearchTree {

private:
    Node* root;
    int courseCount;

    void inOrder(Node* node) const;
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

    bool Insert(const Course& course);
    const Course* Search(const string& courseNumber) const;
    void PrintCourseList() const;
    void Clear();
    int Size() const;

    // collect every course (used to validate prerequisites after loading)
    void GetAllCourses(Node* node, vector<const Course*>& courses) const;
    Node* GetRoot() const;
};

/**
 * Default constructor: start with an empty tree
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
    courseCount = 0;
}

/**
 * Destructor: free every node
 */
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

/**
 * Delete every node in a subtree (children first, so no pointer is lost)
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Remove every course so the file can be loaded again
 */
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
    courseCount = 0;
}

/**
 * Insert a course in order by course number.
 * Uses a loop instead of recursion so a large or sorted file can't
 * overflow the call stack.
 *
 * @return false if the course number is already in the tree
 */
bool BinarySearchTree::Insert(const Course& course) {
    // the first course becomes the root
    if (root == nullptr) {
        root = new Node(course);
        ++courseCount;
        return true;
    }

    Node* current = root;
    while (true) {
        // duplicate course numbers are rejected so each course appears once
        if (course.courseNumber == current->course.courseNumber) {
            return false;
        }

        // smaller course numbers go left
        if (course.courseNumber < current->course.courseNumber) {
            if (current->left == nullptr) {
                current->left = new Node(course);
                ++courseCount;
                return true;
            }
            current = current->left;
        }
        // larger course numbers go right
        else {
            if (current->right == nullptr) {
                current->right = new Node(course);
                ++courseCount;
                return true;
            }
            current = current->right;
        }
    }
}

/**
 * Find a course by its course number
 *
 * @return pointer to the course, or nullptr if it isn't in the tree
 */
const Course* BinarySearchTree::Search(const string& courseNumber) const {
    Node* current = root;

    // follow one path down the tree until a match or the bottom
    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }
        current = (courseNumber < current->course.courseNumber) ? current->left : current->right;
    }
    return nullptr;
}

/**
 * Print every course in alphanumeric order
 */
void BinarySearchTree::PrintCourseList() const {
    inOrder(root);
}

/**
 * In-order traversal: left subtree, this course, right subtree
 */
void BinarySearchTree::inOrder(Node* node) const {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.title << endl;
        inOrder(node->right);
    }
}

/**
 * Add a pointer to every course in a subtree to the given list
 */
void BinarySearchTree::GetAllCourses(Node* node, vector<const Course*>& courses) const {
    if (node != nullptr) {
        GetAllCourses(node->left, courses);
        courses.push_back(&node->course);
        GetAllCourses(node->right, courses);
    }
}

Node* BinarySearchTree::GetRoot() const {
    return root;
}

int BinarySearchTree::Size() const {
    return courseCount;
}

//============================================================================
// File loading
//============================================================================

/**
 * Check that every prerequisite is a course that exists in the file
 *
 * @return true if every prerequisite was found
 */
bool validatePrerequisites(const BinarySearchTree& courses) {
    bool isValid = true;
    vector<const Course*> allCourses;
    courses.GetAllCourses(courses.GetRoot(), allCourses);

    for (const Course* course : allCourses) {
        for (const string& prereq : course->prerequisites) {
            if (courses.Search(prereq) == nullptr) {
                cout << "Error: prerequisite " << prereq << " listed for "
                     << course->courseNumber << " is not a course in the file." << endl;
                isValid = false;
            }
        }
    }
    return isValid;
}

/**
 * Open the course file, parse each line into a Course, and store it in
 * the tree. Lines with fewer than two fields are reported and skipped.
 *
 * @return true if at least one course was loaded and the file is valid
 */
bool loadCourses(const string& fileName, BinarySearchTree& courses) {
    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cout << "Error: could not open file \"" << fileName << "\"." << endl;
        return false;
    }

    // start fresh so loading twice doesn't duplicate anything
    courses.Clear();

    string line;
    int lineNumber = 0;
    int errorCount = 0;

    while (getline(inputFile, line)) {
        ++lineNumber;

        // skip a byte order mark some editors add to the first line
        if (lineNumber == 1 && line.size() >= 3 &&
            line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line = line.substr(3);
        }

        line = trim(line);
        if (line.empty()) {
            continue;   // blank lines are allowed
        }

        vector<string> tokens = splitLine(line);

        // every course needs at least a course number and a title
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error on line " << lineNumber
                 << ": a course needs a course number and a title." << endl;
            ++errorCount;
            continue;
        }

        // build one Course object from this line
        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.title = tokens[1];

        // any remaining fields are prerequisites; empty fields (",,") are skipped
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpperCase(tokens[i]));
            }
        }

        if (!courses.Insert(course)) {
            cout << "Error on line " << lineNumber << ": " << course.courseNumber
                 << " appears more than once." << endl;
            ++errorCount;
        }
    }

    inputFile.close();

    if (courses.Size() == 0) {
        cout << "Error: no courses were found in \"" << fileName << "\"." << endl;
        return false;
    }

    // every prerequisite has to be a course somewhere in the file
    if (!validatePrerequisites(courses)) {
        ++errorCount;
    }

    if (errorCount > 0) {
        cout << "Warning: the file had " << errorCount
             << " problem(s), listed above." << endl;
    }

    cout << courses.Size() << " courses loaded." << endl;
    return true;
}

//============================================================================
// Course lookup
//============================================================================

/**
 * Print a course's title and its prerequisites
 */
void printCourseInformation(const BinarySearchTree& courses, const string& courseNumber) {
    const Course* course = courses.Search(courseNumber);

    if (course == nullptr) {
        cout << courseNumber << " is not a course in the catalog." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    // prerequisite numbers on one line, as in the sample output
    cout << "Prerequisites: ";
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course->prerequisites[i];
    }
    cout << endl;

    // then each prerequisite's title, so the advisor doesn't have to look it up
    for (const string& prereq : course->prerequisites) {
        const Course* prereqCourse = courses.Search(prereq);
        if (prereqCourse != nullptr) {
            cout << "    " << prereqCourse->courseNumber << ", " << prereqCourse->title << endl;
        }
    }
}

//============================================================================
// Menu
//============================================================================

void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

/**
 * Turn the user's menu input into a number.
 *
 * @return the option, or -1 if the input isn't a whole number
 */
int parseMenuChoice(const string& input) {
    if (input.empty()) {
        return -1;
    }
    for (char c : input) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return -1;
        }
    }
    // inputs this long can't be a menu option and could overflow stoi
    if (input.size() > 3) {
        return -1;
    }
    return stoi(input);
}

int main() {
    BinarySearchTree courses;
    bool dataLoaded = false;
    int choice = 0;
    string input;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();

        // read the whole line so letters or extra words can't break cin
        if (!getline(cin, input)) {
            cout << endl;
            break;   // end of input, exit cleanly
        }
        input = trim(input);
        choice = parseMenuChoice(input);

        switch (choice) {

        case 1: {
            cout << "Enter the name of the course file: ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);

            if (fileName.empty()) {
                cout << "Error: no file name was entered." << endl;
            }
            else {
                dataLoaded = loadCourses(fileName, courses);
            }
            break;
        }

        case 2:
            if (!dataLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl;
                courses.PrintCourseList();
            }
            break;

        case 3:
            if (!dataLoaded) {
                cout << "Please load the course data first (option 1)." << endl;
            }
            else {
                cout << "What course do you want to know about? ";
                string courseNumber;
                getline(cin, courseNumber);
                courseNumber = toUpperCase(trim(courseNumber));

                if (courseNumber.empty()) {
                    cout << "Error: no course number was entered." << endl;
                }
                else {
                    printCourseInformation(courses, courseNumber);
                }
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            // show what the user typed, as in the sample output
            cout << (input.empty() ? "That" : input) << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}
