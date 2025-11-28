//Is the .h file for the class SeatScheduler
#include "SeatScheduler.h"

//The default constructor for this class
SeatScheduler::SeatScheduler() {
	//Initializes regularSeatSize to 0
	regularSeatSize = 0;
	//Initializes avengerSeatSize to 0
	avengerSeatSize = 0;
}

//This is the paramtized constructor which takes in two int paramater
SeatScheduler::SeatScheduler(int regularSeat, int avengerSeat) {
	//Sets the private variable regularSeatSize to the passed in parameter regularSeat
	regularSeatSize = regularSeat;
	//Sets the private varibles avengerSeatSize to the passed in parameter avengerSeat
	avengerSeatSize = avengerSeat;

	//A forloop runs using the regularSeatSize as the size
	for (int i = regularSeatSize; i > 0; i--) {
		//Pushes in the number into the regularStack in reverse (i.e 4, 3, 2, 1)
		regularStack.push(i);
	}
	//A forloop runs using the avengerSeatSize plus the regularSeatSize as the size
	//Decrements and runs as long as the number is greater than the regularSeatSize
	for (int i = avengerSeatSize + regularSeatSize; i > regularSeatSize; i--) {
		//Pushes in numbers into the avengerStack in reverse (i.e 7, 6, 5)
		avengerStack.push(i);
	}
}

//This is the function which enables an avenger to be seated (based on the passed in name) into any available avenger or regular seats
string SeatScheduler::enterAvenger(string name) {
	//A local string variable named savedName is created
	string savedName;
	//A local int variable named seatNumber is created and set to 0
	int seatNumber = 0;
	//Checks to see if an avenger seat is available
	if (!avengerStack.empty()) {
		//Is yes, then it checks to see if an avenger is in line 
		if (!avengerQueue.empty()) {
			//If yes, then the value at the front of the avengerQueue gets saved into savedName
			savedName = avengerQueue.front();
			//And then that queue gets popped
			avengerQueue.pop();
		}
		//This runs if there is no one in line
		else {
			//The passed in name gets saved into savedName
			savedName = name;
		}
		//The value at the top of the avengerStack gets saved into seatNumber
		seatNumber = avengerStack.top();
		//And then that value gets popped off the stack
		avengerStack.pop();
	}
	//Checks to see if there are any regular seats available if the avenger seats are full
	else if (!regularStack.empty()) {
		//If yes, then it checks to see if any avenger is in line
		if (!avengerQueue.empty()) {
			//If yes, then again, the name of the person in line gets saved into savedName
			savedName = avengerQueue.front();
			//The name of the person gets crossed off the line
			avengerQueue.pop();
		}
		//And should there be no one in line
		else {
			//Then the passed in string name gets saved into saveName
			savedName = name;
			//The seat currently available at the top of the stack gets saved into savedNumber
			seatNumber = regularStack.top();
			//The seat number then gets crossed off the stack
			regularStack.pop();
		}
	}
	//Should the seats for both avengers and regular customer be full
	else {
		//Then the passed in name gets push into the queue
		avengerQueue.push(name);
	}
	//This checks to see if anything has been saved into savedName
	if (!savedName.empty()) {
		//If yes, then the name and the seat number gets saved into a vector
		seat.push_back(SeatAssigner(savedName, seatNumber));
	}
	//Return the value of teh savedName
	return savedName;
}

//This is the function which enables an regular customer to be seated into any available regular seats
string SeatScheduler::enterRegular(string name) {
	//Again, we have a string local variable savedName
	string savedName;
	//And an int local variable seatNumber which is set to 0
	int seatNumber = 0;
	//Checks to see if a regular seat is available
	if (!regularStack.empty()) {
		//If yes, then it checks to see if any regular customer is in line
		if (!regularQueue.empty()) {
			//If yes, then the name of the custoer in front of the line gets saved into savedName
			savedName = regularQueue.front();
			//And then that name gets crossed/popped of the queue
			regularQueue.pop();
		}
		//If there is no customer in line
		else {
			//Then the passed in string name gets saved into savedName
			savedName = name;
		}
		//Saves the seat number at the top of the stack into seatNumber
		seatNumber = regularStack.top();
		//Crosses out the number of that seat number off the stack
		regularStack.pop();
	}
	//Should no seat be available
	else {
		//Then that name of that customer gets pushed into the queue
		regularQueue.push(name);
	}
	//Again, checks to see if anything is saved into savedName
	if (!savedName.empty()) {
		//If yes, then the name and seat number gets saved into the seat vector
		seat.push_back(SeatAssigner(savedName, seatNumber));
	}
	//Returns savedName
	return savedName;
}

//This is the overall function which enables both avenger and regular customer to be seated (if any available seat)
void SeatScheduler::enterCustomer(string name) {
	//First checks to see if the customer is an avenger
	if (name.find("*") != string::npos) {
		//If yes, then the function enterAvenger gets called
		enterAvenger(name);
	}
	//Then it checks to see if it is a regular customer
	else if (name.find("*") == string::npos) {
		//If yes, then the function enterRegular gets called
		enterRegular(name);
	}
}

//This function updates the seat assignment everytime a customer leaves
void SeatScheduler::exitCustomer(string name) {
	//Again, the two local variable
	//A string named savedName
	string savedName;
	//And an int named seatNumber
	int seatNumber;

	//The passed in name is used to find the seat number through the function getVectorSeat which gets saved into seatNumber
	seatNumber = getVectorSeat(name);
	//Then that seating assignment gets deleted by calling the function deleteSeat()
	deleteSeat(name);

	//First checks to see if the customer is an avenger
	if (name.find("*") != string::npos) {
		//If yes, then it checks to see if the line if empty
		if (avengerQueue.empty()) {
			//If yes, then if the seat is from the avenger stack
			if (seatNumber > regularSeatSize) {
				//Then that seat gets pushed back into that stack
				avengerStack.push(seatNumber);
			}
			//Else if it is from a regular stack
			else {
				//Then it gets pushed back into that stack
				regularStack.push(seatNumber);
			}
		}
	}
	//Then it checks to see if the customer is a regular
	else if (name.find("*") == string::npos) {
		//If yes, then it checks to see if anyone is in line in the either the avengers' or regulars'
		if (regularQueue.empty() || avengerQueue.empty()) {
			//If no, then the seat gets pushed back into the regular stack
			regularStack.push(seatNumber);
		}
	}

	//But should any avenger be in line
	if (!avengerQueue.empty()) {
		//Then the avenger in from of the queue gets saved into savedName
		savedName = avengerQueue.front();
		//And then that avenger gets popped of the queue
		avengerQueue.pop();
	}
	//Then it checks to see if any regular is in line and if any seat is available from the regular
	else if (!regularQueue.empty() && seatNumber <= regularSeatSize) {
		//If yes, then the customer in front of the queue gets saved into savedName
		savedName = regularQueue.front();
		//That customer then gets poppe off the queue
		regularQueue.pop();
		//So does that seat number get popped off the stack
		regularStack.pop();
	}

	//Afterwards, it is checked if anything has been saved into savedName
	if (!savedName.empty()) {
		//If yes, then a seating assignment is saved into the vector
		seat.push_back(SeatAssigner(savedName, seatNumber));
		
	}
}

//This function returns the seat number of a customer based on their name
int SeatScheduler::getVectorSeat(string name) {
	//A forloop is created to run through the seat vector
	for (int i = 0; i < seat.size(); i++) {
		//Checks to see if the passed in name matches with any of the value
		if (seat[i].getName() == name) {
			//If yes, then the seat number of that name gets returned
			return seat[i].getSeatNum();
		}
	}
	//If no match is found, then a -1 is returned
	//Got the help of AI to understand why a -1 should be return if there is only an if statement and nothing outside of it
	return -1;
}

//This function enables a seating assignment to be deleted from the seat vector
void SeatScheduler::deleteSeat(string name) {
	//A forloop is created to run through the seat vector
	for (int i = 0; i < seat.size(); i++) {
		//Checks to see if passed in name matches with any of the name in  the vector
		if (seat[i].getName() == name) {
			//If it does, then that index gets deleted
			seat.erase(seat.begin() + i);
			//Breaks out of the loop afterwards
			break;
		}
	}
}

//This function prints out the status report of the seating assignments along with any available seats and cutomers in line
void SeatScheduler::statusReport() {
	//Follows the example provided for this assignment 
	cout << "SHAWARMA SEATING REPORT" << endl;
	//Checks to see if there is anything saved within the seating vector
	if (seat.size() != 0) {
		//If yes, then a forloop runs through that vector
		for (int i = 0; i < seat.size(); i++) {
			//Then the name and seat of that seating assignment gets printed out
			cout << seat[i].getName() << " is sitting at seat #" << seat[i].getSeatNum() << endl;
		}
	}
	//Follows the example provided
	//Here is where the available seats get printed out
	cout << "AVAILABLE SEATS" << endl;
	//For clarification of what is being printed out
	cout << "            REGULAR SEATS" << endl;
	//Prints out the number of seats available for the regular seats
	printStack(regularStack);
	//Here is where the avenger seats get printed out
	cout << "            AVENGER SEATS" << endl;
	//Prints out the number of available seats for the avenger seats
	printStack(avengerStack);
	//Here is where the name of the customers in line gets printed out
	cout << "Queue Status" << endl;
	//Here is where the name of the regular cutomers in line gets printedo ut
	cout << "            REGULAR QUEUE" << endl;
	//The function printeQueue get called and the name of the customer in line gets printed out
	printQueue(regularQueue);
	//To add a space line
	cout << endl;
	//Here is where the name of the avengers in line gets printed out
	cout << "            AVENGER QUEUE" << endl;
	//printQueue gets called and prints out the name of the avengers in line
	printQueue(avengerQueue);
	//Follows the example provided
	cout << "-----------------------------------" << endl;
}

//This function prints out the seats available 
void SeatScheduler::printStack(stack<int> s) {
	//A local variable named size is created
	int size;
	//A local int stack named s2 is created
	stack <int> s2;
	//size is set to the size for the passed in stack
	size = s.size();
	//Check to see if the passed in stack is empty
	if (!s.empty()) {
		//If no, then the a forloop runs through the stack
		for (int i = 0; i < size; i++) {
			//Prints out the available seat number at the top of the stack
			cout << "                        " << s.top() << endl;
			//An int variable named prev is created and set to the value at the top of the stack
			int prev = s.top();
			//That value gets pushed into the local stack
			s2.push(prev);
			//And then popped of the passed in stack
			s.pop();
		}
		//A another for loop is created to run through the values in the local stack
		for (int i = 0; i < size; i++) {
			//The values of the local stack get pushe into the passed in stack
			s.push(s2.top());
			//And then that value at the top of the local stack gets popped off
			s2.pop();
		}
	}
	//If there is nothing in the passed in stack, then the user is informed that there us no seats available
	else {
		cout << "                        No seats available." << endl;
	}
}

//This function prints out the customer in line
void SeatScheduler::printQueue(queue<string> s) {
	//Again a local variable size is created
	int size;
	//And this time, a local queue named s2 is created
	queue <string> s2;
	//size is again set to the size of the passed in queue
	size = s.size();
	//Checks to see if the passed in queue is empty
	if (!s.empty()) {
		//If no, then a forloop runs through the queue
		for (int i = 0; i < size; i++) {
			//Print out the name of the customer at the front of the queue
			cout << "                        " << s.front() << endl;
			//A local string prev is created to save the name of that customer
			string prev = s.front();
			//And that (prev) gets pushed into the local queue
			s2.push(prev);
			//The name at the front of the queue then gets poppe off
			s.pop();
		}
		//Afterwards, another forloop runs and this time through the local queue
		for (int i = 0; i < size; i++) {
			//Saves the names of the local queue into the passed in queue
			s.push(s2.front());
			//And then pops of name at the front of the queue each time from s2
			s2.pop();
		}
	}
	//If there is nothing found in the passed in queue, then the user is informed that there is no one in line
	else { 
		cout << "                        There is no one waiting..." << endl;
	}
}

//This is the getter function for the regularSeatSize
int SeatScheduler::getRegularSeatSize() {
	//Returns the current value saved in the regularSeatSize
	return regularSeatSize;
}

//This is the setter function for the regularSeatSize
void SeatScheduler::setRegularSeatSize(int size) {
	//regularSeatSize gets set as the passed in size
	regularSeatSize = size;
}

//This is the getter function for the avengerSeatSize
int SeatScheduler::getAvengerSeatSize() {
	//Returns the current value saved in the avengerSeatSize
	return avengerSeatSize;
}

//This is the setter function for the avengerSeatSize
void SeatScheduler::setAvengerSeatSize(int size) {
	//avengerSeatSize gets set as the passed in size
	avengerSeatSize = size;
}


