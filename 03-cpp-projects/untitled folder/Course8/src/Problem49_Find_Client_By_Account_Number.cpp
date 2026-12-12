//
// Created by User on 4/12/26.
//
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
const std::string ClientsFileName = "../src/Clients.txt";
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

vector<sClient> LoadClientsDataFromFile(string FileName) {
    vector<sClient> vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read mode lah
    if (MyFile.is_open()) {
        string Line;
        sClient Client;
        while (getline(MyFile, Line)) {
            Client = ConvertLineToRecord(Line);
            vClient.push_back(Client);
        }
        MyFile.close();
    }
    return  vClient;
}

void PrintClientCard(sClient Client) {
    cout << "\nThe following are the client's Details:\n";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.Pincode;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nName           : " << Client.Name;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool FindClientByAccountNumber(string AccountNumber, sClient &Client)  {
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    for (sClient C : vClients) {
        if (C.AccountNumber == AccountNumber) {
            Client = C;
            return true;
        }
    }
    return false;

}

string ReadAccountNumber() {
    string AccountNumber = "";
    cout << "\nPlease Enter Account Number? ";
    cin >> AccountNumber;
    return AccountNumber;
}

int main() {
    sClient Client;
    string AccountNumber = ReadAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, Client)) {
        PrintClientCard(Client);
    }else {
        cout << "\nClient With Account Number (" << AccountNumber << ") not found!\n";
    }
    return 0;
}
