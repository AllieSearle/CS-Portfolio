#include "grocery.h"

/*
 Name: Allie Cords
 Course: CS210
 Assignment: Project 3 - Corner Grocer
 Date: April 17, 2026 
 
 Description: Program reads a list of grocery items from input file and calculates frequency each item appears.\
			  Program allows user to search for specific items. display frequencies, print histogram, and save results to output file.

 groceryClass.cpp
 Implementing Grocery class functions
*/

using namespace std;

void Grocery::displayMenu() {
	cout << "Press 1 to find an item" << endl;
	cout << "Press 2 to list items and quantities" << endl;
	cout << "Press 3 to print histogram" << endl;
	cout << "Press 4 to exit" << endl;

}

bool Grocery::openInputFile(ifstream& inFS, const string& fileName) {
	// Open input file using provided file name
	inFS.open(fileName);

	// Return true if file is successfully opened
	return inFS.is_open();

}
bool Grocery::openOutputFile(ofstream& outFS, const string& fileName) {
	// Open output file where frequency data will be stored
	outFS.open(fileName);

	// Return true if file is successfully opened
	return outFS.is_open();
}
map<string, int> Grocery::readInputFile(ifstream& inFS) {
	map<string, int> grocList; //map to store item names and their counts
	string item;

	// Reads each item from input file line by line
	while (getline(inFS, item)) {

		//Ensure line is not empty before proceeding
		if(!item.empty()) {

			//Increments the count for the item in the map
			grocList[item]++;
		}
	}
	// Return the completed map of item frequencies
	return grocList;
}
void Grocery::writeOutputFile(ofstream& outFS, map<string, int> grocList) {

	// Loop through map and write each item and its frequency to the file
	for (auto it = grocList.begin(); it != grocList.end(); ++it) {

		// Output format: item name followed by its count
		outFS << it->first << " " << it->second << endl;
	}
}

void Grocery::findItem(map<string, int> grocList) {
	string item;

	//Prompt user to enter item name
	cout << "Enter item name: " << endl;
	cin >> item;

	// Checks if the item exists in the map
	if (grocList.count(item) > 0) {

		//displays how many times item appears
		cout << item << " appears " << grocList[item] << " time(s)." << endl;
	}
	else {
		// Informs user if item was not found
		cout << item << " not found." << endl;
	}
}
void Grocery::listItems(map<string, int> grocList) {

	//Loop through all items and display frequencies
	for (auto it = grocList.begin(); it != grocList.end(); ++it) {

		// Output item name and its count
		cout << it->first << " " << it->second << endl;
	}
}
void Grocery::printHistogram(map<string, int> grocList) {

	//loop through all items in the map
	for (auto it = grocList.begin(); it != grocList.end(); ++it) {

		//Prints name followed by stars that represent frequency
		cout << it->first << " " << string(it->second, '*') << endl;
	}
	
}
