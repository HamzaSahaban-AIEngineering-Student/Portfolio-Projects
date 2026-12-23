//
// Created by User on 12/12/26.
//

/*
    0. we need a struct that contains the client data.
    0.1 we need a vector of the struct type to load the clients from a file
    0.2 we need a function to convert the client record to a line to be able to update the file later.
    0.3 we need a function to convert teh client line to record to be able to store the clients from the file to the vector.
    0.4 we need a vector of the string kind to spit the string from the file.

    1. we need a function that to show the main menu screen

    2. we need a big function to perform the options in the main menu.
        2.1 we need to create an enum for the 6 options

    3. we need a function that shows the Client list screen.
        3.1 we need a function that print client record line.

    4. we need a function to return us to the main menu.

    5. we need a function to show Add New Client screen.
        5.1 we need a function perform adding clients until the user enter no
            5.1.1 we need a function to check whether the client is in the file or not by the account number.
            5.1.2 we need a function to add new clients
        5.2 We need a function to update the file.
        5.3 We need a function to update the vector.


    6. we need a function to show delete client screen.
        5.1.1 we need a function to check whether the client is in the file or not by the account number.
        6.1 we need a function to delete a client from the file
            6.1.1 we need a function to search and mart the required client to delete.
            6.1.2 we need a function to update the whole file by deleting everything first. then we rewrite everything except the marked client.
         6.2 we need a function to read the account number to search about.

    7. we need a function to show update client info screen
        7.1 we need a funciton to check whether the client is in the file or not using the account number.
        7.2 we need a function to display the original info before editing and ask the user if they still want to edit.
        7.3 we need a function to ask for the new info except the account number.

    8. we need a function to show find client screen.
        8.1 we use the function that check the client by the acocunt number
        8.2 we use the function to display the client info .

    9. we need a function to show the exit screen.
*/

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <iomanip>
const std::string ClientsFileName = "../Clients.txt";
const std::string UsersFileName = "../Users.txt";
using namespace std;


enum enTransactionsMenuOptions {
    eDeposit = 1,
    eWithdraw = 2,
    eShowTotalBalance = 3,
    eShowMainMenu = 4
};

enum enMenuOptions {
    eListClients = 1,
    eAddClient = 2,
    eDeleteClient = 3,
    eUpdateClient = 4,
    eFindClient = 5,
    eShowTransactionsMenu = 6,
    eManageUsers = 7,
    eExit = 8
};

enum enManageUSersOptions {
    eListUsers = 1,
    eAddUser = 2,
    eDeleteUser = 3,
    eUpdateUser = 4,
    eFindUser = 5,
    eMainMenu = 6
};

enum enMainMenuPermissions {
    eAll = -1,
    pListClients = 1,
    pAddClients = 2,
    pDeleteClients = 4,
    pUpdateClients = 8,
    pFindClient = 16,
    pTransactions = 32,
    pManageUsers = 64
};

struct stClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarforDelete = false;
};

struct stUsers {
    string UserName;
    string Password;
    int Permissions;
    bool MarkForDelete = false;
};

void Login();
void ShowMainMenu();
void ShowTransactionsMenu();
void ShowManageUsersMenu();
bool CheckAccessPermission(enMainMenuPermissions Permission);
void ShowAccessDeniedMessage();
stUsers CurrentUser;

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

stUsers ConvertUserLineToRecord(string line, string seperator = "#//#") {
    stUsers User;
    vector<string> vUserData;
    vUserData = SplitString(line, seperator);
    User.UserName = vUserData[0];
    User.Password = vUserData[1];
    User.Permissions = stoi(vUserData[2]);
    return User;
}

stClient ConvertLineToRecord(string line, string seperator = "#//#") {
    stClient Client;
    vector<string> vClient;
    vClient = SplitString(line, seperator);
    Client.AccountNumber = vClient[0];
    Client.PinCode = vClient[1];
    Client.Name = vClient[2];
    Client.Phone = vClient[3];
    Client.AccountBalance = stod(vClient[4]); // we user stod to convert string to double:)
    return Client;
}

string ConverUserRecordToLine(stUsers User, string seperator = "#//#") {
    string sUserRecord = "";
    sUserRecord += User.UserName + seperator;
    sUserRecord += User.Password + seperator;
    sUserRecord += to_string(User.Permissions);
    return sUserRecord;
}

string ConvertRecordToLine(stClient Client, string separator = "#//#") {
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + separator;
    stClientRecord += Client.PinCode + separator;
    stClientRecord += Client.Name + separator;
    stClientRecord += Client.Phone + separator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

vector<stUsers> LoadUsersDataFromFile(string FileName) {
    vector<stUsers> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open()) {
        string line;
        stUsers User;
        while (getline(MyFile, line)) {
            User = ConvertUserLineToRecord(line);
            vUsers.push_back(User);
        }
        MyFile.close();
    }
    return vUsers;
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

short ReadMainMenuOptions() {
    cout << "Choose what do you want to do? [1 to 7]? ";
    short choice = 0;
    cin >> choice;
    return choice;
}

void GoBackToManageUserScreen() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\nPress Enter to go back to manage users screen...";
    cin.get();
    ShowManageUsersMenu();
}

void GoBackToMainMenu() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\nPress Enter To go back to main menu...";
    cin.get();
    ShowMainMenu();
}

void GoBackToTransactionsMenu() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\n\nPress Enter To go back to transactions menu menu...";
    cin.get();
    ShowTransactionsMenu();
}

void PrintUserRecordLine(stUsers Users) {
    cout << "|  " << left << setw(15) << Users.UserName;
    cout << "|  " << left << setw(11) << Users.Password;
    cout << "|  " << left << setw(29) << Users.Permissions;
}

void ShowListUsersScreen() {
    vector<stUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    cout << "\n\t\t\t\tUsers List(" << vUser.size() << ") User(s)";
    cout << "\n_______________________________________________________________________________________\n\n";
    cout << "|  " << left << setw(15) << "User Name";
    cout << "|  " << left << setw(11) << "Password";
    cout << "|  " << left << setw(29) << "Permissions";
    cout << "\n_______________________________________________________________________________________\n\n";
    if (vUser.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In The System =(";
    }else {
        for (stUsers U : vUser) {
            PrintUserRecordLine(U);
            cout << endl;
        }
    }
    cout << "\n_______________________________________________________________________________________\n\n";


}

void PrintClientRecordLine(stClient Client) {
    cout << "|  " << left << setw(15) << Client.AccountNumber;
    cout << "|  " << left << setw(11) << Client.PinCode;
    cout << "|  " << left << setw(29) << Client.Name;
    cout << "|  " << left << setw(11) << Client.Phone;
    cout << "|  " << left << setw(11) << Client.AccountBalance;
}

void ShowAllClientScreen() {
    if (!CheckAccessPermission(enMainMenuPermissions::pListClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    cout << "\n\t\t\t\tClient List(" << vClient.size() << ") Client(s)";
    cout << "\n_______________________________________________________________________________________\n\n";

    cout << "|  " << left << setw(15) << "Account Number";
    cout << "|  " << left << setw(11) << "Pin Code";
    cout << "|  " << left << setw(29) << "Client Name";
    cout << "|  " << left << setw(11) << "Phone Number";
    cout << "|  " << left << setw(11) << "Balance";
    cout << "\n_______________________________________________________________________________________\n\n";
    if (vClient.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In The System =(";
    }else {
        for (stClient Client : vClient) {
            PrintClientRecordLine(Client);
            cout << endl;
        }
    }
    cout << "\n_______________________________________________________________________________________\n\n";
}

bool UserExistByUserName(string username, string FileName) {
    vector<stUsers> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open()) {
        string line;
        stUsers user;
        while (getline(MyFile, line)) {
            user = ConvertUserLineToRecord(line);
            if (user.UserName == username) {
                MyFile.close();
                return true;
            }
            vUsers.push_back(user);
        }
        MyFile.close();
    }
    return false;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName) {
    vector<stClient> vClient;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open()) {
        string line;
        stClient client;
        while (getline(MyFile, line)) {
            client = ConvertLineToRecord(line);
            if (client.AccountNumber == AccountNumber) {
                MyFile.close();
                return true;
            }
            vClient.push_back(client);
        }
        MyFile.close();
    }
    return false;
}

int ReadPermissionsToSet() {
    int Permission = 0;
    stUsers User;
    cout << "Do you want to give this user full access ? y/n? ";
    char answer;
    cin >> answer;
    if (toupper(answer) == 'Y') {
        return -1;
    }
    cout << "\nDo you want to give access to : \n";

    cout << "\nShow Client List? y/n? ";
    cin >> answer;
    if (toupper(answer) == 'Y') {
        Permission += enMainMenuPermissions::pListClients;
    }

    cout << "\nAdd New Client? y/n? ";
    cin >> answer;
    if (toupper(answer) == 'Y') {
        Permission += enMainMenuPermissions::pAddClients;
    }

    cout << "\nDelete Client? y/n? ";
    cin >> answer;
    if (tolower(answer) == 'y') {
        Permission += enMainMenuPermissions::pDeleteClients;
    }

    cout << "\nUpdate Client? y/n? ";
    cin >> answer;
    if (tolower(answer) == 'y') {
        Permission += enMainMenuPermissions::pUpdateClients;
    }

    cout << "\nFind Client? y/n? ";
    cin >> answer;
    if (toupper(answer) == 'Y') {
        Permission += enMainMenuPermissions::pFindClient;
    }

    cout << "\nTransactions? y/n? ";
    cin >> answer;
    if (toupper(answer) == 'Y') {
        Permission += enMainMenuPermissions::pTransactions;
    }

    cout << "\nManage Users? y/n? ";
    cin >> answer;
    if (tolower(answer) == 'y') {
        Permission += enMainMenuPermissions::pManageUsers;
    }

    return Permission;


}

stUsers ReadNewUser() {
    stUsers User;
    cout << "Enter Username? ";
    getline(cin >> ws, User.UserName);
    while (UserExistByUserName(User.UserName, UsersFileName)) {
        cout << "\nUser with [" << User.UserName << "] already exists Enter another Username : ";
        getline(cin >> ws, User.UserName);
    }
    cout << "Enter Password? ";
    getline(cin, User.Password);
    User.Permissions = ReadPermissionsToSet();
    return User;
}

stClient ReadNewClient() {
    stClient Client;
    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);
    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName)) {
        cout << "\nClient With [" << Client.AccountNumber << "] already exist, Enter Another account number!\n";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter PinCode? ";
    getline(cin, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >>  Client.AccountBalance;
    return Client;
}

void AddDataLineToFile(string FileName, string line) {
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open()) {
        MyFile << line << endl;
        MyFile.close();
    }
}

void AddUser() {
    stUsers User;
    User = ReadNewUser();
    AddDataLineToFile(UsersFileName, ConverUserRecordToLine(User));
}

void AddNewUsers() {
    char AddMore = 'Y';
    do {
        cout << "Add New User: \n\n";
        AddUser();
        cout << "User Added Successfully:-) do you want to add more Users ? Y/N? ";
        cin >> AddMore;
    }while (toupper(AddMore) == 'Y');
}

void AddClient() {
    stClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));
}

void AddNewClients() {
    char AddMore = 'Y';
    do {
        cout << "Add New Client: \n\n";
        AddClient();
        cout << "Client Added Successfully:-) do you want to add more clients ? Y/N? ";
        cin >> AddMore;
    }while (toupper(AddMore) == 'Y');
}

void ShowAddNewClientScreen() {
    if (!CheckAccessPermission(enMainMenuPermissions::pAddClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n___________________________________________\n";
    cout << "\tAdd New Client Screen";
    cout << "\n___________________________________________\n";
    AddNewClients();
}

string ReadClientAccountNumber() {
    string AccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}

bool FindUserByUserName(string Username, vector<stUsers> vUser, stUsers &User) {
    for (stUsers U :vUser) {
        if (U.UserName == Username) {
            User = U;
            return true;
        }
    }
    return false;
}

bool  FindClientByAccountNumber(string AccountNumber, vector<stClient> vClient, stClient &Client) {
    for (stClient C : vClient) {
        if (C.AccountNumber == AccountNumber) {
            Client = C;
            return true;
        }
    }
    return false;
}

void PrintUserCard(stUsers User) {
    cout << "\nThe following are the user's Details:\n";
    cout << "\nUser name      : " << User.UserName;
    cout << "\nPassword       : " << User.Password;
    cout << "\nPermissions    : " << User.Permissions;
}

void PrintClientcard(stClient Client) {
    cout << "\nThe following are the client's Details:\n";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.PinCode;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nName           : " << Client.Name;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool MarkUserForDeleteByUserName(string username, vector<stUsers> &vUser) {
    for (stUsers &U : vUser) {
        if (U.UserName == username) {
            U.MarkForDelete = true;
            return true;
        }
    }
    return false;
}


bool MarkClientToDeleteByAccountnumber(string AccountNumber, vector<stClient> &vClient) {
    for (stClient &C : vClient) {
        if (C.AccountNumber == AccountNumber) {
            C.MarforDelete = true;
            return true;
        }
    }
    return false;
}

vector<stUsers> SaveUsersDataToFile(string FileName, vector<stUsers> vUser) {
    fstream MyFile;
    MyFile.open(FileName, ios::out); // we will delete everything ans overwrite again except the marked for delete
    string DataLine;
    if (MyFile.is_open()) {
        for (stUsers User : vUser) {
            if (User.MarkForDelete == false) {
                DataLine = ConverUserRecordToLine(User);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vUser;
}

vector<stClient> saveClientsDataToFile(string FileName, vector<stClient> vClient) {
    fstream MyFile;
    MyFile.open(FileName, ios::out); // delete everything and write.
    string DataLine;
    if (MyFile.is_open()){
        for (stClient Client : vClient) {
            // we only write clients that not marked for delete.
            if (Client.MarforDelete == false) {
                DataLine = ConvertRecordToLine(Client);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClient;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient> &vClient) {
    stClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        PrintClientcard(Client);
        cout << "\nAre You Sure You Want to delete this client? Y/N? ";
        cin >> Answer;
        if (tolower(Answer) == 'y') {
            MarkClientToDeleteByAccountnumber(AccountNumber, vClient);
            saveClientsDataToFile(ClientsFileName, vClient);
            // refresh client
            vClient = LoadClientsDataFromAFile(ClientsFileName);
            cout << "\n\nClient Deleted Successfully.\n";
            return true;
        }
    }else {
        cout << "\nClient Not Found!\n";
        return false;
    }
}

void ShowDeleteClientScreen() {
    if (!CheckAccessPermission(enMainMenuPermissions::pDeleteClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n----------------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n----------------------------------------\n";
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClient);
}

stUsers ChangeUserRecord(string username) {
    stUsers User;
    User.UserName = username;
    cout << "Enter Password? ";
    getline(cin >> ws, User.Password);
    User.Permissions = ReadPermissionsToSet();
    return User;
}

stClient ChangeClientRecord(string AccountNumber) {
    stClient Client;
    Client.AccountNumber = AccountNumber;
    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;
    return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<stClient> &vClient) {
    stClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        PrintClientcard(Client);
        cout << "\n\nAre you sure you want update this client? y/n ? ";
        cin >> Answer;
        if (tolower(Answer) == 'y') {
            for (stClient &C : vClient) {
                if (C.AccountNumber == AccountNumber) {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
        }
        saveClientsDataToFile(ClientsFileName, vClient);
        vClient = LoadClientsDataFromAFile(ClientsFileName);
        cout << "\nClient Updated Successfully. ";
        return true;
    }else {
        cout << "\n\nClient with Account Number (" << AccountNumber << ") is not Found !";
        return false;
    }
}

void ShowUpdateClientScreen() {
    if (!CheckAccessPermission(enMainMenuPermissions::pUpdateClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n------------------------------\n";
    cout << "\tUpdate Client Info Screen";
    cout << "\n------------------------------\n";
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClient);
}

void ShowFindClientScreen() {
    if (!CheckAccessPermission(enMainMenuPermissions::pFindClient)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n--------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n---------------------------\n";
    vector<stClient> vClients = LoadClientsDataFromAFile(ClientsFileName);
    stClient Client;
    string AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients, Client)) {
        PrintClientcard(Client);
    }else {
        cout << "\nClient with Account [" << AccountNumber << "] not found!:(";
    }
}

short ReadManageUserOption() {
    cout << "Choose what do you want to do? [1 to 6]? ";
    short choice = 0;
    cin >> choice;
    return choice;
}

short ReadTransactionsMenuOptions() {
    cout << "Choose what do you want to do? [1 to 4]? ";
    short choice = 0;
    cin >> choice;
    return choice;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double amount, vector<stClient> &vClient) {
    char answer = 'n';
    cout << "Are you sure you want ot perform this transaction y/n? ";
    cin >> answer;
    if (tolower(answer) == 'y') {
        for (stClient &C : vClient) {
            if (C.AccountNumber == AccountNumber) {
                C.AccountBalance += amount;
                saveClientsDataToFile(ClientsFileName, vClient);
                cout << "\n\nDone Successfully. New balance is :" << C.AccountBalance;
                return true;
            }
        }
    }
    return false;
}

void ShowDepositScreen() {
    cout << "\n---------------------------------------\n";
    cout << "\tDeposit Screen";
    cout << "\n---------------------------------------\n";
    stClient Client;
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        cout << "\nClient with [" << AccountNumber << "] does not exist!\n";
        AccountNumber = ReadClientAccountNumber();
    }
    PrintClientcard(Client);
    double amount = 0;
    cout << "\nPlease enter deposit amount? ";
    cin >> amount;
    DepositBalanceToClientByAccountNumber(AccountNumber, amount, vClient);

}

void ShowWithdrawScreen() {
    cout << "\n---------------------------------------\n";
    cout << "\tWithdraw Screen";
    cout << "\n---------------------------------------\n";
    stClient Client;
    vector<stClient> vClient = LoadClientsDataFromAFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientByAccountNumber(AccountNumber, vClient, Client)) {
        cout << "\nClient with [" << AccountNumber << "] does not exist!\n";
        AccountNumber = ReadClientAccountNumber();
    }
    PrintClientcard(Client);
    double amount = 0;
    cout << "\nPlease enter deposit amount? ";
    cin >> amount;
    // make sure that the amount does not exceeds the balance
    while (amount > Client.AccountBalance) {
        cout << "Amount Exceeds the balance, you can just withdraw up to : " << Client.AccountBalance << endl;
        cout << "Please enter another Amount? ";
        cin >> amount;
    }
    DepositBalanceToClientByAccountNumber(AccountNumber, amount * -1, vClient);
}

void PrintClientRecordBalanceLine(stClient Client) {
    cout << "|  " << left << setw(15) << Client.AccountNumber;
    cout << "|  " << left << setw(29) << Client.Name;
    cout << "|  " << left << setw(11) << Client.AccountBalance << endl;
}

void ShowTotalBalances() {
    vector<stClient> vClients = LoadClientsDataFromAFile(ClientsFileName);
    cout << "\n\t\t\t\tBalance List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________________________________________\n\n";

    cout << "|  " << left << setw(15) << "Account Number";
    cout << "|  " << left << setw(29) << "Client Name";
    cout << "|  " << left << setw(11) << "Balance";
    cout << "\n_______________________________________________________________________________________\n\n";

    double TotalBalance = 0;
    if (vClients.size() == 0)
        cout << "\t\t\t\tNo Clients Available In The System!!";
    else {
        for (stClient Client : vClients) {
            PrintClientRecordBalanceLine(Client);
            TotalBalance += Client.AccountBalance;
        }
        cout << "\n\nTotal Balance = " << TotalBalance << '\n';

    }

}

void PerformTransactionsOption(enTransactionsMenuOptions TransactionsOption) {
    switch (TransactionsOption) {
        case enTransactionsMenuOptions::eDeposit: {
            system("clear");
            ShowDepositScreen();
            GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsMenuOptions::eWithdraw: {
            system("clear");
            ShowWithdrawScreen();
            GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsMenuOptions::eShowTotalBalance: {
            system("clear");
            ShowTotalBalances();
            GoBackToTransactionsMenu();
            break;
        }
        case enTransactionsMenuOptions::eShowMainMenu: {
            system("clear");
            ShowMainMenu();
        }
    }
}

void ShowTransactionsMenu() {
    if (!CheckAccessPermission(enMainMenuPermissions::pTransactions)) {
        ShowAccessDeniedMessage();
        return;
    }
    system("clear");
    cout << "===========================================\n";
    cout << "\t\tTransactions Menu Screen \n";
    cout << "===========================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balance.\n";
    cout << "\t[4] Main Menu.\n";
    cout << "===========================================\n";
    PerformTransactionsOption((enTransactionsMenuOptions)ReadTransactionsMenuOptions());
}

void ShowEndScreen() {
    cout << "\n------------------------------\n";
    cout <<"\tProgram Ends :-)";
    cout << "\n-------------------------------\n";
}

void ShowAllUsersScreen() {
    vector<stUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    cout << "\n\t\t\t\tClient List(" << vUser.size() << ") Client(s)";
    cout << "\n_______________________________________________________________________________________\n\n";

    cout << "|  " << left << setw(15) << "User Name";
    cout << "|  " << left << setw(11) << "Password";
    cout << "|  " << left << setw(29) << "Permissions";
    cout << "\n_______________________________________________________________________________________\n\n";
    if (vUser.size() == 0) {
        cout << "\t\t\t\tNo Users Available In The System:-(";
    }else {
        for (stUsers User : vUser) {
            PrintUserRecordLine(User);
            cout << endl;
        }
    }
    cout << "\n_______________________________________________________________________________________\n\n";

}


void ShowAddUsersScreen() {
    cout << "\n------------------------------\n";
    cout <<"\tAdd New User Screen";
    cout << "\n-------------------------------\n";
    AddNewUsers();
}

string ReadUserName() {
    string Username = "";
    cout << "\nPlease enter Username? ";
    cin >> Username;
    return Username;
}

bool DeleteUserByUserName(string username, vector<stUsers> &vUser) {
    if (username == "Admin") {
        cout << "\n\nYou cannot delete this user.. ";
        return false;
    }
    stUsers User;
    char Answer = 'n';
    if (FindUserByUserName(username, vUser, User)) {
        PrintUserCard(User);
        cout << "\n\nAre you sure you want to delete this user ?y/n? ";
        cin >> Answer;
        if (toupper(Answer) == 'Y') {
            MarkUserForDeleteByUserName(username, vUser);
            SaveUsersDataToFile(UsersFileName, vUser);

            // Refresh cclients
            vUser = LoadUsersDataFromFile(UsersFileName);
            cout << "\n\nUser deleted successfully. ";
            return true;
        }
    }else {
        cout << "\nUser with username (" << username << ") is Not found!";
        return false;
    }
}

void ShowDeleteUsersScreen(){

    cout << "\n----------------------------------------\n";
    cout << "\tDelete User Screen";
    cout << "\n----------------------------------------\n";
    vector<stUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    string UserName = ReadUserName();
    DeleteUserByUserName(UserName, vUser);
}


bool UpdateUserByUsername(string username, vector<stUsers> &vUsers) {
    stUsers User;
    char Answer = 'n';
    if (FindUserByUserName(username, vUsers, User)) {
        PrintUserCard(User);
        cout << "\n\nAre you sure you want update this user? y/n ? ";
        cin >> Answer;
        if (tolower(Answer) == 'y') {
            for (stUsers &U : vUsers) {
                if (U.UserName == username) {
                    U = ChangeUserRecord(username);
                    break;
                }
            }
        }
        SaveUsersDataToFile(UsersFileName, vUsers);
        vUsers = LoadUsersDataFromFile(UsersFileName);
        cout << "\nUser Updated Successfully. ";
        return true;
    }else {
        cout << "\n\nUser with the name (" << username << ") is not Found !";
        return false;
    }
}

void ShowUpdateUsersScreen() {
    cout << "\n------------------------------\n";
    cout << "\tUpdate User Info Screen";
    cout << "\n------------------------------\n";
    vector<stUsers> vUser = LoadUsersDataFromFile(UsersFileName);
    string Username = ReadUserName();
    UpdateUserByUsername(Username, vUser);
}

void ShowFindUsersScreen() {
    cout << "\n------------------------------\n";
    cout << "\tFind User Screen";
    cout << "\n------------------------------\n";
    vector<stUsers> vUsers = LoadUsersDataFromFile(UsersFileName);
    stUsers User;
    string Username = ReadUserName();
    if (FindUserByUserName(Username, vUsers, User)) {
        PrintUserCard(User);
    }else {
        cout << "\nUser with name [" << Username << "] not found =(";
    }
}



void PerformManageUsersOptions(enManageUSersOptions ManageUserOption) {
    switch (ManageUserOption) {
        case enManageUSersOptions::eListUsers: {
            system("clear");
            ShowListUsersScreen();
            GoBackToManageUserScreen();
            break;
        }
        case enManageUSersOptions::eAddUser: {
            system("clear");
            ShowAddUsersScreen();
            GoBackToManageUserScreen();
            break;
        }
        case enManageUSersOptions::eDeleteUser: {
            system("clear");
            ShowDeleteUsersScreen();
            GoBackToManageUserScreen();
            break;
        }
        case enManageUSersOptions::eUpdateUser: {
            system("clear");
            ShowUpdateUsersScreen();
            GoBackToManageUserScreen();
            break;
        }
        case enManageUSersOptions::eFindUser: {
            system("clear");
            ShowFindUsersScreen();
            GoBackToManageUserScreen();
            break;
        }
        case enManageUSersOptions::eMainMenu: {
            system("clear");
            ShowMainMenu();
            GoBackToMainMenu();
        }
    }
}

bool CheckAccessPermission(enMainMenuPermissions Permission) {
    if (CurrentUser.Permissions == enMainMenuPermissions::eAll)
        return true;
    if ((Permission & CurrentUser.Permissions) == Permission)
        return true;
    return false;
}

void ShowAccessDeniedMessage() {
    cout << "\n----------------------------------------\n";
    cout << "Access Denied, \nYou dont have permission to do this, \nPlease Contact your Admin =(";
    cout << "\n----------------------------------------\n";
}

void ShowManageUsersMenu() {
    if (!CheckAccessPermission(enMainMenuPermissions::pManageUsers)) {
        ShowAccessDeniedMessage();
        return;
    }

    system("clear");
    cout << "===========================================\n";
    cout << "\t\tManage Users Menu Screen\n";
    cout << "===========================================\n";
    cout << "\t[1] List Users.\n";
    cout << "\t[2] Add New User.\n";
    cout << "\t[3] Delete User.\n";
    cout << "\t[4] Update User.\n";
    cout << "\t[5] Find User.\n";
    cout << "\t[6] Main Menu.\n";
    cout << "===========================================\n";
    PerformManageUsersOptions((enManageUSersOptions)ReadManageUserOption());
}

void PerformMainMenuOption(enMenuOptions MainMenuOption) {
    switch (MainMenuOption) {
        case enMenuOptions::eListClients: {
            system("clear");
            ShowAllClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMenuOptions::eAddClient: {
            system("clear");
            ShowAddNewClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMenuOptions::eDeleteClient: {
            system("clear");
            ShowDeleteClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMenuOptions::eUpdateClient: {
            system("clear");
            ShowUpdateClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMenuOptions::eFindClient: {
            system("clear");
            ShowFindClientScreen();
            GoBackToMainMenu();
            break;
        }
        case enMenuOptions::eShowTransactionsMenu: {
            system("clear");
            ShowTransactionsMenu();
            break;
        }
        case enMenuOptions::eManageUsers: {
            system("clear");
            ShowManageUsersMenu();
            break;
        }
        case enMenuOptions::eExit: {
            system("clear");
            // ShowEndScreen();
            Login();
            break;
        }
    }
}

void ShowMainMenu() {
    system("clear");
    cout << "===========================================\n";
    cout << "\t\tMain Menu Screen \n";
    cout << "===========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Manage Users.\n";
    cout << "\t[8] Logout.\n";
    cout << "===========================================\n";
    PerformMainMenuOption((enMenuOptions)ReadMainMenuOptions());
}
bool FindUserByUsernameAndPassword(string username, string password, stUsers &User) {
    vector <stUsers> vUsers = LoadUsersDataFromFile(UsersFileName);
    for (stUsers U : vUsers) {
        if (U.UserName == username && U.Password == password) {
            User = U;
            return true;
        }
    }
    return false;
}

bool LoadUserInfo(string username, string passowrd) {
    if (FindUserByUsernameAndPassword(username, passowrd, CurrentUser))
        return true;
    return false;
}

void Login() {
    bool LoginFailed = false;
    string username, password;
    do {
        system("clear");
        cout << "===========================================\n";
        cout << "\t\tLogin Screen \n";
        cout << "===========================================\n";
        if (LoginFailed) {
            cout << "Invalid username/password!\n";
        }
        cout << "Enter Username? ";
        cin >> username;
        cout << "Enter password? ";
        cin >> password;
        LoginFailed = !LoadUserInfo(username, password);
    }while (LoginFailed);
    ShowMainMenu();
}

int main() {
    Login();
    return 0;
}

