#pragma once

#include<iostream>
#include <string>


using namespace std;

 namespace myInputLip {

	 int readIntegerNumber() {

		 int num;
		 cin >> num;
		 return num;
	 }

	 string readString() {

		 string s;
		 getline(cin , s);
		 return s;
	 }

	 float readFloatNumber() {

		 float number;
		 cout << "plese inter number ?" << endl;
		 cin >> number;
		 return number;
	 }

	 int readPositveNumber() {

		 int number;

		 do {
			 cout << "Enter Positve Number :" << endl;
			 cin >> number;
		 } while (number < 0);
		 return number;
	 }

	 int readNumberInrange(int from, int to) {
		 int number;
		 do {
			 cout << "Enter number Inrange from [" << from << "] to [" << to << "] :\n";
			 cin >> number;
		 } while (number < from || number >to);
		 return number;
	 }

	 void readIntegerArrayFromUser(int arr[], int length) {

		 for (int i = 0; i < length; i++) {
			 cout << "Enter element number [" << i + 1 << "] : \n";
			 cin >> arr[i];
		 }
	 }

	 char vaildateCharInputYesOrNo() {

		 char c;

		 while (true) {

			 
			 
			 cin >> c;

			 if (cin.fail()) {
				 cin.clear();
				 cin.ignore(numeric_limits<streamsize>::max(), '\n');
				 cout << "plese inter a vaild y or n :" << endl;
			 }

			 if (c == 'y' || c == 'Y' || c == 'n' || c == 'N') {
				 return c;
			 }
			 
		 }

		 return c;
	 }


}

