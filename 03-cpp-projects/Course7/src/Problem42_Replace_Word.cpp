//
// Created by User on 6/11/26.
//

#include <string>
#include <iostream>
#include <vector>
using namespace std;



string ReplaceWord(string s1, string wordToReplace, string replaceTo) {
    short pos = s1.find(wordToReplace);
    while (pos != std::string::npos) {
        s1 = s1.replace(pos, wordToReplace.length(), replaceTo);
        pos = s1.find(wordToReplace);
    }
    return s1;
}


int main() {
    string s1 = "Welcom to Jordan, Jordan is a nice country!\n";
    string strToReplace = "Jordan";
    string ReplaceTo = "USA";

    cout << "\nOriginal String:\n" << s1;
    cout << "\nString After Replacement:\n";
    cout << ReplaceWord(s1, strToReplace, ReplaceTo); 
}