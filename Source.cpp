#include<iostream>
#include<iomanip>
#include "myInputLip.h"
#include "myMathLip.h"
#include"MyStringLip.h"
#include <vector>
#include<fstream>
#include<string>
#include<ctime>

using namespace std;

struct stPanckInfo {

	string acoutNumber;
	string pinCode;
	string name;
	string phone;
	double acountPalance;
	bool markedDelete = false;
};

void showTransactionMunueScreen();
vector<stPanckInfo> loadClientDataFromFile(string);
void printClientsData(vector<stPanckInfo> clients);
void addClient();
bool deleteClieantByAcountNumber(string, vector<stPanckInfo>&);
void updateClientsInfo(string, vector<stPanckInfo>&);
bool findClientbyAcountNumber(string, vector<stPanckInfo>, stPanckInfo&);
void printMainMunue();
string readAcountNumber();


const string clientsFileName = "clients.txt";
vector<stPanckInfo> vClients;

enum enUserChoise {showClentsLiest = 1 , addClients = 2 , dleteClient = 3, updateClient = 4 , findCient =5 
	 , transaction = 6 , Exsit = 7 };

enum enTransactionChoise {

	deposite = 1 , withDrow = 2 , totalBalance = 3 , exist = 4
};

enum enTrnaction {
	deosite1 = 1 , withDraw1 = 2
};

short getUserChoise() {

	short choise;
	cout << "choise what do you want to do from [1] to [6] ?\n";
	cin >> choise;
	return choise;
}

vector<string> splitString(string str, string delm = "#//#") {


	vector<string> v;
	short index = 0;
	string word = "";

	while ((index = str.find(delm)) != str.npos) {


		word = str.substr(0, index);

		if (word != "") {
			v.push_back(word);
		}

		str.erase(0, index + delm.length());

	}

	if (str != "") {
		v.push_back(str);
	}

	return v;
}

string convertRecoredToLine(stPanckInfo info, string sep = "#//#") {

	string line = "";

	line += info.acoutNumber + sep;
	line += info.pinCode + sep;
	line += info.name + sep;
	line += info.phone + sep;
	line += to_string(info.acountPalance);

	return line;
}

stPanckInfo convertLineToRecored(string line, string sep = "#//#") {

	stPanckInfo info;

	vector<string> data = splitString(line, sep);

	info.acoutNumber = data[0];
	info.pinCode = data[1];
	info.name = data[2];
	info.phone = data[3];
	info.acountPalance = stod(data[4]);

	return info;
}

bool cleintExist(string acountNumber, string fileName) {

	fstream MyFile;
	MyFile.open(fileName, ios::in);

	if (MyFile.is_open()) {

		string line = "";
		stPanckInfo c;
		while (getline(MyFile, line)) {

			c = convertLineToRecored(line);
			if (acountNumber == c.acoutNumber) {
				MyFile.close();
				return true;
			}

		}
		MyFile.close();
	}
	return false;
}

stPanckInfo readClient() {

	stPanckInfo cl;

	cout << "Enter Client Acount Number :\n";
	getline(cin >> ws, cl.acoutNumber);

	while (cleintExist(cl.acoutNumber,clientsFileName)) {

		cout << "clent with this acount number is alredy exist enter another acount number ." << endl;
		getline(cin>>ws, cl.acoutNumber);
	}

	cout << " Enter Client Pin Code : \n";
	getline(cin,cl.pinCode);
	cout << "Enter Client User Name :\n";
	getline(cin , cl.name);
	cout << "Enter Client User Phone Number :\n";
	getline(cin , cl.phone);
	cout << "Enter Client acount palance:\n";
	cin >> cl.acountPalance;
	return cl;
}

stPanckInfo updateClients(string acountNumber) {

	stPanckInfo cl;
	cl.acoutNumber = acountNumber;
	cout << " Enter Client Pin Code : \n";
	getline(cin>>ws, cl.pinCode);
	cout << "Enter Client User Name :\n";
	getline(cin, cl.name);
	cout << "Enter Client User Phone Number :\n";
	getline(cin, cl.phone);
	cout << "Enter Client acount palance:\n";
	cin >> cl.acountPalance;
	return cl;

}

void addDataLineToFile(string fileName, string line) {

	fstream Myfile;
	Myfile.open(fileName, ios::out | ios::app);

	if (Myfile.is_open()) {

		Myfile <<line<<endl;
		
		Myfile.close();
	}


}

void addClient() {

	stPanckInfo client;
	client = readClient();
	string line = convertRecoredToLine(client);
	vClients.push_back(client);
	addDataLineToFile(clientsFileName, line);
}

void readUsers() {

	char ch = 'y';
	do {
		addClient();
		cout << " CLIENT ADED SUCUCFULLY  : Do You Want To Add More Clint :" << endl;
		cin >> ch;
	} while (ch == 'y' || ch == 'Y');
}


vector<stPanckInfo> loadClientDataFromFile(string fileName) {

	vector<stPanckInfo> vClients;

	fstream MyFile;
	MyFile.open(fileName, ios::in);

	if (MyFile.is_open()) {

		string line;
		stPanckInfo cl;

		while (getline(MyFile, line)) {

			cl = convertLineToRecored(line);
			vClients.push_back(cl);
		}

		MyFile.close();
	}

	return vClients;
}

void printClientInfo(stPanckInfo info) {

	cout << "|" << setw(15) << info.acoutNumber;
	cout << "|" << setw(10) << info.pinCode;
	cout << "|" << setw(40) << info.name;
	cout << "|" << setw(12) << info.phone;
	cout << "|" << setw(10) << info.acountPalance;

}

double sumOfTotalAmount() {

	double sum = 0;

	for (stPanckInfo c : vClients) {
		sum += c.acountPalance;
	}

	return sum;
}

void printClientsData(vector<stPanckInfo> Clients) {


	system("cls");

	cout << "\n\t\t\t\t Clients List (" << Clients.size() << ") Client(s).\n";
	cout << "-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";

	cout << "|" <<left<<setw(15) << "Acount Number";
	cout << "|" <<left<<setw(10) << "Pin code";
	cout << "|" <<left<<setw(40) << "client Name";
	cout << "|" <<left<<setw(12) << "phone";
	cout << "|" <<left<<setw(10) << "Balance";

	cout << "\n-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";

	for (stPanckInfo &infoCl : Clients) {
		printClientInfo(infoCl);
		cout << endl;
	}
	cout << "\n-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";
	cout << "\n\n============= total sum = " << sumOfTotalAmount() << " ==============" << endl;
}

void printClientCard(stPanckInfo cl) {

	cout << "------------------------------------\n";
	cout << "Acount Number :" << cl.acoutNumber << endl;
	cout << "pin code :" << cl .pinCode << endl;
	cout << "name :" << cl.name << endl;
	cout << "phone number :" << cl.phone << endl;
	cout << "Balance :" << cl.acountPalance << endl;
	cout << "-------------------------------------\n";
}

bool findClientbyAcountNumber(string acountNumber ,vector<stPanckInfo> vClients ,stPanckInfo &claint) {


	for (stPanckInfo c : vClients ) {

		if (c.acoutNumber == acountNumber) {
			claint = c;
			return true;
		}
	}
	return false;
}

bool markClientForDelete(string acountNumber, vector<stPanckInfo>& vClients) {

	for (stPanckInfo& c : vClients) {

		if (c.acoutNumber == acountNumber) {
			c.markedDelete = true;
			return true;
		}
	}
	return false;
}

void saveClientDataToFille(string FileName, vector<stPanckInfo> vClients) {

	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string line = "";

	if (MyFile.is_open()) {

		for (stPanckInfo c : vClients) {

			if (c.markedDelete == false) {
				line = convertRecoredToLine(c);
				MyFile << line << endl;
			}

		}

		MyFile.close();

	}


}

bool deleteClieantByAcountNumber(string acountNumber , vector<stPanckInfo>& vClients) {

	stPanckInfo client;
	char choise = 'n';

	if (findClientbyAcountNumber(acountNumber, vClients, client)) {

		printClientCard(client);
		
		cout << "Are you shure you want to delete these client ? (y) (n) :" << endl;
		cin >> choise;

		if (choise == 'y' || choise == 'Y') {

			markClientForDelete(acountNumber, vClients);
			saveClientDataToFille(clientsFileName, vClients);

			vClients = loadClientDataFromFile(clientsFileName);

			cout << "client Deleted succuffuly" << endl;
			return true;
		}
	}
	else {

		cout << "\n client with acount number (" << acountNumber << ") is Not Found ." << endl;
	}
	return false;
}

void updateClientsInfo(string acountNumber, vector<stPanckInfo> &vClients) {

	stPanckInfo client;
	
	char choise;

	if (findClientbyAcountNumber(acountNumber, vClients, client)) {

		printClientCard(client);
		cout << "are you shure that do you want to update this client info :" << endl;
		cin >> choise;
		
		if (choise =='Y' || choise == 'y') {

			for (stPanckInfo& c : vClients) {

				if (c.acoutNumber == acountNumber) {

					c = updateClients(acountNumber);
					break;
				}
				
			}
			saveClientDataToFille(clientsFileName, vClients);
			cout << "clent aupdated succufuly." << endl;
		}

	}
	else {
		cout << "client with acount number (" << acountNumber << ") not found ." << endl;
		
	}

}

void updateTotalBalance(string acountNumber, double amount, enTrnaction tranaction) {

	

		for (stPanckInfo& c : vClients) {
			if (c.acoutNumber == acountNumber) {
				if (tranaction == enTrnaction::deosite1) {
					c.acountPalance = c.acountPalance + amount;
					cout << "done succufully new balance is :" << c.acountPalance << endl;
				}
				else {
					c.acountPalance = c.acountPalance - amount;
					cout << "done succufully new balance is :" << c.acountPalance << endl;
				}
				break;
			}
		}
		saveClientDataToFille(clientsFileName, vClients);
	
}

void depositeFun(string acountNumber) {

	stPanckInfo client;
	double depositeAmount = 0;
	char chosie; 
	if (findClientbyAcountNumber(acountNumber, vClients, client)) {

		cout << "the following are the client detail :" << endl;
		printClientCard(client);

		cout << "plese Enter deposite amount :" << endl;
		cin >> depositeAmount;

		cout << "are you shure you want to complete this trancation :" << endl;
		cin >> chosie;

		if (chosie == 'y' || chosie == 'Y') {
			updateTotalBalance(acountNumber, depositeAmount, enTrnaction::deosite1);
		}
	}
	else {
		cout << "acount Number not found ." << endl;
	}

}

bool cheakWithDraw(double withDwar, double acountBalance) {

	return (withDwar > acountBalance) ? false : true;

}

void withDrawFun(string acountNumber) {

	stPanckInfo client;
	double withDrawAmoun;
	char choise;

	if (findClientbyAcountNumber(acountNumber, vClients, client)) {

		cout << "the following are the client detail :" << endl;
		printClientCard(client);

		cout << "plese Enter with draw amount :" << endl;
		cin >> withDrawAmoun;

		while (!cheakWithDraw(withDrawAmoun, client.acountPalance)) {

			cout << "amoun Exceeds the palance , you can  with draw up to :" << client.acountPalance << endl;
			cout << "pleese Enter another amount:" << endl;
			cin >> withDrawAmoun;

		}

		cout << "are you shure you want to complite the tranaction :" << endl;
		cin >> choise;

		if (choise == 'y' || choise == 'Y') {
			updateTotalBalance(acountNumber, withDrawAmoun, enTrnaction::withDraw1);
		}
	}
	else {
		cout << "clients with this acount number not found." << endl;
	}

}

void goBackToTranactionMunue() {


	cout << "press any key to go back to tranaction Munue .....\n";
	system("pause>0");
	showTransactionMunueScreen();

}

void showWithDrawScreen() {


	system("cls");
	cout << "====================\n";
	cout << "\t With Draw Screen \n";
	cout << "====================\n";

	string acountNumber = readAcountNumber();
	withDrawFun(acountNumber);
}

string readAcountNumber() {

	string acountNum = "";
	cout << "Enter acount Number :" << endl;
	cin >> acountNum;
	return acountNum;
}

void goBackToMainMunue() {

	cout << "press any key to go back to main munue .....\n";
	system("pause>0");
	printMainMunue();
}

void showAddClientScreen() {

	system("cls");
	cout << "===================\n";
	cout << "ADD CLIENT SCREEN \n";
	cout << "===================\n";
	readUsers();

}

void showFindClientScreen() {

	system("cls");
	cout << "===================\n";
	cout << "FIND CLIENT SCREEN \n";
	cout << "===================\n";
	stPanckInfo client;
	string acountNumber = readAcountNumber();
	if (findClientbyAcountNumber(acountNumber, vClients, client)) {
		cout << "client card :" << endl;
		printClientCard(client);
	}
	else {
		cout << "client with acount number (" << acountNumber << ") not exist." << endl;
	}
}

void showDeleteClientScreen() {

	system("cls");
	cout << "===================\n";
	cout << "DELETE CLIENT SCREEN \n";
	cout << "===================\n";

	string acountNumber = readAcountNumber();
	deleteClieantByAcountNumber(acountNumber, vClients);

 }

void showUpdateClientScreen() {

	system("cls");
	cout << "===================\n";
	cout << "DELETE CLIENT SCREEN \n";
	cout << "===================\n";
    
	string acountNumber = readAcountNumber();
	updateClientsInfo(acountNumber, vClients);

}

void showProgramEndScreen() {

	cout << "===================\n";
	cout << "ProGram End :-) \n";
	cout << "===================\n";

}

void showDepositeScreen() {

	system("cls");
	cout << "====================\n";
	cout << "\t Deposite Screen \n";
	cout << "====================\n";

	string acountNumber = readAcountNumber();
	depositeFun(acountNumber);


}

void performUserChoise(enUserChoise choise) {

	
	
		switch (choise)
		{

		case  enUserChoise::showClentsLiest:
		{
			system("cls");
			printClientsData(vClients);
			goBackToMainMunue();
			break;
		}
		case enUserChoise::addClients:
		{
			system("cls");
			showAddClientScreen();
			goBackToMainMunue();
			break;
		}
		case enUserChoise::dleteClient:
		{
			system("cls");
			showDeleteClientScreen();
			goBackToMainMunue();
			break;
		}
		case enUserChoise::findCient: 
		{
			system("cls");
			showFindClientScreen();
			goBackToMainMunue();
			break;
		}
		
		case enUserChoise::updateClient:
		{
			system("cls");
			showUpdateClientScreen();
			goBackToMainMunue();
			break;
		}
		case enUserChoise::transaction:
		{
			system("cls");
			showTransactionMunueScreen();
			goBackToMainMunue();
			break;
		}
		case enUserChoise::Exsit:
		{
			system("cls");
			showProgramEndScreen();
			break;
		}
	
		}
	
}


void printMainMunue() {

	system("cls");
	cout << "=============================================================================\n";
	cout << setw(40) << "Main Menue Screen" << endl;
	cout << "=============================================================================\n\n";
	cout << setw(40) << "[1] show clients List" << endl;
	cout << setw(40) << "[2] add Client" << endl;
	cout << setw(40) << "[3] delete Client" << endl;
	cout << setw(40) << "[4] update client" << endl;
	cout << setw(40) << "[5] find Client" << endl;
	cout << setw(40) << "[6] tranaction" << endl;
	cout << setw(40) << "[7] exist" << endl;
	cout << "=============================================================================\n";
	performUserChoise((enUserChoise)getUserChoise());

}

void performTranactionChoise(enTransactionChoise tra) {

	switch (tra)
	{
	case enTransactionChoise::deposite:
	{

		system("cls");
		showDepositeScreen();
		goBackToTranactionMunue();
		break;
	}
	case enTransactionChoise::withDrow:
	{
		system("cls");
		showWithDrawScreen();
		goBackToTranactionMunue();
		break;
	}
	case enTransactionChoise::totalBalance:
	{
		system("cls");
		printClientsData(vClients);
		goBackToTranactionMunue();
		break;
	}
	case enTransactionChoise::exist: 
	{
		printMainMunue();
		break;
	}

	}


}

void showTransactionMunueScreen() {

	system("cls");

	cout << "================================================================\n";
	cout << "\t\t\t Transaction Screen" << endl;
	cout << "=================================================================\n";
	cout << "\t\t\t [1] deposite" << endl;
	cout << "\t\t\t [2] WithDrow" << endl;
	cout << "\t\t\t [3] Total Balance" << endl;
	cout << "\t\t\t [4] Main Munue" << endl;
	cout << "=================================================================\n";
	performTranactionChoise((enTransactionChoise)getUserChoise());

}

int main() {


	srand((unsigned)time(NULL));

	vClients = loadClientDataFromFile(clientsFileName);
	printMainMunue();

	return 0;
}