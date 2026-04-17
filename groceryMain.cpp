
#include "grocery.h"
/*
* 

Name: Allie Cords
 Course: CS210
 Assignment: Project 3 - Corner Grocer
 Date: April 17, 2026

 Description: Program reads a list of grocery items from input file and calculates frequency each item appears.\
			  Program allows user to search for specific items. display frequencies, print histogram, and save results to output file.


* #include <iostream>
#include <iomanip>
#include <fstream>
#include <map>
#include <string>

*/

using namespace std;

int getInteger(int, int, string);
string printStars(int);
void pause(string = "Press enter to continue ");
void cls();

const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
const string OUTPUT_FILE = "frequency.dat";


int main() {

	Grocery myGrocery;

	ifstream inputFile;
	ofstream outputFile;
	string item = "";
	map<string, int> grocList;
	int selection = 0;

	if (myGrocery.openInputFile(inputFile, INPUT_FILE)) {
		cout << "Input File Opened " << endl;
	}
	else {
		cerr << "Error in file " << endl;
		return EXIT_FAILURE;
	}

	if (myGrocery.openOutputFile(outputFile, OUTPUT_FILE)) {
		cout << "Output File Opened " << endl;
	}
	else {
		cerr << "Error in file " << endl;
		return EXIT_FAILURE;
	}

	pause("Press enter to read the file ");
	cls();
	grocList = myGrocery.readInputFile(inputFile);
	myGrocery.writeOutputFile(outputFile, grocList);

	do {
		myGrocery.displayMenu();
		selection = getInteger(1, 4, "Please select menu option between ");

		switch (selection) {
		case 1:
			myGrocery.findItem(grocList);
			break;
		case 2:
			myGrocery.listItems(grocList);
			break;
		case 3:
			myGrocery.printHistogram(grocList);
			break;
		case 4:
			break;
		default:
			cout << "Opps we should never get here ...." << endl;
			break;
		}
	} while (selection != 4);

	inputFile.close();

	return 0;

} //main

int getInteger(int lowest, int highest, string prompt)
{
	/*
	* This function will get a string input for a number and will call the function isNumber to make sure the user typed in only digits.
	* If the function isNumber returns false the user will be notified and asked to reinput.
	* In addition to the overloaded plain getInteger, this function will also check for low and high constraints
	*/
	int number = 0;
	bool needNumber = true;
	//string prompt = "";

	prompt = prompt + to_string(lowest) + " and " + to_string(highest) + " ";
	do {
		cout << prompt;
		cin >> number;
		if (cin.fail()) {
			cout << "Must be a number " << endl;
			cin.clear();
			cin.ignore(MAX_INTEGER, char(10));  // '\n'
			continue;
		}
		cin.ignore(MAX_INTEGER, '\n');
		needNumber = ((number < lowest) || (number > highest)); //check if in bounds
		if (needNumber) {
			cout << "\a Invalid number - please enter" << endl;
		}
	} while (needNumber);

	//cin.ignore(100, '\n');

	return number;
} //getInteger

string printStars(int numStars)
{
	//string stars(numStars, '*');

	return string(numStars, '*');
}

void pause(string prompt)
{
	cout << prompt;
	cin.get();


}

void cls()
{
	std::cout << "\x1B[2J\x1B[H";  // ANSI escape codes to clear screen and move cursor to top-left
	std::cout.flush();
}
