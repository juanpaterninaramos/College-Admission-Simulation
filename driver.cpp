#include <string>
#include <vector>
#include "AuxiliaryLib.h"
#include "Person.h"
#include "Student.h"
#include "College.h"
using namespace std;


void sortStudents(vector<Student>& students);
void writeReport(const vector<College>& colleges, const vector<Student>& students, ostream& os = cout);
void loadInfo(vector<Student>& students, ifstream& userInputStream);
void loadInfo(vector<College>& colleges, ifstream& userInputStream);
void acceptanceProcess(vector<Student>& students, vector<College>& colleges);

int main() {
	system("color E1");
	system("title driver");


	string inputFilename, outputFilename, fileTitle;
	ifstream userInputStream;
	ofstream userOutputStream;
	Student student;
	College college;
	vector<Student> students;
	vector<College> colleges;

	// Getting students from input File
	cout << "\nWhat file contains your Students' data: ";
	inputFilename = connectFile(userInputStream);
	cout << "Input file \"" << inputFilename << "\" successfully opened \n\n";

	loadInfo(students, userInputStream);
	userInputStream.close();

	// Sort Students based on their SAT Scores
	sortStudents(students);

	// Getting Colleges from input File
	cout << "\nWhat file contains your Colleges' data: ";
	inputFilename = connectFile(userInputStream);
	cout << "Input file \"" << inputFilename << "\" successfully opened \n\n";

	loadInfo(colleges, userInputStream);
	userInputStream.close();

	// Acceptance proccess 
	acceptanceProcess(students, colleges);

	// Writing Acceptance report to file and console
	cout << "\nTo what file do you want to write the acceptance results: ";
	outputFilename = connectFile(userOutputStream);

	cout << "Input file \"" << outputFilename << "\" successfully opened \n\n";

	writeReport(colleges, students);
	writeReport(colleges, students, userOutputStream);
	userOutputStream.close();

	system("pause");
	return 0;
}

void sortStudents(vector<Student>& students) {
	Student maxSatStudent;
	int maxIndex;

	for (int start = 0; start < students.size(); start++) {
		maxSatStudent = students[start];
		maxIndex = start;

		for (int index = start + 1; index < students.size(); index++) {
			if (students[index].getSATScore() > maxSatStudent.getSATScore()) {
				maxSatStudent = students[index];
				maxIndex = index;
			}
		}

		students[maxIndex] = students[start];
		students[start] = maxSatStudent;

	}
}

void writeReport(const vector<College>& colleges, const vector<Student>& students, ostream& os) {

	for (College college : colleges) {
		os << college.getCollegeName() << " (capacity " << college.getCollegeCapacity() << ") accepted student list: \n";

		for (Student student : college.getStudentsAccepted()) {
			os << student.getStudentID() << "     " << student.getFirstName() << " " << student.getMiddleName() << " " << student.getLastName() << "      " << student.getSATScore() << "\n";
		}
	}

	os << "\nStudents NOT ACCEPTED ANYWHERE:\n";

	for (const Student& student : students) {
		if (!student.getAcceptedStatus())
			os << student.getStudentID() << "     " << student.getFirstName() << " " << student.getMiddleName() << " " << student.getLastName() << "      " << student.getSATScore() << "\n";
	}
}

void loadInfo(vector<Student>& students, ifstream& userInputStream) {
	string fileTitle;
	Student student;

	getline(userInputStream, fileTitle);

	while (userInputStream >> student)
		students.push_back(student);
}

void loadInfo(vector<College>& colleges, ifstream& userInputStream) {
	string fileTitle;
	College college;

	getline(userInputStream, fileTitle);

	while (userInputStream >> college)
		colleges.push_back(college);
}

void acceptanceProcess(vector<Student>& students, vector<College>& colleges) {
	for (Student& student : students) {
		vector<string> collegesApplied = student.getListOfColleges();

		for (int index1 = 0; index1 < collegesApplied.size(); index1++) {
			for (int index2 = 0; index2 < colleges.size(); index2++) {

				if (collegesApplied[index1] == colleges[index2].getCollegeName() && !student.getAcceptedStatus()) {
					colleges[index2].acceptStudent(student);
				}
			}
		}
	}
}