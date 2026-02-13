#pragma once

#include <iostream>
#include <fstream>
#include <string>
using namespace std;


void removeExtra(string& myString) {
    if (myString.empty())
        return;

    int index;

    for (index = static_cast<int>(myString.length()) - 1; index >= 0 && (myString[index] == ' ' || myString[index] == '\t' || myString[index] == '.'); --index) {}

    if (index != myString.length() - 1) {
        myString.resize(index + 1, '\0');
    }

}

void addExtension(string& myString) {

    int index;


    for (index = static_cast<int>(myString.length()) - 1; index >= 0 && myString[index] != '.'; --index) {}

    if (index < 0) {
        myString.append(" OUT.txt");
    }
}

string connectFile(ifstream& userInputStream) {
    string filename;

    cin >> ws; getline(cin, filename);
    removeExtra(filename);

    userInputStream.open(filename);

    while (userInputStream.fail()) {
        system("color B1");

        cout << "\a"
            << "Could not open input file \"" << filename << "\" \n"
            << "Please provide a different file name: ";

        cin >> ws; getline(cin, filename);
        removeExtra(filename);

        userInputStream.open(filename);
    }
    system("color E1");

    return filename;
}

string connectFile(ofstream& userOutputStream) {
    string filename;

    cin >> ws; getline(cin, filename);
    removeExtra(filename);
    addExtension(filename);

    userOutputStream.open(filename);

    while (userOutputStream.fail()) {
        system("color B1");

        cout << "\a"
            << "Could not open Output file \"" << filename << "\" \n"
            << "Please provide a different file name: ";

        cin >> ws; getline(cin, filename);
        removeExtra(filename);
        addExtension(filename);

        userOutputStream.open(filename);
    }
    system("color E1");

    return filename;
}
