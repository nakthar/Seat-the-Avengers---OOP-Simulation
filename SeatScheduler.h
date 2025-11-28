//These are the header files for the class SeatScheduler
#pragma once
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include "SeatAssigner.h"
using namespace std;

//This is the class SeatScheduler
class SeatScheduler
{
	//These are the private variables/instances of this class
private:
	//A queue that was created to manage regular customers in the order they arrive
	queue<string> regularQueue;
	//A queue that was created to manage avengers in the order they arrive 
	queue<string> avengerQueue;

	//A stack that was created to track the number of available seats for the regular customer s
	stack<int> regularStack;
	//A stack that was created to track the number of available seats for the avengers 
	stack<int> avengerStack;

	//Contains the total size of the seats allocated for the regular customer
	int regularSeatSize;
	//Contains the total size of the seats allocated for the avengers
	int avengerSeatSize;

	//A vector was created using the instance of a class called SeatAssigner
	//Stores the seat assignment for each customer
	//Used the help of AI to understand how to do a pair vector
	vector <SeatAssigner> seat;

	//These are the public methods of this class
public:
	//This is the default contructor
	SeatScheduler();
	//This is the parametized constructor
	SeatScheduler(int, int);

	//This function enables an avenger to be seated if a seat is available (for either avenger or regular seat)
	string enterAvenger(string);
	//Enables a regular customer to be seated if a seat is available
	string enterRegular(string);

	//This function is the enterAvenger and enterRegular gets called, enabling for both avenger and regular to be able to get seats (if available)
	//Seats get updated everytime a new customer enters
	void enterCustomer(string);
	//This funciton is where seats gets updated everytime an avenger or regular customers leaves
	void exitCustomer(string);

	//This returns the seat number of customer based on their name (from the seat vector)
	int getVectorSeat(string);
	//This is where a seat assignment gets deleted from the vector
	void deleteSeat(string);

	//Prints out a summary of the current seat assignments, customer in lines and available seats
	void statusReport();

	//Part of the statusReport, is where the current number of available seats available gets printed out
	void printStack(stack<int>);
	//Part of the statusReport, is where the current number of customers (avenger or regular) in line gets printed out
	void printQueue(queue<string>);

	//Is the getter for the private variable regularSeatSize
	//Returns the current size for the regular seat
	int getRegularSeatSize();
	//Is the setter for the private variable regularSeatSize
	//Enables the user to set or change the current size
	void setRegularSeatSize(int);

	//Is the getter for the private variable avengerSeatSize
	//Returns the current size for the avenger seat
	int getAvengerSeatSize();
	//Is the setter for the private variable avengerSeatSize
	//Enables the user to set or change the current size
	void setAvengerSeatSize(int);
};

