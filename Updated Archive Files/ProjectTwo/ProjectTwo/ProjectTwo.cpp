// Alex Abercrombie
// CS-300 Data Structures
// Project 2 Final
// 12/14/2025


#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

string toUpperString(string text) {//Returns an uppercase copy of the string
    for (int i = 0; i < text.length(); i++) {
        text[i] = toupper(text[i]);
    }
    return text;
}

string toLowerString(string text) {//Returns a lowercase copy of the string
    for (int i = 0; i < text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

struct Course { //Course structure with initialized empty variables
    string courseID = "";
    string courseName = "";
    string prereq1 = "";
    string prereq2 = "";

    Course() {
        //Default constructor with empty strings for each attribute
    }

    Course(string ID, string name, string P1, string P2) {//Constructor for a course to fill each attribute while prerequisites default to empty
        this->courseID = ID;
        this->courseName = name;
        this->prereq1 = P1;
        this->prereq2 = P2;
    }


    void printCourse() {// Prints the course data based on the variables in each Course formatted for iterations with multiple courses
        if (prereq1 == "") {
            cout << "Course ID: " << courseID << " | Name: " << courseName <<
                " | Prerequisites: None" << endl;
        }
        else if (prereq2 == "") {
            cout << "Course ID: " << courseID << " | Name: " << courseName <<
                " | Prerequisite 1: " << prereq1 << endl;
        }
        else {
            cout << "Course ID: " << courseID << " | Name: " << courseName <<
                " | Prerequisite 1: " << prereq1 << " | Prerequisite 2: " << prereq2 << endl;
        }
    }


    void displayCourse() { // Prints the course data based on the variables in each Course formatted for displaying a singular Course
        cout << endl << endl;

        cout << string(50, '#') << endl << endl;
        if (prereq1 == "") {
            cout << "Course ID: " << courseID << endl;
            cout << "Name: " << courseName << endl;
            cout << "Prerequisites: None" << endl;
        }
        else if (prereq2 == "") {
            cout << "Course ID: " << courseID << endl;
            cout << "Name: " << courseName << endl;
            cout << "Prerequisite 1: " << prereq1 << endl;
        }
        else {
            cout << "Course ID: " << courseID << endl;
            cout << "Name: " << courseName << endl;
            cout << "Prerequisite 1: " << prereq1 << endl;
            cout << "Prerequisite 2: " << prereq2 << endl;
        }
        cout << endl << string(50, '#') << endl;
    }
};

struct Node { //Node structure for a binary search tree with a constructor using a Course as a parameter
    Course course;
    Node* left;
    Node* right;

    Node() { //Default constructor without a Course. Left and Right are defaulted to null pointers
        left = nullptr;
        right = nullptr;
    }

    Node(Course aCourse) : //Constructor for the BST nodes. Left and Right nodes are defaulted to null pointers
        Node() {
        course = aCourse;
    }
};

class BinarySearchTree { //Binary search tree with functions to add, search, and print all nodes
private:
    Node* root;
        
    void addNode(Node* node, Course course) {//Function to add a node. Will traverse the BST and use recursion until the appropriate placement is located
        if (course.courseID < node->course.courseID) {
            if (node->left == nullptr) {
                node->left = new Node(course);
            }
            else {
                addNode(node->left, course);
            }
        }
        else {
            if (node->right == nullptr) {
                node->right = new Node(course);
            }
            else {
                addNode(node->right, course);
            }
        }
    }
    void inOrder(Node* node) {//Transverse the BST printing the values from smallest to largest, or alphabetically in this case
        if (root == nullptr) {
            cout << endl << endl << "Binary Search Tree is empty. Please load the data before viewing classes." << endl << endl;
        }
        if (node != nullptr) {
            inOrder(node->left);
            node->course.printCourse();
            inOrder(node->right);
        }
    }

public:
    BinarySearchTree() { //Default constructor that creates a null root
        root = nullptr;
    }

    void InOrder() {//Public function that calls the private inOrder function and sets the root as the parameter to traverse the bst
        inOrder(root);
    }
    void Insert(Course course) {//Adds a Node into the BST root or calls the addNode function if the root is not null
        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            addNode(root, course);
        }
    }

    void Search() {//Calls for a user input and searches the BST for the requested Course, or returns no value if search does not exist in BST
        Node* current = root;
        string courseID;

        cout << endl << "Please enter desired course ID : ";
        cin >> courseID;
        for (int i = 0; i < courseID.length(); i++) {
            courseID[i] = toupper(courseID[i]);
        }
        
        while (current != nullptr) {
            if (current->course.courseID == courseID) {
                current->course.displayCourse();
                return;
            }
            else if (courseID < current->course.courseID) {
                current = current->left;
            }
            else if (courseID > current->course.courseID) {
                current = current->right;
            }
        }
        cout << endl << endl << string(80, '#') << endl << endl << "Course not found." << endl << endl << string(80, '#') << endl;
        return;
    }

    void Update() {
        Node* current = root;
        string courseID;

        if (root == nullptr) {
            cout << endl << endl << "BST is empty." << endl << endl;
            return;
        }

        cout << endl << "Please enter the Course ID to update: ";
        cin >> courseID;
        for (int i = 0; i < courseID.length(); i++) {
            courseID[i] = toupper(courseID[i]);
        }

        while (current != nullptr) {
            if (current->course.courseID == courseID) {
                break;
            }
            else if (courseID < current->course.courseID) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        if (current == nullptr) {
            cout << endl << endl << string(80, '#') << endl << endl << "Course not found." << endl << endl << string(80, '#') << endl;
            return;
        }

        cout << endl << "Current course information:";
        current->course.displayCourse();

        cin.ignore(1000, '\n');

        string input;

        cout << endl << "Enter new course name (press Enter to keep current): ";
        getline(cin, input);
        if (input != "") {
            current->course.courseName = input;
        }

        cout << "Enter new prerequisite 1 (Enter to keep current, 'none' to clear): ";
        getline(cin, input);
        if (input != "") {
            if (toLowerString(input) == "none") {
                current->course.prereq1 = "";
                current->course.prereq2 = "";
            }
            else {
                current->course.prereq1 = toUpperString(input);
            }
        }

        if (current->course.prereq1 != "") {
            cout << "Enter new prerequisite 2 (Press enter to keep current, 'none' to empty): ";
            getline(cin, input);
            if (input != "") {
                if (toLowerString(input) == "none") {
                    current->course.prereq2 = "";
                }
                else {
                    current->course.prereq2 = toUpperString(input);
                }
            }
        }

        cout << endl << "Course updated successfully.";
        current->course.displayCourse();
    }
};

void loadData(BinarySearchTree& bst) { //Loads the data from the CSV into a BST. Will open and close the file within the function.
    string lineText;
    ifstream inputFile("CS 300 ABCU_Advising_Program_Input.csv");

    cout << endl << endl << "Opening file" << endl;

    if (inputFile.is_open()) {
        cout << endl << "File opened properly." << endl;
    }
    else {//If file is not open, then the function exits and does not continue
        cout << "File not opened. Please correct and try again." << endl;
        return;
    }


    while (getline(inputFile, lineText)) {//Loop through file line by line and use string stream to seperate valuse by commas.
        stringstream ss(lineText);
        string ssID;
        string ssName;
        string ssP1 = "";
        string ssP2 = "";

        getline(ss, ssID, ',');
        getline(ss, ssName, ',');
        getline(ss, ssP1, ',');
        getline(ss, ssP2, ',');

        Course course(ssID, ssName, ssP1, ssP2);

        bst.Insert(course);
    }

    inputFile.close();
    if (!inputFile.is_open()) {
        cout << "File closed properly." << endl << endl;
    }
}

void displayMenu() {//Displays the menu options for the switch loop
    cout << endl;
    cout << "Option 1: Load data from file into a binary search tree." << endl;
    cout << "Option 2: Print all courses alphabeitcally by course ID." << endl;
    cout << "Option 3: Print course title and prerequisites for a selected course." << endl;
    cout << "Option 4: Update a course" << endl;
    cout << "Option 9: Quit program" << endl;
    cout << endl << "Please enter your selection: ";
}

int getInt() {
    int userInt;
    cin >> userInt;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << endl << "Invalid input. Please enter a number 1, 2, 3 or 9." << endl;
        cin >> userInt;
    }
    return userInt;
}

int main()
{
    int userChoice = 0;
    BinarySearchTree myBST;

    while (userChoice != 9) {//Main loop function that will run until the user enters the number 9 to quit
        displayMenu();


        userChoice = getInt();

        switch (userChoice) {//Swtich function that will iterate through all menu options

        case 1: //Loads the data to the preset binary search tree
            cout << endl << string(80, '#');
            loadData(myBST);
            cout << string(80, '#') << endl;
            break;

        case 2://Displays the courses in alphabetical order
            cout << endl << string(115, '#') << endl << endl;
            myBST.InOrder();
            cout << endl << string(115, '#') << endl;
            userChoice = 0;
            break;

        case 3://Uses the search function to request a couse from the user and return the course or a not found message
            myBST.Search();
            cout << endl;
            userChoice = 0;
            break;

		case 4://Uses the update function to request a course from the user and update the course or return a not found message
            myBST.Update();
			cout << endl;
			userChoice = 0;
            break;

        case 9://exits the loop and the program
            cout << endl << endl << string(85, '#') << endl << endl <<
                string(20, ' ') << "You have exited the program. Thank you!" << endl << endl << string(85, '#') << endl << endl;
            break;
        default:
            cout << endl << string(40, '#') << endl << endl << "Please enter a valid number." << endl << endl << string(40, '#') << endl;
            userChoice = 0;
            break;
        }

    }
    
    return 0;
}