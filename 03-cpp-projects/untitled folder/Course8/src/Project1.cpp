//
// Created by User on 7/12/26.
//
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
const std::string ClientsFileName = "../src/Clients.txt";
using namespace std;
void ShowMainMenu();

enum enMainMenuOptions {
    eListClients = 1,
    eAddNewClient = 2,
    eDeleteClient = 3,
    eUpdateClient = 4,
    eFindClient = 5,
    eExit = 6
};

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




bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {
    vector<sClient> vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // read mode
    if (MyFile.is_open()) {
        string Line;
        sClient Client;
        while (getline(MyFile, Line)) {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber) {
                MyFile.close();
                return true;
            }
            vClient.push_back(Client);
        }
        MyFile.close();
    }
    return false;
}

sClient ReadNewClient() {
    sClient Client;
    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);
    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName)) {
        cout << "\nClient With [" << Client.AccountNumber << "] already exists, Enter another account number!";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter PinCode? ";
    getline(cin, Client.Pincode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;
    return Client;
}

void GoBackToMainMenu() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\nPress Enter to go back to the main menu...";
    cin.get();
    ShowMainMenu();
}

short ReadMainMenuOptions() {
    cout << "Choose what do you want to do? [1 to 6]? ";
    short choice = 0;
    cin >> choice;
    return choice;
}


void PrintClientRecordLine(sClient Client) {
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(12) << left << Client.Pincode;
    cout << "| " << setw(30) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen() {
    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    cout << "\n\t\t\t\t\tClient List(" << vClients.size() << ") Client(s).";
    cout << "\n________________________________________________________";
    cout << "____________________________________________\n" << endl;

    cout << "| " << left << setw(15) << "Account Number";
    cout << "|  " << left << setw(11) << "Pin Code";
    cout << "|  " << left << setw(29) << "Client Name";
    cout << "|  " << left << setw(11) << "Phone";
    cout << "|  " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________";
    cout << "________________________________________\n" << endl;
    if (vClients.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In The System:(";
    }else {
        for (sClient Client : vClients) {
            PrintClientRecordLine(Client);
            cout << endl;
        }
    }
    cout << "\n________________________________________________";
    cout << "_______________________________________\n\n";
}

void AddDataLineToFile(string FileName, string stDataLine) {
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open()) {
        MyFile << stDataLine << endl;
        MyFile.close();
    }
}

void AddNewClient() {
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients() {
    char AddMore = 'Y';
    do {
        cout << "Add New Client: \n\n";
        AddNewClient();
        cout << "\nClient Added Successfully, do you want to add more clients Y/N ?";
        cin >> AddMore;

    }while (toupper(AddMore) == 'Y');
}

void ShowAddNewClientScreen() {
    cout << "\n___________________________________________\n";
    cout << "\tAdd New Client Screen";
    cout << "\n___________________________________________\n";
    AddNewClients();
}

string ReadClientAccountNumber() {
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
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

bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient> &vClients) {
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want to delete this client? y/n? ";
        cin >> Answer;
        if (tolower(Answer) == 'y') {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveClientsataToFile(ClientsFileName, vClients);
            // Refresh Clients
            vClients = LoadClientsDataFromFile(ClientsFileName);
            cout << "\n\nClient Deleted successfully.\n";
            return true;
        }
    }else {
        cout << "\n\nClient not found";
        return false;
    }
    return false;
}

void ShowDeleteClientsScreen() {
    cout << "\n------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n------------------------------\n";

    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClient);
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

void ShowUpdateClientsScreen() {
    cout << "\n------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n------------------------------\n";
    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowFindClientScreen() {
    cout << "\n--------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n---------------------------\n";

    vector<sClient> vClient = LoadClientsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        PrintClientCard(Client);
    }else {
        cout << "\nClient With Account Number[" << AccountNumber << "] is not found!:(";
    }
}

void ShowEndScreen() {
    cout << "\n------------------------------\n";
    cout <<"\tProgram Ends :-)";
    cout << "\n-------------------------------\n";
}

void PerformMainMenuOption(enMainMenuOptions MainMenuOption) {
    switch (MainMenuOption) {
        case enMainMenuOptions::eListClients: {
            system("clear");
            ShowAllClientsScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eAddNewClient: {
            system("clear");
            ShowAddNewClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eDeleteClient: {
            system("clear");
            ShowDeleteClientsScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eUpdateClient: {
            system("clear");
            ShowUpdateClientsScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eFindClient: {
            system("clear");
            ShowFindClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eExit: {
            system("clear");
            ShowEndScreen();
            GoBackToMainMenu();
            break;
        }
    }
}

void ShowMainMenu() {
    system("clear");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Exit.\n";
    cout << "===========================================\n";
    PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOptions());
}

int main() {
    ShowMainMenu();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Press Enter to continue...";
    std::cin.get();
    return 0;
}