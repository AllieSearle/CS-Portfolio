

/*
Name: Allie Cords
 Course: CS210
 Assignment: Project 3 - Corner Grocer
 Date: April 17, 2026

 Description: Program reads a list of grocery items from input file and calculates frequency each item appears.\
			  Program allows user to search for specific items. display frequencies, print histogram, and save results to output file.


*/



#pragma once

#include <iostream>
#include <iomanip>
#include <fstream>
#include <map>
#include <string>
#include <limits>

using namespace std;
const int MAX_INTEGER = numeric_limits<int>::max();


class Grocery {

public:
	void displayMenu();
	bool openInputFile(ifstream&, const string&);
	bool openOutputFile(ofstream&, const string&);
	map<string, int> readInputFile(ifstream&);
	void writeOutputFile(ofstream&, map<string, int>);
	void findItem(map<string, int>);
	void listItems(map<string, int>);
	void printHistogram(map<string, int>);

};
