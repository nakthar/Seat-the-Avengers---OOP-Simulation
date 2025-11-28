//These are the header files for the main 
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "SeatScheduler.h"
using namespace std;

//This is the funciton which takes each of the values from the file and seperates them based on the ' ' and '-' delimiter
//Is something that was provided by the instructor
vector<string> split(const string& s, char delimiter) {
	vector<string> result;
	stringstream ss(s);
	string item;
	while (getline(ss, item, delimiter)) {
		result.push_back(item);
	}
	return result;
}

int main() {
	//An instance of the class SeatScheduler was created to manage seat assignment
	SeatScheduler arrange;
	//A bool named firtTime was created and set as true
	bool firstTime = true;
	//Takes the file input.txt
	//This part was provided by the instructor
	ifstream file("input.txt");
	string line;
	if (file.is_open()) {
		while (getline(file, line)) {
			//Checks if this is the first time this if statement has run
			if (firstTime) {
				//If yes, then the following content runs
				//firstTime is changed to false
				firstTime = false;
				//A string vector named getSplit was created to get the split line from the function split and save into the vector
				vector<string> getSplit = split(line, ' ');
				//Initialize the SeatScheduler instance with the two elements from the getSplit vector
				// Changes the value from string to int and sets the size of the seats by calling the parametized contructor
				//Got the help of AI to learn how to change from string to vector
				arrange = { stoi(getSplit[0]), stoi(getSplit[1]) };
			}
			//Checks to see if the current line in the file contains the word REPORT
			// Learned from AI on the C++ version of .contains
			else if (line.find("REPORT") != string::npos) {
				//If yes, then the instance from the class calls the function statusReport to report the current status of the seating assignments
				arrange.statusReport();
			}
			//If none of the other statement runs, then the program goes here
			else {
				//And again creates a vector called getSplit and this time uses a '-' delimiter to get the split line and save it into the vector
				vector<string> getSplit = split(line, '-');
				//Checks to see if the first half of the line saved in the vector contains the word ENTER
				if (getSplit[0] == "ENTER") {
					//If yes, then by inputting the second half of the line, the class instance calls the function enterCustomer
					arrange.enterCustomer(getSplit[1]);
				}
				//Otherwise, checks to see if the first half of the line contains the word EXIT
				else if (getSplit[0] == "EXIT") {
					//If yes, then similarly again, the second half of the line is inputted into a function exitCustomer and gets called by the class instance
					arrange.exitCustomer(getSplit[1]);
				}
				
			}
		}
		file.close();
	}
	else {
		cout << "Error opening file.." << endl;
	
	}

	


	return 0;
}