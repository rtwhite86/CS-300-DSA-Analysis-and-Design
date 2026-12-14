/*
 * ProjectTwo.cpp
 *
 * Author: Ryan White
 * Course: CS 300 - DSA: Analysis and Design
 * Project: Project Two - Advising Assistance Program
 *
 * Description:
 * This program assists academic advisors by loading course
 * information into a binary search tree, displaying courses
 * in alphanumeric order, and retrieving individual course
 * information and prerequisites.
 */


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_set>

using namespace std;

// Structure to store course information.
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prerequisites;
};

// Structure to represent a node in the binary search tree.
struct Node {
	Course course;
	Node* left;
	Node* right;

	// Constructor initializes a node with course information.
	Node(const Course& newCourse) {
		course = newCourse;
		left = nullptr;
		right = nullptr;
	}
};

// Binary search tree class for storing and managing courses.
class BinarySearchTree {
private:
	Node* root;

	// Private helper functions.
	Node* insertNode(Node* node, const Course& course);
	void inOrder(Node* node) const;
	void deleteTree(Node* node);

public:
	// Constructor and destructor
	BinarySearchTree();
	~BinarySearchTree();

	// Public functions for managing course information.
	void insert(const Course& course);
	const Course* search(const string& courseNumber) const;
	void printCourseList() const;
	void clear();
	bool isEmpty() const;
};

// Constructor initializes an empty binary search tree.
BinarySearchTree::BinarySearchTree() {
	root = nullptr;

}

// Destructor releases all dynamically allocated memory.
BinarySearchTree::~BinarySearchTree() {
	clear();
}

// Recursively deletes all nodes in the tree.
void BinarySearchTree::deleteTree(Node* node) {
	if (node != nullptr) {
		deleteTree(node->left);
		deleteTree(node->right);
		delete node;
	}
}

// Clears the tree and resets the root pointer.
void BinarySearchTree::clear() {
	deleteTree(root);
	root = nullptr;
}

// Determines whether the tree is empty.
bool BinarySearchTree::isEmpty() const {
	return root == nullptr;
}

// Recursively inserts a course into the binary search tree.
Node* BinarySearchTree::insertNode(Node* node, const Course& course) {
	// Create a new node when an empty position is found.
	if (node == nullptr) {
		return new Node(course);
	}

	// Insert smaller course numbers into the left subtree.
	if (course.courseNumber < node->course.courseNumber) {
		node->left = insertNode(node->left, course);
	}

	// Insert larger course numbers into the right subtree.
	else if (course.courseNumber > node->course.courseNumber) {
		node->right = insertNode(node->right, course);
	}

	// Return the existing node without inserting duplicates.
	return node;
}

// Inserts a course starting at the root of the tree.
void BinarySearchTree::insert(const Course& course) {
	root = insertNode(root, course);
}

// Searches the binary search tree for a specific course.
const Course* BinarySearchTree::search(const string& courseNumber) const {
	Node* current = root;

	// Traverse the tree until the course is found.
	while (current != nullptr) {

		// Return the course if the course numbers match.
		if (courseNumber == current->course.courseNumber) {
			return &current->course;
		}

		//Search the left subtree for smaller course numbers.
		else if (courseNumber < current->course.courseNumber) {
			current = current->left;
		}

		// Search the right subtree for larger course numbers.
		else {
			current = current->right;
		}
	}

	// Return nullptr if the course does not exist.
	return nullptr;
}

// Recursively traverses the tree in alphanumeric order.
void BinarySearchTree::inOrder(Node* node) const {
	if (node == nullptr) {
		return;
	}

	// Visit the left subtree first.
	inOrder(node->left);

	// Display the current course number and course name.
	cout << node->course.courseNumber << ", "
		 << node->course.courseName << endl;

	// Visit the right subtree last.
	inOrder(node->right);
}

// Displays all courses in alphanumeric order.
void BinarySearchTree::printCourseList() const {
	inOrder(root);
}

// Removes leading and trailing whitespace from a string.
string trim(const string& value) {
	size_t first = value.find_first_not_of(" \t\r\n");

	// Return an empty string if only whitespace exists.
	if (first == string::npos) {
		return "";
	}

	size_t last = value.find_last_not_of(" \t\r\n");

	return value.substr(first, last - first + 1);
}

// Converts a string to uppercase for consistent course numbers.
string toUpperCase(string value) {
	transform(value.begin(), value.end(), value.begin(),
			[](unsigned char character) {
				return toupper(character);
			});

	return value;
}

// Separates a CSV line into individual fields.
vector<string> splitCSV(const string& line) {
	vector<string> fields;
	string field;
	stringstream lineStream(line);

	// Extract and clean each comma separated field.
	while (getline(lineStream, field, ',')) {
		fields.push_back(trim(field));
	}

	// Preserve an empty trailing field if present.
	if (!line.empty() && line.back() == ',') {
		fields.push_back("");
	}

	return fields;
}

// Loads and validates course information from a CSV file.
bool loadCourses(const string& fileName, BinarySearchTree& tree) {
	ifstream inputFile(fileName);

	// Verify that the file was opened successfully.
	if (!inputFile.is_open()) {
		cout << "Error: Unable to open file " << fileName << endl;
		return false;
	}

	// Temporarily store courses and unique course numbers.
	vector<Course> courses;
	unordered_set<string> courseNumbers;

	string line;
	int lineNumber = 0;

	// Read the file one line at a time.
	while (getline(inputFile, line)) {
		++lineNumber;

		// Ignore blank lines.
		if (trim(line).empty()) {
			continue;
		}

		vector<string> fields = splitCSV(line);

		// Verify that the required course fields exist.
		if (fields.size() < 2 || fields[0].empty()
				|| fields[1].empty()) {
				cout << "Error: Invalid course data on line "
					 << lineNumber << endl;
				return false;
		}

		Course course;
		course.courseNumber = toUpperCase(fields[0]);
		course.courseName = fields[1];

		// Reject duplicate course numbers.
		if (!courseNumbers.insert(course.courseNumber).second) {
			cout << "Error: Duplicate course number "
				 << course.courseNumber << endl;
			return false;
		}

		// Store all nonempty prerequisite fields.
		for (size_t i = 2; i < fields.size(); ++i) {
			if (!fields[i].empty()) {
				course.prerequisites.push_back(
						toUpperCase(fields[i]));
			}
		}

	   // Store the course for further validation.
		courses.push_back(course);
	}

	// Check for errors encountered while reading the file.
	if (inputFile.bad()) {
		cout << "Error: Unable to read the file completely." << endl;
		return false;
	}

	// Close the input file.
	inputFile.close();

	// Verify that the file contains course information.
	if (courses.empty()) {
		cout << "Error: No courses found in the file." << endl;
		return false;
	}

	// Verify that every prerequisite exists in the course file.
	for (const Course& course : courses) {
		for (const string& prerequisite : course.prerequisites) {
			if (courseNumbers.find(prerequisite) == courseNumbers.end()) {
				cout << "Error: Invalid prerequisite "
					 << prerequisite << " for course "
					 << course.courseNumber << endl;
				return false;
			}
		}
	}

	// Clear previously loaded data after validation succeeds.
	tree.clear();

	// Insert each validated course into the binary search tree.
	for (const Course& course : courses) {
		tree.insert(course);
	}

	cout << "Course data loaded successfully." << endl;

	return true;
}

// Display the complete course list in alphanumeric order.
void displayCourseList(const BinarySearchTree& tree) {
	//Verify that course data has been loaded.
	if (tree.isEmpty()) {
		cout << "Please load course data first." << endl;
		return;
	}

	// Display the sorted course list.
	cout << endl;
	cout << "Here is a sample schedule:" << endl;
	cout << endl;

	tree.printCourseList();

	cout << endl;
}

// Displays information and prerequisites for a specific course.
void displayCourseInformation(const BinarySearchTree& tree) {
	// Verify that course data has been loaded.
	if (tree.isEmpty()) {
		cout << "Please load course data first." << endl;
		return;
	}

	string courseNumber;

	// Prompt the user for a course number.
	cout << "What course do you want to know about? ";
	getline(cin, courseNumber);

	// Normalize the user's input.
	courseNumber = toUpperCase(trim(courseNumber));

	// Search the binary search tree.
	const Course* course = tree.search(courseNumber);

    // Handle an unsuccessful search.
	if (course == nullptr) {
		cout << "Course " << courseNumber
			 << " was not found." << endl;
		return;
	}

	// Display the course number and name.
	cout << course->courseNumber << ", "
		 << course->courseName << endl;

	// Display the course prerequisites.
	cout << "Prerequisites: ";

	if (course->prerequisites.empty()) {
		cout << "None";
	}

	else {
		for (size_t i = 0; i < course->prerequisites.size(); ++i) {
			cout << course->prerequisites[i];

			// Separate prerequisites with commas.
			if (i + 1 < course->prerequisites.size()) {
				cout << ", ";

			}
		}
	}

	cout << endl << endl;
}

// Displays the available menu options to the user.
void displayMenu() {
	cout << endl;
	cout << " 1. Load Data Structure." << endl;
	cout << " 2. Print Course List." << endl;
	cout << " 3. Print Course." << endl;
	cout << " 9. Exit" << endl;
	cout << endl;
	cout << "What would you like to do? ";
}

// Main function controls the advising assistance program.
int main() {
	BinarySearchTree tree;
	string choice;
	string fileName;

	cout << "Welcome to the course planner." << endl;

	// Continue displaying the menu until the user exits.
	while (true) {
		displayMenu();

		// Read the menu selection and handle closed input.
		if (!getline(cin, choice)) {
			break;
		}

		choice = trim(choice);

		// Option 1: Load course data.
		if (choice == "1") {
			cout << "Enter the course data file name: ";

			if (!getline(cin, fileName)) {
				break;
			}

			fileName = trim(fileName);
			loadCourses(fileName, tree);
		}

		// Option 2: Display the sorted course list.
		else if (choice == "2") {
			displayCourseList(tree);
		}

		// Option 3: Display individual course information.
		else if (choice == "3") {
			displayCourseInformation(tree);
		}

		// Option 9: Exit the program
		else if (choice == "9") {
			break;
		}

		// Handle invalid menu selections.
		else {
			cout << choice << " is not a valid option." << endl;
		}
	}

	cout << "Thank you for using the course planner!" << endl;

	return 0;
}



