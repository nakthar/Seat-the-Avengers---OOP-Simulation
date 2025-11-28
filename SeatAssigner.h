//These are the header files
#pragma once
#include <string>
using namespace std;

//This is the class named SeatAssigner
//It is through this class that a seat assignment gets saved into a vector in SeatScheduler
class SeatAssigner
{
	//These are the private variables 
private:
	//A string named name
	string name;
	//And a int named seatNumber
	int seatNumber;

	//These are the public methods for this class
public:
	//This is the default constructor for this class
	SeatAssigner();
	//This is the parametized constructor for this class
	SeatAssigner(string, int);
	//This is the getter for the variable name
	string getName();
	//This is the setter for the variable name
	void setName(string);
	//This is the getter for the variable seatNumber
	int getSeatNum();
	//This is the setter for the variable seatNumber
	void setSeatNum(int);
};

