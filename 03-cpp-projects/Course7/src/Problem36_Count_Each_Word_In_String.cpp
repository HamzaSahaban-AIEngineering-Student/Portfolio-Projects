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

short Count_Words(string s1) {
    string delim = " ";
    short count = 0;
    short position = 0;
    string sWord;
    while ((position = s1.find(delim)) != std::string::npos) {
        sWord = s1.substr(0, position);
        if (sWord != " ") {
            count++;
        }
        s1.erase(0, position + delim.length());
    }
    if (s1 != " ") {
        count++;
    }
    return count;
}


int main() {
    string s1 = ReadStirng();
    cout << "The number of words in ur string: ";
    cout << Count_Words(s1);
    return 0;
}