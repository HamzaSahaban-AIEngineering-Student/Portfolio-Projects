//
// Created by User on 4/12/26.
//
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct sClient {
    string AccountNumber;
    string Pincode;
    string Name;
    string Phone;
    double AccountBalance;
};

vector<string> SplitString(string S1, string Delim) {
    vector<string> vString;
    short position = 0;
    string sWord;
    while ((position =  S1.find(Delim)) != std::string::npos) {
        sWord = S1.substr(0, position);
        if (sWord != "") {
            vString.push_back(sWord);
        }
        S1.erase(0, position + Delim.length());
    }
    if (S1 != "") {
        vString.push_back(S1);
    }
    return vString;
}


sClient ConvertLineToRecord(string Line, string Separator = "#//#") {
    sClient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Separator);
    Client.AccountNumber = vClientData[0];
    Client.Pincode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]); // casting string to double
    return Client;
}

void PrintClientRecord(sClient Client) {
    cout << "\n\nThe following is the extracted client record: \n";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.Pincode;
    cout << "\nName           : " << Client.Name;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;

}

int main() {
    string stLine = "A150#//#1234#//#HAMZA A H SHABAN#//#784953#//#1000.0000";
    cout << "\nLine Record is: \n" << stLine;
    sClient Client = ConvertLineToRecord(stLine);
    PrintClientRecord(Client);
    return 0;
}