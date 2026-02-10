#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <bitset>
#include <filesystem>
using namespace std;

/* If a problem occurs with the clients.txt file and the
program cannot open it, delete this line and use the line
after it. However, you must then copy the clients file located
in the other project (which is in this path 
C:\\Users\\cpp-practical-exercises-course8\\Projects\\Bank Extension2\\Bank Extension2) 
and paste it into the project folder.*/
const string ClientsFileName = "C:\\Users\\cpp-practical-exercises-course8\\Projects\\Bank Extension2\\Bank Extension2\\Clients.txt";
//const string ClientsFileName = "Clients.txt";


struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance = 0.0;
	bool MarkForDelete = false;
};

enum enATMMainMenueOptions
{
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3, eCheckBalance = 4, eLogout = 5
};

sClient CurrentClient;

void ShowATMMainMenueScreen();
void Login();
void QuickWithdrawMenue();

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Seperator;
	stClientRecord += Client.PinCode + Seperator;
	stClientRecord += Client.Name + Seperator;
	stClientRecord += Client.Phone + Seperator;
	stClientRecord += to_string(Client.AccountBalance);
	return stClientRecord;
}

vector<string> SplitString(string S1, string Delim)
{
	vector<string> vString;
	size_t pos = 0;
	string sWord; // define a string variable
	// use find() function to get the position of the delimiters
	while ((pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos); // store the word
		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length()); /* erase() until
		positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1); // it adds last word of the string.
	}
	return vString;
}

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to double
	return Client;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

vector <sClient> LoadCleintsDataFromFile(string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLinetoRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
	for (sClient C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

void SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);//overwrite
	string DataLine;
	if (MyFile.is_open())
	{
		for (sClient C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				//we only write records that are not marked for delete.
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nPlease enter AccountNumber? ";
	cin >> AccountNumber;
	return AccountNumber;
}

string ReadPinCode()
{
	string PinCode = "";
	cout << "\nPlease enter PinCode? ";
	cin >> PinCode;
	return PinCode;
}

bool CheckLogin(string AccountNumber, string PinCode)
{
	vector<sClient> vClient = LoadCleintsDataFromFile(ClientsFileName);

	for (sClient& C : vClient)
	{
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
		{
			CurrentClient = C;
			return true;
		}
	}
	return false;
}

void GoBackToATMMainMenue()
{
	cout << "\n\nPress any key to go back to ATM Main Menue...";
	system("pause>0");
	ShowATMMainMenueScreen();
}

void CheckBalance()
{
	system("cls");
	cout << "\n===================================\n";
	cout << "\t\tCheck Balance Screen";
	cout << "\n===================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance;
}

short ReadQuickWithdrawOption()
{
	cout << "\nChoose what to Withdraw from [1] to [9]? ";
	short Choice = 0;
	cin >> Choice;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return Choice;
}

bool DepositBalanceToClientByAccountNumber(double Amount)
{
	vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
	char Answer = 'n';
	cout << "\n\nAre you sure you want perfrom this transaction?y / n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == CurrentClient.AccountNumber)
			{
				C.AccountBalance += Amount;
				if (C.AccountNumber == CurrentClient.AccountNumber)
				{
					CurrentClient.AccountBalance = C.AccountBalance;
				}
				SaveCleintsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}
}

bool checkAmount(double Amount)
{
	if (CurrentClient.AccountBalance >= Amount)
		return true;
	else
		return false;
}

void QuickWithdaw(double Amount)
{
	if (!checkAmount(Amount))
	{
		cout << "\nAmount Exceeds the balance, Make anther choice. " << endl;
		cout << "Press any key to continue...";
		system("pause>0");
		QuickWithdrawMenue();
	}
	else
		DepositBalanceToClientByAccountNumber(Amount);
}

void PerfromQuickWithdrawOption(short Choice)
{
	switch (Choice)
	{
	case 1:
		QuickWithdaw(20);
		break;
	case 2:
		QuickWithdaw(50);
		break;
	case 3:
		QuickWithdaw(100);
		break;
	case 4:
		QuickWithdaw(200);
		break;
	case 5:
		QuickWithdaw(400);
		break;
	case 6:
		QuickWithdaw(600);
		break;
	case 7:
		QuickWithdaw(800);
		break;
	case 8:
		QuickWithdaw(1000);
		break;
	case 9:
		return;
		break;
	}
}

void QuickWithdrawMenue()
{
	system("cls");
	cout << "\n===================================\n";
	cout << "\t\tQuick Withdraw";
	cout << "\n===================================\n";
	cout << "\t[1]10\t\t[2]50\n";
	cout << "\t[3]100\t\t[4]200\n";
	cout << "\t[5]400\t\t[6]600\n";
	cout << "\t[7]800\t\t[8]1000\n";
	cout << "\t[9]Exit";
	cout << "\n===================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance;
	PerfromQuickWithdrawOption(ReadQuickWithdrawOption());
}

void NormalWithdrawScreen()
{
	system("cls");
	cout << "\n===================================\n";
	cout << "\t\tNormal Withdraw";
	cout << "\n===================================\n";
	short Amount = 1;
	do
	{
		cout << "\nEnter Amount multiple of 5's? ";
		cin >> Amount;
	} while (Amount % 5 != 0);
	if (Amount > CurrentClient.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, Make anther choice. " << endl;
		cout << "Press any key to continue...";
		system("pause>0");
		NormalWithdrawScreen();
	}
	
	DepositBalanceToClientByAccountNumber(Amount * -1);
}

void ShowDepositScreen()
{
	cout << "\n===================================\n";
	cout << "\tDeposit Screen";
	cout << "\n===================================\n";
	double Amount = 0;
	cout << "\nEnter positif deposit amount? ";
	cin >> Amount;
	DepositBalanceToClientByAccountNumber(Amount);
}

void PerfromATMMainMenueOption(enATMMainMenueOptions ATMMainMenueOptions)
{
	switch (ATMMainMenueOptions)
	{
	case enATMMainMenueOptions::eQuickWithdraw:
		system("cls");
		QuickWithdrawMenue();
		GoBackToATMMainMenue();
		break;
	case enATMMainMenueOptions::eNormalWithdraw:
		system("cls");
		NormalWithdrawScreen();
		GoBackToATMMainMenue();
		break;
	case enATMMainMenueOptions::eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToATMMainMenue();
		break;
	case enATMMainMenueOptions::eCheckBalance:
		system("cls");
		CheckBalance();
		GoBackToATMMainMenue();
		break;
	case enATMMainMenueOptions::eLogout:
		system("cls");
		Login();
		break;
	}
}

short ReadATMMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 5]? ";
	short Choice = 0;
	cin >> Choice;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return Choice;
}

void ShowATMMainMenueScreen()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "===========================================\n";
	PerfromATMMainMenueOption((enATMMainMenueOptions)ReadATMMainMenueOption());
}

void Login()
{
	sClient Client;
	bool LoginFailed;

	while (true)
	{
		system("cls");
		cout << "\n-----------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n-----------------------------------\n";

		do
		{
			Client.AccountNumber = ReadClientAccountNumber();
			Client.PinCode = ReadPinCode();

			if (!CheckLogin(Client.AccountNumber, Client.PinCode))
			{
				cout << "\nInvalid AccountNumber/PinCode\n";
				LoginFailed = true;
			}
			else
			{
				LoginFailed = false;
			}

		} while (LoginFailed);


		system("cls");
		bool LoggedIn = true;

		while (LoggedIn)
		{
			ShowATMMainMenueScreen();
			enATMMainMenueOptions choice = (enATMMainMenueOptions)ReadATMMainMenueOption();

			if (choice == enATMMainMenueOptions::eLogout)
			{
				LoggedIn = false;
			}
			else
			{
				PerfromATMMainMenueOption(choice);
			}
		}
	}
}

int main()
{
	Login();
	system("pause>0");
	return 0;
}