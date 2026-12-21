//
// Created by User on 19/12/26.
//
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct stDate {
    short Year;
    short Month;
    short Day;
};

vector<string> splitString(string s1, string delim) {
    vector<string> vString;
    short pos = 0;
    string sWord;
    while ((pos = s1.find(delim)) != std::string::npos) {
        sWord = s1.substr(0, pos);
        if (sWord != "") {
            vString.push_back(sWord);
        }
        s1.erase(0, pos + delim.length());
    }
    if (s1 != "") {
        vString.push_back(s1);
    }
    return vString;
}

string DateToString(stDate Date) {
    return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}

stDate StringToDate(string sDate, string delim = "/") {
    stDate Date;
    vector<string> vDate;
    vDate = splitString(sDate, "/");
    Date.Day = stoi(vDate[0]);
    Date.Month = stoi(vDate[1]);
    Date.Year = stoi(vDate[2]);
    return Date;

}

string ReadStringDate(string Message) {
    string DateString;
    cout << Message;
    getline(cin >> ws, DateString);
    return DateString;
}

int main() {
    string DateString = ReadStringDate("\nPlease enter date dd//mm/yyyy? ");
    stDate Date = StringToDate(DateString);

    cout << "\nDay: " << Date.Day;
    cout << "\nMonth: " << Date.Month;
    cout << "\nYear: " << Date.Year;

    cout << "\nYou entered: " << DateToString(Date) << endl;
    return 0;
}