#pragma once

#include <vector>
#include "Person.h"
#include "AuxiliaryLib.h"

class Student : public Person {
private:
	string studentID;
	int satScore;
	vector<string> listOfColleges;
	bool acceptedStatus = false;
	

public:
	// Default constructor
	Student(string newID = "Null", int newSat = -1, string newFirst = "Null", string newMiddle = "Null", string newLast = "Null", string newSSN = "Null")
		: Person(newFirst, newMiddle, newLast, newSSN) {
		studentID = newID;
		satScore = newSat;
	}

	// Getters
	string getStudentID() const { return studentID; }
	int getSATScore() const{ return satScore; }
	vector<string> getListOfColleges() const { return listOfColleges; }
	bool getAcceptedStatus() const { return acceptedStatus; }

	// Setters
	void setStudentID(string newID) { studentID = newID; }
	void setSATScore(int newSAT) { satScore = newSAT; }
	void setListOfColleges(const vector<string> &newListOfColleges) { 
		listOfColleges = newListOfColleges;
	}
	void setAcceptedStatus(bool status){ acceptedStatus = status; }
	

	// Overloaded << operator
	friend ostream& operator<<(ostream& os, const Student& student) {
		os << "First Name: " << student.getFirstName() << "\n"
			<< "Middle Name: " << student.getMiddleName() << "\n"
			<< "Last Name: " << student.getLastName() << "\n"
			<< "ID: " << student.studentID <<  "\n"
			<< "SAT score: " << student.satScore << "\n"
			<< "Social Security Number: " << student.getSSN() << "\n";

		os << "Colleges applied: ";

		for (int index = 0; index < student.listOfColleges.size(); ++index) {
			cout << student.listOfColleges[index] << " ";
		}

		return os;
	}

	// Overloaded >> operator for File
	friend ifstream& operator>>(ifstream& ifs, Student& student) {
		
		if (!ifs.good() || ifs.peek() == EOF) { 
			ifs.setstate(ios::failbit);
			return ifs;
		}
		
		string firstName, middleName, lastName, socialSecurityN, college;
		char lastPound;

		ifs >> ws; getline(ifs, firstName, ';');
		removeExtra(firstName);
		student.setFirstName(firstName);

		ifs >> ws; getline(ifs, middleName, ';');
		removeExtra(middleName);
		student.setMiddleName(middleName);


		ifs >> ws; getline(ifs, lastName, ';');
		removeExtra(lastName);
		student.setLastName(lastName);

		ifs >> student.studentID;


		ifs >> socialSecurityN;
		student.setSSN(socialSecurityN);

		ifs >> student.satScore; ifs >> ws;

		student.listOfColleges.clear();

		while (ifs.peek() != '#') {
			
			getline(ifs, college, ';');
			removeExtra(college);
			student.listOfColleges.push_back(college); ifs >> ws;
		}
		
		ifs >> lastPound;
		
		return ifs;
	}
};