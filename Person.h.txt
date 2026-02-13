#pragma once

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Person {
private:
	string firstName;
	string middleName;
	string lastName;
	string socialSecurityN;

public:
	// Default Constructor
	Person(string newFirst = "Null", string newMiddle = "Null", string newLast = "Null", string newSSN = "Null") {
		firstName = newFirst;
		middleName = newMiddle;
		lastName = newLast;
		socialSecurityN = newSSN;
	}

	// Getters
	string getFirstName()const { return firstName; }
	string getMiddleName()const { return middleName; }
	string getLastName()const { return lastName; }
	string getSSN()const { return socialSecurityN; }

	// Setters
	void setFirstName(string newFirst) { firstName = newFirst; }
	void setMiddleName(string newMiddle) { middleName = newMiddle; }
	void setLastName(string newLast) { lastName = newLast; }
	void setSSN(string newSSN) { socialSecurityN = newSSN; }


	// Overloaded << operator
	friend ostream& operator<<(ostream& os, const Person& person) {
		os << "First Name: " << person.firstName << "\n"
			<< "Middle Name: " << person.middleName << "\n"
			<< "Last Name: " << person.lastName << "\n"
			<< "Social Security Number: " << person.socialSecurityN;

		return os;
	}

	// Overloaded >> operator for File
	friend ifstream& operator>>(ifstream& ifs, Person& person) {
		
		ifs >> person.firstName >> person.middleName >> person.lastName >> person.socialSecurityN;

		return ifs;
	}

	// Overloaded >> operator for Console
	friend istream& operator>>(istream& is, Person& person) {
		cout << "Enter the Person's First Name: ";
		is >> person.firstName;

		cout << "Enter the Person's Middle Name: ";
		is >> person.middleName;

		cout << "Enter the Person's Last Name: ";
		is >> person.lastName;

		cout << "Enter the Person's Social Security Number: ";
		is >> person.socialSecurityN;

		return is;
	}




};