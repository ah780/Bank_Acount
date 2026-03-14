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
void showMaengeUserScreen();

const string clientsFileName = "clients.txt";
const string usersFileName = "users.txt";
vector<stPanckInfo> vClients;

enum enUserChoise {showClentsLiest = 1 , addClients = 2 , dleteClient = 3, updateClient = 4 , findCient =5 
	 , transaction = 6 , manegeUser=7 ,Exsit = 8 };

enum enTransactionChoise {

	deposite = 1 , withDrow = 2 , totalBalance = 3 , exist = 4
};

enum enTrnaction {
	deosite1 = 1 , withDraw1 = 2
};

enum enPermishion {

	eall = -1 , pshowClientLins = 1, paddNewClient = 2, pdeleteClient = 4, pupdateClient = 8
	, pfindClient = 16, pshowTransactiom = 32, pmanegaUser = 64

};

enum enManegeUser {

	eListUser = 1, eAddNewUser = 2, eDleeteUser = 3, eUpdateUser = 4, eFindUser = 5, eMAinMunue = 6

};

struct stUser {

	string userName;
	string userPasword;
	short permishion;
	bool markForDelete = false;
};

stUser currentUser;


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

stUser convertLineToRecoredUSer(string line, string sep = "#//#") {

	stUser user;

	vector<string> v = splitString(line, sep);

	user.userName = v[0];
	user.userPasword = v[1];
	user.permishion = stoi(v[2]);

	return user;

}

string convertRecoredToLineUser(stUser user, string sep = "#//#") {

	string line;

	line += user.userName + sep;
	line += user.userPasword + sep;
	line += to_string(user.permishion);
	return line;
}

void addUserToFile(string line) {

	fstream MyFile;
	MyFile.open(usersFileName, ios::out | ios::app);

	if (MyFile.is_open()) {
		MyFile << endl;
		MyFile << line << endl;
		MyFile.close();
	}
	
}

vector<stUser> loadUserDateFromFile(string fileName) {

	vector<stUser> vUser;
	fstream MyFile;
	MyFile.open(fileName, ios::in);

	if (MyFile.is_open()) {

		string line;
		stUser user;

		while (getline(MyFile, line)) {

			if (line != "") {
				user = convertLineToRecoredUSer(line);
				vUser.push_back(user);
			}
		}
		MyFile.close();
	}
	return vUser;
}


bool cheackUserExsistByUserName(string userName, stUser& user) {

	vector<stUser> vUsers = loadUserDateFromFile(usersFileName);

	for (stUser u : vUsers) {

		if (u.userName == userName) {
			user = u;
			return true;
		}
	}
	return false;
}

short getUserChoise() {

	short choise;
	cout << "choise what do you want to do from [1] to [6] ?\n";
	cin >> choise;
	return choise;
}

void goBacToManegeUserScreen() {

	cout << "prees any key to go back to manege user screen....." << endl;
	system("pause>0");
	showMaengeUserScreen();
}

void printUserCard(stUser user) {

	cout << "==========" << endl;
	cout << "user Card" << endl;
	cout << "==========" << endl;

	cout << "------------------------------------\n";
	cout << " User name : "<<user.userName<< endl;
	cout << "user Pasword :" <<user.userPasword<< endl;
	cout << "user premishion :" << user.permishion << endl;
	cout << "-------------------------------------\n";
}

void printUserInfo(stUser user) {

	cout << "|" << setw(15) << user.userName;
	cout << "|" << setw(10) << user.userPasword;
	cout << "|" << setw(40) << user.permishion;

}

void listAllUser() {

	

	vector<stUser> vUser = loadUserDateFromFile(usersFileName);

	cout << "\n\t\t\t\t Users List (" << vUser.size() << ") User(s).\n";
	cout << "-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";
	cout << "|" << left << setw(15) << "user name";
	cout << "|" << left << setw(10) << "user paswoord";
	cout << "|" << left << setw(40) << "user permidhion";
	cout << "\n-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";

	for (stUser& user : vUser) {
		printUserInfo(user);
		cout << endl;
	}
	cout << "\n-------------------------------------------------------------------";
	cout << "------------------------------------\n\n";


}


short readPermishion() {

	char choise = 'y';
	short permishion = 0;

	cout << "do you want to give full permishin :" << endl;
	cin >> choise;

	if (toupper(choise) == 'Y')
		return -1;

	cout << "do you want to give acces to :" << endl;

	cout << "do you want to give acces to show client list [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 1;

	cout << "do you want to give acces to add new client  [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 2;

	cout << "do you want to give acces to delete client [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 4;

	cout << "do you want to give acces to update  client [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 8;

	cout << "do you want to give acces to find client [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 16;

	cout << "do you want to give acces to show tranaction [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 32;


	cout << "do you want to give acces to mange users [y] or [n] :" << endl;
	cin >> choise;
	if (toupper(choise) == 'Y')
		permishion += 64;

	return permishion;
}

stUser readUser2(stUser user) {

	cout << "Enter user name :" << endl;
	getline(cin >> ws, user.userName);

	stUser temp;

	while (cheackUserExsistByUserName(user.userName, temp)) {

		cout << "user with this user name exsist ." << endl;
		cout << "Enter another user name :" << endl;
		getline(cin >> ws, user.userName);
	}

	cout << "Enter paswoord :" << endl;
	cin >> user.userPasword;

	user.permishion = readPermishion();

	return user;
}

void addUSer() {

	stUser newUser;
	newUser = readUser2(newUser);
	string line = convertRecoredToLineUser(newUser);
	addUserToFile(line);
}

void showAddUserScreen() {

	cout << "=================" << endl;
	cout << "add user screen" << endl;
	cout << "=================" << endl;
	
	char choise = 'Y';

	do {
		addUSer();
		cout << "do you want to add another user [y] [n]  ?" << endl;
		cin >> choise;
	} while (choise == 'y' || choise == 'Y');

}

void showFindUserScreen() {

	cout << "=================" << endl;
	cout << "find User Screen" << endl;
	cout << "=================" << endl;
	
	string userName;
	stUser user;
	cout << "Enter user name :" << endl;
	getline(cin >> ws, userName);

	if (cheackUserExsistByUserName(userName, user)) {

		cout << "User Exsist ." << endl;
		printUserCard(user);
	}
}

void saveUserDateToFile(string fileName, vector<stUser> vUser) {

	fstream MyFile;
	MyFile.open(fileName, ios::out);

	string line = "";

	if (MyFile.is_open()) {

		for (stUser user : vUser) {
			
			if (user.markForDelete == false) {
				line = convertRecoredToLineUser(user);
				MyFile << line << endl;
			}
		}
		MyFile.close();
	}

}

bool markUserFoDelete(string userName , vector<stUser> &vUser) {


	for (stUser& user : vUser) {

		if (user.userName == userName) {
			user.markForDelete = true;
			return true;
		}

	}
	return false;
}

void deleteUser() {

	stUser user;
	vector<stUser> vUSer = loadUserDateFromFile(usersFileName);

	cout << "Enter user Name :" << endl;
	getline(cin >> ws, user.userName);
	
	while (!cheackUserExsistByUserName(user.userName, user)) {
		
		cout << "user name you intereed is not Exsist ." << endl;
		cout << "Enter a vaild user name :" << endl;
		getline(cin >> ws, user.userName);
	}

	if (user.userName == "admin") {
		cout << "you cant delete admin ." << endl;
		return;
	}

	printUserCard(user);

	char choise;
	cout << "are you shure you want to delete this user [y] [n] :" << endl;
	cin >> choise;

	if (choise == 'y' || choise == 'Y') {
		markUserFoDelete(user.userName, vUSer);
		saveUserDateToFile(usersFileName, vUSer);
		vUSer = loadUserDateFromFile(usersFileName);
		cout << "user Deleteted succufully" << endl;
		return;
	}

}

void showDeleteUSerScreen() {

	cout << "===================" << endl;
	cout << "delete User Screen" << endl;
	cout << "===================" << endl;
	deleteUser();
}

stUser newUserInfo(stUser user) {

	cout << "Enter paswoord :" << endl;
	cin >> user.userPasword;

	user.permishion = readPermishion();
	return user;
}


void updateVector(string userName, vector<stUser> &vUser) {

	for (stUser& user : vUser) {

		if (user.userName == userName) {
			user = newUserInfo(user);
			return;
		}

	}

}


void updateUser() {

	string userName;
	vector<stUser> vUser = loadUserDateFromFile(usersFileName);
	cout << "Enter user name :" << endl;
	getline(cin >> ws, userName);

	stUser user;

	while (!cheackUserExsistByUserName(userName, user)) {
		cout << "user with this user name does not Exsist ." << endl;
		cout << "Enter a vaild user name :" << endl;
		getline(cin >> ws, userName);
	}

	printUserCard(user);
	char choise = 'y';

	cout << "are you shure you want to update this user [y] [n] :" << endl;
	cin >> choise;

	if (choise == 'y' || choise == 'Y') {
		
		 updateVector(userName, vUser);
		 saveUserDateToFile(usersFileName, vUser);
		cout << "user updated ." << endl;
	}
}

void showUpdateUserScreen() {

	cout << "===================" << endl;
	cout << "update user screen" << endl;
	cout << "===================" << endl;
	updateUser();
}

void performUserOption(enManegeUser choise) {

	switch (choise) {

	case enManegeUser::eListUser: {
		system("cls");
		listAllUser();
		goBacToManegeUserScreen();
		break;
	}
	case enManegeUser::eAddNewUser: {

		system("cls");
		showAddUserScreen();
		goBacToManegeUserScreen();
		break;
	}
	case enManegeUser::eFindUser: {

		system("cls");
		showFindUserScreen();
		goBacToManegeUserScreen();
	}
	case enManegeUser::eDleeteUser: {

		system("cls");
		showDeleteUSerScreen();
		goBacToManegeUserScreen();
	}
	case enManegeUser::eUpdateUser: {

		system("cls");
		showUpdateUserScreen();
		goBacToManegeUserScreen();
	}

	case enManegeUser::eMAinMunue: {
		printMainMunue();
	}

    
	}


}

void showMaengeUserScreen() {

	system("cls");

	cout << "================================================================\n";
	cout << "\t\t\t manege User" << endl;
	cout << "=================================================================\n";
	cout << "\t\t\t [1] show users list" << endl;
	cout << "\t\t\t [2] add new user" << endl;
	cout << "\t\t\t [3] delete user" << endl;
	cout << "\t\t\t [4] update user" << endl;
	cout << "\t\t\t [5] find user" << endl;
	cout << "\t\t\t [6] go back to main munue" << endl;
	cout << "=================================================================\n";
	performUserOption((enManegeUser)getUserChoise());
}


bool cheackUserPermishion(short userChoise ) {

	if (currentUser.permishion == -1)
		return true;

	short binaryChoiseNumber = pow(2, userChoise - 1);
	return ((currentUser.permishion & binaryChoiseNumber) == binaryChoiseNumber);
}



void dontHaveBermwshionScreenMainMunue() {

	system("cls");
	cout << "*******************************" << endl;
	cout << "\t\t you dont have permishion" << endl;
	cout << "\t\t plese cnnect with admin" << endl;
	cout << "*******************************" << endl;
	cout << "press any key to go back to main munue......." << endl;
	system("pause>0");
	printMainMunue();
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


void logInUser() {


	cout << "Enter user name :" << endl;
	getline(cin >> ws, currentUser.userName);

	stUser u;

	while (!cheackUserExsistByUserName(currentUser.userName , u)) {
		cout << "user with this user name does not exsist ." << endl;
		cout << "Enter a vaild user name :" << endl;
		getline(cin >> ws, currentUser.userName);
	}
	
	cout << "Enter pasword :" << endl;
	cin >> currentUser.userPasword;
	while (u.userPasword != currentUser.userPasword) {
		cout << "Wrong paswoord :" << endl;
		cin >> currentUser.userPasword;
	}

	currentUser = u;

}

void logInScreen() {

	cout << "===================\n";
	cout << "log in screen \n";
	cout << "===================\n";
    logInUser();
	printMainMunue();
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
			if (cheackUserPermishion(1)) {
				system("cls");
				printClientsData(vClients);
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		case enUserChoise::addClients:
		{

			if (cheackUserPermishion(2)) {
				system("cls");
				showAddClientScreen();
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		case enUserChoise::dleteClient:
		{
			if (cheackUserPermishion(3)) {
				system("cls");
				showDeleteClientScreen();
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		case enUserChoise::findCient: 
		{
			if (cheackUserPermishion(4)) {
				system("cls");
				showFindClientScreen();
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		
		case enUserChoise::updateClient:
		{
			if (cheackUserPermishion(5)) {
				system("cls");
				showUpdateClientScreen();
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		case enUserChoise::transaction:
		{
			if (cheackUserPermishion(6)) {
				system("cls");
				showTransactionMunueScreen();
				goBackToMainMunue();
			}
			else
				dontHaveBermwshionScreenMainMunue();
			break;
		}
		case enUserChoise::manegeUser:
		{
			if (cheackUserPermishion(7)) {
				system("cls");
				showMaengeUserScreen();
				goBackToMainMunue();
			}
			else {
				dontHaveBermwshionScreenMainMunue();
			}
			break;
		}
		case enUserChoise::Exsit:
		{
			system("cls");
			logInScreen();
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
	cout << setw(40) << "[7] manege User" << endl;
	cout << setw(40) << "[8] log out " << endl;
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
	

	logInScreen();

	return 0;
}