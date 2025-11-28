//Is the .h file for the class SeatAssigner
#include "SeatAssigner.h"

//This is the default constructor
SeatAssigner::SeatAssigner() {
	//Initializes name to an empty quotation mark
	name = "";
	//Initializes seatNumber to 0
	seatNumber = 0;
}

//This is the parametized constructor which takes in an string and int parameter
SeatAssigner::SeatAssigner(string n, int s) {
	//name gets set as the passed in n
	name = n;
	//seatNumber gets set as the passed in s
	seatNumber = s;
}

//This is the getter for the name variable
string SeatAssigner::getName() {
	//Return name to the user
	return name;
}

//This is the setter for the name variable
void SeatAssigner::setName(string n) {
	//Set name to the passed in n
	name = n;
}

//This is the getter for the seatNumber
int SeatAssigner::getSeatNum() {
	//Returns the seatNumber to the user
	return seatNumber;
}

//This is the setter for the seatNumber
void SeatAssigner::setSeatNum(int s) {
	//Sets the seatNumber to the passed in s
	seatNumber = s;
}





