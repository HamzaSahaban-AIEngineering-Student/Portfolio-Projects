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

sClient ReadNewClient() {
    sClient Client;
    cout << "Enter Account Number? ";
    getline(cin, Client.AccountNumber);
    cout << "Enter PinCode? ";
    getline(cin, Client.Pincode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#") {
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.Pincode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}


int main() {
    cout << "\nPlease Enter Client Data: \n\n";
    sClient Client;
    Client = ReadNewClient();
    cout << "\n\nClient Record For Saving is: \n";
    cout << ConvertRecordToLine(Client);
    system("pause>0");
    return 0;
}