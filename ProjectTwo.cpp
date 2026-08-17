//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Allie Cords
// Version     : 1.0
// Description : ABCU Advising Assistance Program
//
// This program reads course information from a comma-separated input file,
// stores the course data in a binary search tree, prints the courses in
// alphanumeric order, and allows a user to search for an individual course
// and view its prerequisite information.
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>

using namespace std;

//============================================================================
// Course Structure
//============================================================================

/*
 * Stores the information associated with one course.
 *
 * Each course contains:
 * - A unique course number
 * - A course title
 * - Zero or more prerequisite course numbers
 */
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

//============================================================================
// Binary Search Tree Node
//============================================================================

/*
 * Each node stores one Course object.
 *
 * Courses are ordered by courseNumber so an in-order traversal of the tree
 * automatically prints the courses in ascending alphanumeric order.
 */
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
    }
};

//============================================================================
// Helper Functions
//============================================================================

/*
 * Removes leading and trailing whitespace from a string.
 *
 * This prevents accidental spaces in the input file from affecting
 * comparisons between course numbers or course names.
 */
string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n");

    return text.substr(first, last - first + 1);
}

/*
 * Converts a string to uppercase.
 *
 * Course searches are made case-insensitive so inputs such as:
 * csci400
 * CSCI400
 * CsCi400
 *
 * are all treated as the same course number.
 */
string toUpperCase(string text) {
    transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char character) {
            return static_cast<char>(toupper(character));
        }
    );

    return text;
}

/*
 * Splits one comma-separated line from the input file into individual fields.
 */
vector<string> splitCSVLine(const string& line) {
    vector<string> fields;
    string field;
    stringstream lineStream(line);

    while (getline(lineStream, field, ',')) {
        fields.push_back(trim(field));
    }

    return fields;
}

/*
 * Safely converts a user's menu entry into an integer.
 *
 * The function returns false when the user enters something that is not a
 * valid whole-number menu option, preventing cin from entering a failure state.
 */
bool parseMenuChoice(const string& input, int& choice) {
    string cleanedInput = trim(input);

    if (cleanedInput.empty()) {
        return false;
    }

    for (char character : cleanedInput) {
        if (!isdigit(static_cast<unsigned char>(character))) {
            return false;
        }
    }

    try {
        size_t charactersProcessed = 0;
        int parsedValue = stoi(cleanedInput, &charactersProcessed);

        if (charactersProcessed != cleanedInput.length()) {
            return false;
        }

        choice = parsedValue;
        return true;
    }
    catch (...) {
        return false;
    }
}

//============================================================================
// Binary Search Tree Class
//============================================================================

class BinarySearchTree {

private:
    Node* root;

    /*
     * Recursively inserts a course according to its course number.
     *
     * Smaller course numbers are stored in the left subtree and larger
     * course numbers are stored in the right subtree.
     */
    Node* insertNode(Node* currentNode, const Course& course) {

        if (currentNode == nullptr) {
            return new Node(course);
        }

        if (course.courseNumber < currentNode->course.courseNumber) {
            currentNode->left =
                insertNode(currentNode->left, course);
        }
        else if (course.courseNumber >
            currentNode->course.courseNumber) {

            currentNode->right =
                insertNode(currentNode->right, course);
        }

        return currentNode;
    }

    /*
     * Performs an in-order traversal of the binary search tree.
     *
     * Visiting the left subtree, current node, and then right subtree causes
     * the courses to print in ascending alphanumeric order by course number.
     */
    void inOrder(Node* currentNode) const {

        if (currentNode == nullptr) {
            return;
        }

        inOrder(currentNode->left);

        cout << currentNode->course.courseNumber
            << ", "
            << currentNode->course.courseName
            << endl;

        inOrder(currentNode->right);
    }

    /*
     * Recursively releases all dynamically allocated tree nodes.
     *
     * This prevents memory leaks when the tree is cleared or the program ends.
     */
    void deleteTree(Node* currentNode) {

        if (currentNode == nullptr) {
            return;
        }

        deleteTree(currentNode->left);
        deleteTree(currentNode->right);

        delete currentNode;
    }

public:

    /*
     * Constructor initializes the tree as empty.
     */
    BinarySearchTree() {
        root = nullptr;
    }

    /*
     * Destructor releases all memory used by the tree.
     */
    ~BinarySearchTree() {
        clear();
    }

    /*
     * Removes every node from the tree.
     *
     * This is useful when the user loads another course file and prevents
     * duplicate information from remaining from a previous load.
     */
    void clear() {
        deleteTree(root);
        root = nullptr;
    }

    /*
     * Returns true when no course data is stored in the tree.
     */
    bool empty() const {
        return root == nullptr;
    }

    /*
     * Inserts one course into the binary search tree.
     */
    void insert(const Course& course) {
        root = insertNode(root, course);
    }

    /*
     * Searches the binary search tree for a course number.
     *
     * Binary search is used rather than examining every course sequentially.
     */
    const Course* search(string courseNumber) const {

        courseNumber = toUpperCase(trim(courseNumber));

        Node* currentNode = root;

        while (currentNode != nullptr) {

            if (courseNumber ==
                currentNode->course.courseNumber) {

                return &(currentNode->course);
            }

            if (courseNumber <
                currentNode->course.courseNumber) {

                currentNode = currentNode->left;
            }
            else {
                currentNode = currentNode->right;
            }
        }

        return nullptr;
    }

    /*
     * Prints every course in ascending alphanumeric order.
     */
    void printCourseList() const {

        if (root == nullptr) {
            cout << "No course data has been loaded." << endl;
            return;
        }

        inOrder(root);
    }
};

//============================================================================
// File Loading and Validation
//============================================================================

/*
 * Reads and validates course information from the selected input file.
 *
 * Validation is completed before the binary search tree is populated.
 * This ensures that malformed records or invalid prerequisites do not leave
 * partially loaded course data in the program.
 */
bool loadCourses(
    const string& fileName,
    BinarySearchTree& courseTree) {

    ifstream inputFile(fileName);

    // Verify that the requested file can be opened.
    if (!inputFile.is_open()) {
        cout << endl;
        cout << "Error: Unable to open file \""
            << fileName << "\"." << endl;
        cout << "Please verify the file name and try again."
            << endl;
        return false;
    }

    vector<Course> courses;
    unordered_set<string> courseNumbers;

    string line;
    int lineNumber = 0;

    // Read every record from the course data file.
    while (getline(inputFile, line)) {

        ++lineNumber;

        // Ignore completely blank lines rather than treating them as courses.
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = splitCSVLine(line);

        /*
         * Every valid record must contain at least:
         * courseNumber, courseName
         */
        if (fields.size() < 2) {
            cout << endl;
            cout << "Error: Invalid course data on line "
                << lineNumber << "." << endl;
            cout << "Each course must contain a course number "
                << "and course name." << endl;

            inputFile.close();
            return false;
        }

        Course course;

        course.courseNumber =
            toUpperCase(trim(fields[0]));

        course.courseName =
            trim(fields[1]);

        // Course number and name may not be empty.
        if (course.courseNumber.empty() ||
            course.courseName.empty()) {

            cout << endl;
            cout << "Error: Missing course number or course name "
                << "on line " << lineNumber << "." << endl;

            inputFile.close();
            return false;
        }

        /*
         * Duplicate course numbers would make the course catalog ambiguous,
         * so the program rejects them before loading the data structure.
         */
        if (courseNumbers.find(course.courseNumber)
            != courseNumbers.end()) {

            cout << endl;
            cout << "Error: Duplicate course number "
                << course.courseNumber
                << " found on line "
                << lineNumber << "." << endl;

            inputFile.close();
            return false;
        }

        courseNumbers.insert(course.courseNumber);

        // Any fields after the course name represent prerequisites.
        for (size_t index = 2;
            index < fields.size();
            ++index) {

            string prerequisite =
                toUpperCase(trim(fields[index]));

            if (!prerequisite.empty()) {
                course.prerequisites.push_back(
                    prerequisite);
            }
        }

        courses.push_back(course);
    }

    inputFile.close();

    if (courses.empty()) {
        cout << endl;
        cout << "Error: The selected file contains no course data."
            << endl;

        return false;
    }

    /*
     * Validate every prerequisite AFTER all course numbers have been read.
     *
     * This allows a prerequisite to reference a course appearing later in
     * the file while still ensuring every prerequisite actually exists.
     */
    for (const Course& course : courses) {

        for (const string& prerequisite :
            course.prerequisites) {

            if (courseNumbers.find(prerequisite)
                == courseNumbers.end()) {

                cout << endl;
                cout << "Error: Course "
                    << course.courseNumber
                    << " lists "
                    << prerequisite
                    << " as a prerequisite, but that course "
                    << "does not exist in the input file."
                    << endl;

                return false;
            }

            /*
             * A course should not list itself as its own prerequisite.
             */
            if (prerequisite ==
                course.courseNumber) {

                cout << endl;
                cout << "Error: Course "
                    << course.courseNumber
                    << " cannot be its own prerequisite."
                    << endl;

                return false;
            }
        }
    }

    /*
     * The complete file has passed validation.
     *
     * Clear any previously loaded data before inserting the newly validated
     * courses into the binary search tree.
     */
    courseTree.clear();

    for (const Course& course : courses) {
        courseTree.insert(course);
    }

    cout << endl;
    cout << "Course data loaded successfully." << endl;

    return true;
}

//============================================================================
// Course Information Display
//============================================================================

/*
 * Searches for and prints information about one course.
 *
 * In addition to displaying prerequisite course numbers, the program searches
 * the tree for each prerequisite and displays its course title as required by
 * the Project Two directions.
 */
void printCourseInformation(
    const BinarySearchTree& courseTree,
    string courseNumber) {

    courseNumber =
        toUpperCase(trim(courseNumber));

    const Course* course =
        courseTree.search(courseNumber);

    if (course == nullptr) {

        cout << endl;
        cout << "Course "
            << courseNumber
            << " was not found." << endl;

        return;
    }

    cout << endl;

    cout << course->courseNumber
        << ", "
        << course->courseName
        << endl;

    if (course->prerequisites.empty()) {

        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;

    /*
     * Search for each prerequisite course so both its course number and
     * official title can be displayed.
     */
    for (const string& prerequisiteNumber :
        course->prerequisites) {

        const Course* prerequisiteCourse =
            courseTree.search(prerequisiteNumber);

        if (prerequisiteCourse != nullptr) {

            cout << "  "
                << prerequisiteCourse->courseNumber
                << ", "
                << prerequisiteCourse->courseName
                << endl;
        }
        else {
            /*
             * This condition should never occur after successful file
             * validation, but the fallback prevents unexpected failures.
             */
            cout << "  "
                << prerequisiteNumber
                << ", Course information unavailable"
                << endl;
        }
    }
}

//============================================================================
// Menu Display
//============================================================================

/*
 * Displays the required ABCU course planner menu.
 */
void displayMenu() {

    cout << endl;

    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit." << endl;

    cout << endl;
}

//============================================================================
// Main Program
//============================================================================

int main() {

    BinarySearchTree courseTree;

    bool dataLoaded = false;

    cout << "Welcome to the course planner." << endl;

    int menuChoice = 0;

    /*
     * Continue displaying the menu until the user selects option 9.
     */
    while (menuChoice != 9) {

        displayMenu();

        cout << "What would you like to do? ";

        string menuInput;
        getline(cin, menuInput);

        /*
         * Validate nonnumeric input before attempting to use the menu choice.
         */
        if (!parseMenuChoice(menuInput, menuChoice)) {

            cout << endl;
            cout << menuInput
                << " is not a valid option." << endl;

            continue;
        }

        switch (menuChoice) {

            //============================================================
            // Option 1: Load Course Data
            //============================================================

        case 1: {
            cout << "Enter the course data file name: ";

            string fileName;
            getline(cin, fileName);

            fileName = trim(fileName);

            if (fileName.empty()) {

                cout << endl;
                cout << "Error: A file name must be entered."
                    << endl;

                break;
            }

            /*
             * dataLoaded becomes true only when the entire input file has
             * successfully passed validation and been loaded into the tree.
             */
            dataLoaded =
                loadCourses(fileName, courseTree);

            break;
        }

              //============================================================
              // Option 2: Print Course List
              //============================================================

        case 2: {

            /*
             * Do not allow course operations before the course file has
             * successfully loaded.
             *
             * This safeguard prevents users from attempting to print an
             * empty data structure.
             */
            if (!dataLoaded || courseTree.empty()) {

                cout << endl;
                cout << "Please load the course data before "
                    << "printing the course list." << endl;

                break;
            }

            cout << endl;
            cout << "Here is a sample schedule:" << endl;
            cout << endl;

            courseTree.printCourseList();

            break;
        }

              //============================================================
              // Option 3: Print Individual Course
              //============================================================

        case 3: {

            /*
             * Prevent searching before course information has been loaded.
             */
            if (!dataLoaded || courseTree.empty()) {

                cout << endl;
                cout << "Please load the course data before "
                    << "searching for a course." << endl;

                break;
            }

            cout << "What course do you want to know about? ";

            string courseNumber;
            getline(cin, courseNumber);

            courseNumber =
                trim(courseNumber);

            if (courseNumber.empty()) {

                cout << endl;
                cout << "Error: A course number must be entered."
                    << endl;

                break;
            }

            printCourseInformation(
                courseTree,
                courseNumber);

            break;
        }

              //============================================================
              // Option 9: Exit
              //============================================================

        case 9:

            cout << endl;
            cout << "Thank you for using the course planner!"
                << endl;

            break;

            //============================================================
            // Invalid Menu Option
            //============================================================

        default:

            cout << endl;
            cout << menuChoice
                << " is not a valid option." << endl;

            break;
        }
    }

    return 0;
}