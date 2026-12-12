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

void PrintClientRecord(sClient Client) {
    cout << "|  " << setw(10) << left << Client.AccountNumber;
    cout << "|  " << setw(15) << left << Client.Pincode;
    cout << "|  " << setw(40) << left << Client.Name;
    cout << "|  " << setw(12) << left << Client.Phone;
    cout << "|  " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector <sClient> vClient) {
    cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";
    cout << "\n______________________________________________________";
    cout << "_________________________________________\n" << endl;

    cout << "|  " << left << setw(15) << "Account Number";
    cout << "|  " << left << setw(10) << "Pin Code";
    cout << "|  " << left << setw(40) << "Client Name";
    cout << "|  " << left << setw(12) << "Phone";
    cout << "|  " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n" << endl;

    for (sClient Client : vClient) {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "\n______________________________________________________";
    cout << "_________________________________________\n" << endl;
}

int main() {
    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    PrintAllClientsData(vClients);
    return 0;
}
