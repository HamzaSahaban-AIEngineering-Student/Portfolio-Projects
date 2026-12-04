//
// Created by User on 4/12/26.
//
#include <iostream>
#include <string>
using namespace std;

string RemovePunctuations(string s1) {
    string s2 = "";
    for (int i = 0; s1[i] != '\0'; i++) {
        if (!ispunct(s1[i])) {
            s2 += s1[i];
        }
    }
    return s2;
}

int main() {
    string s1 = "Hello, Welcome To Jordan, Jordan is a Nice Country; it's amazing\n";
    cout << "Original String:\n" << s1;
    cout << "\n\nPuancuations Removed:\n" << RemovePunctuations(s1);
}