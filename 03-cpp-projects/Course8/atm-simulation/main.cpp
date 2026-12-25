#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;
const std::string ClientsFileName = "../Clients.txt";


enum enMainMenuOptions {
    eQuickWithdraw = 1,
    eNormalWithdraw = 2,
    eDeposit = 3,
    eCheckBalance = 4,
    eExit = 5
};

struct stClient {
    string AccountNumber;
    string PinCode;
    string name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

void Login();
void GoBackToMainMenu();
void ShowQuickWithdrawScreen();
stClient CurrentClient;

short ReadMainMenuOptions() {
    short choice = 0;
    cout << "Choose what you want to do? [1 - 5]? ";
    cin >> choice;
    return  choice;
}

vector<string> SplitString(string s1, string delim) {
    vector<string> vString;
    short position = 0;
    string sWord;
    while ((position = s1.find(delim)) != std::string::npos) {
        sWord = s1.substr(0, position);
        if (sWord != "") {
            vString.push_back(sWord);
        }
        s1.erase(0, position + delim.length());
    }
    if (s1 != "") {
        vString.push_back(s1);
    }
    return vString;
}

stClient ConvertLineToRecord(string line, string seperator = "#//#") {
    stClient Client;
    vector<string> vClient;
    vClient = SplitString(line, seperator);
    Client.AccountNumber = vClient[0];
    Client.PinCode = vClient[1];
    Client.name = vClient[2];
    Client.Phone = vClient[3];
    Client.AccountBalance = stod(vClient[4]); // we user stod to convert string to double:)
    return Client;
}

string ConvertRecordToLine(stClient Client, string separator = "#//#") {
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + separator;
    stClientRecord += Client.PinCode + separator;
    stClientRecord += Client.name + separator;
    stClientRecord += Client.Phone + separator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

vector<stClient> LoadClientsDataFromAFile(string FileName) {
    vector<stClient> vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in); // reed mode
    if (MyFile.is_open()) {
        string line;
        stClient Client;
        while (getline(MyFile, line)) {
            Client = ConvertLineToRecord(line);
            vClient.push_back(Client);
        }
        MyFile.close();
    }
    return vClient;
}

vector<stClient> SaveCleintsDataToFile(string FileName, vector<stClient> vClient) {
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DataLine;
    if (MyFile.is_open()) {
        for (stClient C : vClient) {
            DataLine = ConvertRecordToLine(C);
            MyFile << DataLine << endl;
        }
    }
    MyFile.close();
    return vClient;
}

short ReadQuickWithdrawOptions() {
    short choice = 0;
    while (choice < 1 || choice > 9) {
        cout << "\nChoose what you want to do [1 to 9]? ";
        cin >> choice;
    }
    return choice;
}

short GetQuickWithdrawBalance(short option) {
    switch (option) {
        case 1 :
            return 20;
        case 2:
            return 50;
        case 3:
            return 100;
        case 4:
            return 200;
        case 5:
            return 400;
        case 6:
            return 600;
        case 7:
            return 800;
        case 8:
            return 900;
        default:
            return 0;
    }
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double amount, vector<stClient> &vClient) {
    char Answer = 'N';
    cout << "\nAre you sure you want to perform this transaction? y/n? \n";
    cin >> Answer;

    if (tolower(Answer) == 'y') {
        for (stClient C : vClient) {
            if (C.AccountNumber == AccountNumber) {
                C.AccountBalance += amount;

            }
        }
    }
}

void PerformQucickWithdrawOptions(short Option) {
    if (Option == 9) {
        return;
    }
    short WithdrawBalance = GetQuickWithdrawBalance(Option);
    if (WithdrawBalance > CurrentClient.AccountBalance) {
        cout << "\nThe amount exceed your balance, make another choice.\n";
        cout << "Press enter to continue...";
        system("pause>0");
        ShowQuickWithdrawScreen();
        return;
    }
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);

    // continue here
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawBalance * -1, vClient);
    CurrentClient.AccountBalance -= WithdrawBalance;

}

void ShowQuickWithdrawScreen() {
    system("clear");
    cout << "\n---------------------------------------\n";
    cout << "\tQuick Withdraw Screen";
    cout << "\n---------------------------------------\n";
    cout << "\t[1] 20\t[2] 50\n";
    cout << "\t[3] 100\t[4] 200\n";
    cout << "\t[5] 400\t[6] 600\n";
    cout << "\t[7] 800\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "\n---------------------------------------\n";
    cout << "Your balance is : " << CurrentClient.AccountBalance << "$\n";
    PerformQucickWithdrawOptions(ReadQuickWithdrawOptions());
}

int ReadWithdrawAmount() {
    cout << "\nEnter an amount that multiple of 5's ? ";
    int amount;
    cin >> amount;

    while (amount % 5 != 0) {
        cout << "\nEnter an amount that multiple of 5's ? ";
        cin >> amount;
    }
    return amount;
}

void PerormNormalWithdrawOptions() {
    int WithdrawBalance = ReadWithdrawAmount();
    if (WithdrawBalance > CurrentClient.AccountBalance) {
        cout << "\nThe amount exceeds your balance, make another choice.. \n";
        cout << "\nPress enter to continue...";
        system("pause>0");
        return;
    }
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawBalance * -1, vClient);
    CurrentClient.AccountBalance -= WithdrawBalance;
}

void ShowNormalWithdrawScreen() {
    system("clear");
    cout << "\n---------------------------------------\n";
    cout << "\tNormal Withdraw Screen";
    cout << "\n---------------------------------------\n";
    PerormNormalWithdrawOptions();
}

void ShowCheckBalanceScreen() {
    system("clear");
    cout << "\n---------------------------------------\n";
    cout << "\tBalance Screen";
    cout << "\n---------------------------------------\n";
    cout << "\n\nYour Balance is: " << CurrentClient.AccountBalance << "$\n";
}

double ReadDepositAmount() {
    double amount;
    cout << "\nEnter a Positive Deposit Amount? ";
    cin >> amount;
    while (amount <= 0) {
        cout << "\nEnter a Positive Deposit Amount? ";
        cin >> amount;
    }
    return amount;
}

void PerformDepositOptions() {
    int DepositAmount = ReadDepositAmount();
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositAmount, vClient);
    CurrentClient.AccountBalance += DepositAmount;
}

void ShowDepositScreen() {
    system("clear");
    cout << "\n---------------------------------------\n";
    cout << "\tBalance Screen";
    cout << "\n---------------------------------------\n";
    PerformDepositOptions();
}

void PerformMainMenuOption(enMainMenuOptions MainMenuOption) {
    switch (MainMenuOption) {
        case enMainMenuOptions::eQuickWithdraw: {
            system("clear");
            ShowQuickWithdrawScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eNormalWithdraw: {
            system("clear");
            ShowNormalWithdrawScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eDeposit: {
            system("clear");
            ShowDepositScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eCheckBalance: {
            system("clear");
            ShowCheckBalanceScreen();
            GoBackToMainMenu();
            break;
        }
        case enMainMenuOptions::eExit: {
            system("clear");
            Login();
        }
    }
}

void ShowMainMenu() {
    system("clear");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen \n";
    cout << "===========================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===========================================\n";
    PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOptions());
}

void GoBackToMainMenu() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\nPress Enter To go back to main menu...";
    cin.get();
    ShowMainMenu();
}

bool FindClientByAccountNumberAndPinCode(string accountNumber, string PinCode, stClient &Client) {
    vector <stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    for (stClient C : vClient) {
        if (C.AccountNumber == accountNumber && C.Phone == PinCode) {
            Client = C;
            return true;
        }
    }
    return false;
}

bool LoadClientInfo(string accountNumbe, string pinCode) {
    if (FindClientByAccountNumberAndPinCode(accountNumbe, pinCode, CurrentClient)) {
        return true;
    }
    return false;
}

void Login() {
    bool LoginFailed = false;
    string accountNumber, pinCode;
    do {
        system("clear");
        cout << "\n---------------------------------------\n";
        cout << "\tLogin Screen";
        cout << "\n---------------------------------------\n";
        if (LoginFailed) {
            cout << "Invalid Account number or pinCode!\n";
        }
        cout << "Enter Account Number? ";
        cin >> accountNumber;
        cout << "Enter pinCode? ";
        cin >> pinCode;
        LoginFailed = !LoadClientInfo(accountNumber, pinCode);
    }while (LoginFailed);

    ShowMainMenu();
}

int main() {
    Login();
    return 0;

}