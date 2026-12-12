// //
// // Created by User on 6/11/26.
// //

#include <iostream>
#include <string>
#include <vector>
using namespace std;


string ReplaceWord(string s1, string WordToReplace, string RelaceTo) {
    int pos = s1.find(WordToReplace);
    while (pos != std::string::npos) {
        s1 = s1.replace(pos, WordToReplace.length(), RelaceTo);
        pos = s1.find(WordToReplace);
    }
    return s1;
}

int main() {
    string s1 = "Welcome to Jordan, Jordan is a nice country!\n";
    string strToReplace = "Jordan";
    string ReplaceTo = "USA";

    cout << "\nOriginal String:\n" << s1;
    cout << "\nString After Replacement:\n";
    cout << ReplaceWord(s1, strToReplace, ReplaceTo);
}