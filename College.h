#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "AuxiliaryLib.h"
#include "Student.h"
using namespace std;

class College {
private:
	string collegeName;
	string collegeID; // changed it so I can read ids starting in 0
	int collegeCapacity, relativeCapacity;
	vector<Student> studentsAccepted;

public:
	// Constructor
	College(string newName = "N/A", string newID = "-1", int newCapacity = 0) {
		collegeName = newName;
		collegeID = newID;
		collegeCapacity = newCapacity;
		relativeCapacity = collegeCapacity;
	}

	// Getters
	string getCollegeName()const { return collegeName; }
	string getCollegeId()const { return collegeID;}
	int getCollegeCapacity()const { return collegeCapacity;}
	vector<Student> getStudentsAccepted() { return studentsAccepted; }

	// Setters
	void setCollegeName(string newName) { collegeName = newName; }
	void setCollegeID(string newID) { collegeID = newID; }
	void setCollegeCapacity(int newCapacity) { collegeCapacity = newCapacity; }

	
	bool acceptStudent(  Student& student) {

		if (relativeCapacity > 0 || studentsAccepted[studentsAccepted.size() - 1].getSATScore() == student.getSATScore()) {
			
			studentsAccepted.push_back(student);
			--relativeCapacity;
			
			student.setAcceptedStatus(true);
		}

		return student.getAcceptedStatus();
	}

	// Overloaded << operator
	friend ostream& operator<<(ostream& os, const College& college) {
		os << "Institution Name: " << college.collegeName << "\n"
			<< "ID: " << college.collegeID << "\n"
			<< "Capacity: " << college.collegeCapacity << "\n";

		os << "Students Accepted: \n";

		for (const Student& student : college.studentsAccepted)
			os << student.getFirstName() << " " << student.getLastName() << "   ";
		
		return os;
	}
	
	// Overloaded >> for file
	friend ifstream& operator>>(ifstream& ifs, College& college) {
		
		ifs >> college.collegeID >> college.collegeCapacity;
		college.relativeCapacity = college.collegeCapacity;

		ifs >> ws;
		getline(ifs, college.collegeName);

		removeExtra(college.collegeName);

		return ifs;
	}
};
