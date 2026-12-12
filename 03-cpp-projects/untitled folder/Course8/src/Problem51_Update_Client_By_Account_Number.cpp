//
// Created by User on 4/12/26.
//
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

const std::string ClientsFileName = "../src/Clients.txt";
using namespace std;


struct sClient {
    string AccountNumber;
    string Pincode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarforDelete = false;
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

string ConvertRecordToLine(sClient Client, string Seperator = "#//#") {
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.Pincode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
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

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient &Client)  {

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

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<sClient> &vClient) {
    for (sClient& C : vClient) {
        if (C.AccountNumber == AccountNumber) {
            C.MarforDelete = true;
            return true;
        }
    }
    return false;
}

vector<sClient> SaveClientsataToFile(string FileName, vector<sClient> vClient) {
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite
    string DataLine;
    if (MyFile.is_open()) {
        for (sClient C : vClient) {
            if (C.MarforDelete == false) {
                // we only write records that are not marked for delete.
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
    return vClient;
}

sClient ChangeClientRecord(string AccountNumber) {
    sClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.Pincode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;
    return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient> &vClient) {
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (tolower(Answer) == 'y') {
            for (sClient& C : vClient) {
                C = ChangeClientRecord(AccountNumber);
                break;
            }
        }
        SaveClientsataToFile(ClientsFileName, vClient);
        vClient = LoadClientsDataFromFile(ClientsFileName);
        cout << "\n\nClient Updated Successfully. ";
        return true;
    }else {
        cout << "\n\nClient with Account Number (" << AccountNumber << ") is not Found !";
        return false;
    }
}

int main() {
    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
    return 0;
}
