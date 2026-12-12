//
// Created by User on 6/11/26.
//
#include <iostream>
#include <string>
#include <vector>
using namespace std;



string JoinString(vector<string> vString, string delim) {
    string s1 = "";
    for (string &s : vString) {
        s1 = s1 + s + delim;
    }
    return s1.substr(0, s1.length() - delim.length() );
}



int main() {
    vector<string> vString = {"Mohammed", "Ahmed", "Hamza", "Ali"};
    cout << "\nVector After join: \n";
    cout << JoinString(vString, " ");

}