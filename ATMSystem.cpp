#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;


void NormalWithdrawScreen();
void DepositOperation(string AccountNum);
void ShowQuickWithdrawMenu();
short ReadOptionMenu(short min, short max);
void ShowMainMenu();
void Login();



enum enQuickWithdrawOptions {
    enOne = 1, enTwo = 2, enThree = 3, enFour = 4, enFive = 5,
    enSix = 6, enSevean = 7, enEight = 8, enNine = 9
};

enum enMainMenwOptions {
    enQuickWithdraw = 1, enNormalWithraw = 2, enDeposit = 3,
    enCheckBalance = 4, enLogout = 5
};


const string FileName = "storage/Clients.txt";

struct sClient {
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    int AccountBalance;
};


string AccountData, AccountBalanceData;

vector <string> Split(string St, string Dilamiter){
    vector <string> vWords;
    short Pos = 0;
    string StWord;
    
    while ((Pos = St.find(Dilamiter)) != std::string::npos){
       StWord = St.substr(0,Pos);

       if (StWord != "")
          vWords.push_back(StWord);

       St.erase(0,Pos + Dilamiter.length());
    }

    if (St != " ")
        vWords.push_back(St);

    return vWords;
}


bool FindAccountNumber(string AccountNumber, vector <sClient> vClients){
    for (sClient& Client : vClients){
        if (Client.AccountNumber == AccountNumber)
          return true;
    }

    return false;
}

sClient ConvertLineToRecord(string Line, string Separator = "#//#"){
    sClient Client;

    vector <string> vClientData;

    vClientData = Split(Line, Separator);

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

void PressAnyKeyFunction(){
    cout << "Add Any Char And Pess Any Enter ...\n";
    string S;
    cin >> S;
    ShowMainMenu();
}


vector <sClient> ReadFileData(){
    vector <sClient> vClient;
    sClient CLientData;
    fstream File;

    File.open(FileName, ios::in);

    if (File.is_open()){
        string Line;

        while(getline(File, Line)){
            CLientData = ConvertLineToRecord(Line);

            vClient.push_back(CLientData);
        }
    }

    File.close();

    return vClient;
}


void ShowDeniedScreen(){
    cout << "==============================\n";
    cout << "Access Denied, Please Contact Your Admin\n";
    cout << "==============================\n";
}


string ConvertRecordToLine(sClient Client, string Separator = "#//#"){
    string ClientRecord = "";

    ClientRecord += Client.AccountNumber + Separator;
    ClientRecord += Client.PinCode + Separator;
    ClientRecord += Client.Name + Separator;
    ClientRecord += Client.Phone + Separator;
    ClientRecord += to_string(Client.AccountBalance);

    return ClientRecord;
}


void SaveRecordToFile(string FileTxt, string DataLine){
    fstream File;

    File.open(FileTxt, ios::out | ios::app);

    if (File.is_open()){
        File << DataLine << endl;
    }

    File.close();
}


void SaveClientsToFile(vector <sClient> Clients){
    fstream File;
    File.open(FileName, ios::out);

    for (sClient& Client : Clients){
       File << ConvertRecordToLine(Client) << endl;
    }

    File.close();
}


string ReadAccountNumber(){
    string AccountNum;

    cout << "Please Enter AccountNumber? ";
    cin >> AccountNum;

    return AccountNum;
}



void PrintClientBalance(sClient Client){
    cout << "| " << left << setw(18) << Client.AccountNumber;
    cout << "| " << left << setw(25) << Client.Name;
    cout << "| " << left << setw(10) << Client.AccountBalance;

    cout << endl;
}

void PrintTotalBalances(){
    vector <sClient> ClientsData = ReadFileData();
    cout << "\n\t\t\t\t Balances List (" << ClientsData.size() << ") Client(s).\n\n";

    cout << "------------------------------------------------------------------------------------------------\n\n";
    cout << "| " << left << setw(18) << "Account Number";
    cout << "| " << left << setw(25) << "Client Name";
    cout << "| " << left << setw(10) << "Balance";
    cout << "\n\n------------------------------------------------------------------------------------------------\n\n";

    for(sClient& ClientRecord : ClientsData){
        PrintClientBalance(ClientRecord);
    }

    cout << endl;

}

void WithrawOperation(string AccountNum, vector <sClient> Clients, int Withdraw){
    char Check = 'Y';
    char Back;

    for (sClient& Client : Clients){
        if (Client.AccountNumber == AccountNum){
            while(Client.AccountBalance < Withdraw){
                cout << "\nPlease withraw in the limit of the balance, Enter (a) to back to withraw menu or (b) to normal withdraw menu \n";
                cin >> Back;

                if (Back == 'a'){
                    ShowQuickWithdrawMenu();
                }
                else if (Back == 'b'){
                    NormalWithdrawScreen();
                }
            }

            cout << "Are you sure you want deposit this amount? y/n ?";
            cin >> Check;
        
            if (Check == 'y' || Check == 'Y'){
                Client.AccountBalance -= Withdraw;
                SaveClientsToFile(Clients);
                AccountBalanceData = to_string(Client.AccountBalance);
                cout << "\nDone Successfully, New Balance Is: " << AccountBalanceData << endl;
            }
            PressAnyKeyFunction();
        }
    }
}


void PerformQuickWithdrawOperation(enQuickWithdrawOptions Option){
    vector <sClient> vClients = ReadFileData();

    switch(Option){
        case enQuickWithdrawOptions::enOne:
          WithrawOperation(AccountData, vClients, 20);
          break;

        case enQuickWithdrawOptions::enTwo:
          WithrawOperation(AccountData, vClients, 50);
          break;

        case enQuickWithdrawOptions::enThree:
          WithrawOperation(AccountData, vClients, 100);
          break;

        case enQuickWithdrawOptions::enFour:
          WithrawOperation(AccountData, vClients, 200);
          break;

        case enQuickWithdrawOptions::enFive:
          WithrawOperation(AccountData, vClients, 400);
          break;

        case enQuickWithdrawOptions::enSix:
          WithrawOperation(AccountData, vClients, 600);
          break;

        case enQuickWithdrawOptions::enSevean:
          WithrawOperation(AccountData, vClients, 800);
          break;

        case enQuickWithdrawOptions::enEight:
          WithrawOperation(AccountData, vClients, 1000);
          break;

        case enQuickWithdrawOptions::enNine:
          ShowMainMenu();
          break;

        default:
          cout << "Error in your command please try again,";
          PressAnyKeyFunction();
    }
}


void ShowQuickWithdrawMenu(){
    system("clear");
    cout << "==============================================\n";
    cout << "\tQuick Withdraw\n";
    cout << "==============================================\n";

    cout << "\t\t[1] 20";   cout << "\t\t[2] 50\n";
    cout << "\t\t[3] 100";  cout << "\t\t[4] 200\n";
    cout << "\t\t[5] 400";  cout << "\t\t[6] 600\n";
    cout << "\t\t[7] 800";  cout << "\t\t[8] 1000\n";
    cout << "\t\t[9] Exit\n";

    cout << "==============================================\n";
    cout << "Your Account Balance is: " << AccountBalanceData << endl;
    
    PerformQuickWithdrawOperation((enQuickWithdrawOptions) ReadOptionMenu(1,9));

}

void CheckBalanceScreen(){
    cout << "==============================================\n";
    cout << "\tCheack Balance Screen\n";
    cout << "==============================================\n";
    cout << "Yout Balance is: " << AccountBalanceData << endl;

    PressAnyKeyFunction();

}

void NormalWithdrawScreen(){
    system("clear");
    cout << "==============================================\n";
    cout << "\tNormal Withdraw Screen\n";
    cout << "==============================================\n\n";

    long int Withdraw;
    vector <sClient> vClient = ReadFileData();

    do{
        cout << "Enter an amount of 5's ";
        cin >> Withdraw;
    }
    while (Withdraw % 5 != 0);

    WithrawOperation(AccountData, vClient, Withdraw);
}

void DepostScreen(){
    cout << "==============================================\n";
    cout << "\tDepost Screen\n";
    cout << "==============================================\n\n";

    DepositOperation(AccountData);
}


void PerformOperation(enMainMenwOptions MenuOption){

    switch(MenuOption){
        case enMainMenwOptions::enQuickWithdraw:
          ShowQuickWithdrawMenu();
          break;

        case enMainMenwOptions::enNormalWithraw:
          NormalWithdrawScreen();
          break;


        case enMainMenwOptions::enDeposit:
          system("clear");
          DepostScreen();
          break;

        case enMainMenwOptions::enCheckBalance:
          system("clear");
          CheckBalanceScreen();
          break;

        case enMainMenwOptions::enLogout:
           system("clear");
           Login();
           break;

        default:
          system("clear");
          cout << "Wrong Vlaue, please try again\n";
          
    }
}

void DepositOperation(string AccountNum){
    double Deposit;
    char Check = 'Y';

    vector <sClient> Clients = ReadFileData();

    cout << "\nPlease enter deposit amount? ";
    cin >> Deposit;

    cout << "Are you sure you want deposit this amount? y/n ?";
    cin >> Check;

    if (Check == 'y' || Check == 'Y'){
        for (sClient& Client : Clients){
            if (Client.AccountNumber == AccountNum){
                Client.AccountBalance += Deposit;
                SaveClientsToFile(Clients);
                AccountBalanceData = to_string(Client.AccountBalance);
                break;
            }
        }

        cout << "\nDeposit added successfully, Your Balance Is: " << AccountBalanceData << endl;
    }

    PressAnyKeyFunction();
}

short ReadOptionMenu(short min, short max){
    short Option;
    cout << "Choose what do you want to do? [" << min << " to " << max <<"]";

    cin >> Option;

    return Option;

}

void ShowMainMenu(){
    system("clear");
    cout << "==============================================\n";
    cout << "\t\tATM Main Menu Screen\n";
    cout << "==============================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Check Balance.\n";
    cout << "\t[5] Logout.\n";
    cout << "===============================================\n";


    PerformOperation((enMainMenwOptions) ReadOptionMenu(1,5));
}

bool FindAccountNumberToLogin(string AccountNumber, string PinCode, vector <sClient> vClients){
    for (sClient& Client : vClients){
        if (Client.AccountNumber == AccountNumber && Client.PinCode == PinCode){
            AccountData = Client.AccountNumber;
            AccountBalanceData = to_string(Client.AccountBalance);
            return true;
        }
    }

    return false;
}

bool IsLoginUser(string AccountNumber, string PinCode){
  vector <sClient> vClients = ReadFileData();

  if (FindAccountNumberToLogin(AccountNumber, PinCode ,vClients))
     return true;

  return false;
}

void Login(){
    system("clear");
    cout << "\n-----------------------------------\n";
    cout << "Login Screen";
    cout << "\n-----------------------------------\n\n";

    string AccountNumber, PinCode;
    bool NotLogin = true;

    do{
        cout << "\nEnter Account Number: ";
        getline(cin >> ws, AccountNumber);

        cout << "\nEnter PinCode: ";
        getline(cin, PinCode);

        NotLogin = !IsLoginUser(AccountNumber, PinCode);

        if (NotLogin){
            system("clear");
            cout << "Invalid Account Number or PinCode try again:\n";
        }
    }
    while(NotLogin);

    ShowMainMenu();
}

int main(){

    Login();
    return 0;
}