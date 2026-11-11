//
// Created by User on 2/11/26.
//
#include <iostream>
#include <string>
using namespace std;

string ReadStirng() {
    string StringFromTheUser;
    cout << "Please Enter Your String?\n";
    getline(cin, StringFromTheUser);
    return StringFromTheUser;
}

void Print_Each_Word_In_String(string s1) {
    string delim = " ";
    cout << "\nYour string words are: \n\n";
    short position = 0;
    string sWord;
    while ((position = s1.find(delim)) != std::string::npos) {
        sWord = s1.substr(0, position);
        if (sWord != " ") {
            cout << sWord << endl;
        }
        s1.erase(0, position + delim.length());
    }
    if (s1 != " ") {
        cout << s1 << endl;
    }
}

int main() {
    Print_Each_Word_In_String(ReadStirng());
    return 0;
}