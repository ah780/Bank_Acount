#pragma once

#include<string>
#include<iostream>
#include<vector>
using namespace std;

namespace MyStringLip {


	

	void printFirstLaterForEachWord(string str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				cout << str.at(i) << endl;
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}
	}

	void upperCaseForFirstLaterForEachWord(string& str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				str[i] = toupper(str[i]);
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}

	}

	string LwerCaseForFirstLaterForEachWord(string str) {

		bool isFirst = true;

		for (int i = 0; i < str.length(); i++) {

			if (str.at(i) != ' ' && isFirst) {
				str[i] = tolower(str[i]);
			}
			isFirst = (str.at(i) == ' ' ? true : false);
		}
		return str;
	}

	string upperCaseAllLaters(string str) {


		for (int i = 0; i < str.length(); i++) {

			if (str[i] != ' ') {
				str[i] = toupper(str[i]);
			}
		}
		return str;
	}

	string toLowerCaseAllLeters(string str) {

		for (int i = 0; i < str.length(); i++) {

			if (str[i] != ' ') {
				str[i] = tolower(str[i]);
			}

		}
		return str;
	}

	char invertCharCase(char ch) {

		return (isupper(ch) ? tolower(ch) : toupper(ch));

	}

	string invertAllCharacter(string str) {

		for (int i = 0; i < str.length(); i++) {
			str[i] = invertCharCase(str[i]);
		}
		return str;
	}

	short countSmallLaters(string str) {

		short small = 0;

		for (char ch : str) {
			if (islower(ch))
				small++;
		}

		return small;
	}

	short countCapitalLaters(string str) {

		short capital = 0;
		for (char ch : str) {

			if (isupper(ch))
				capital++;
		}
		return capital;
	}

	enum enWhattToCount {

		smallLaters = 0, capitalLaters = 1 , countAll = 2

	};

	short whatToCount(string str, enWhattToCount whatToCount = enWhattToCount::countAll) {


		if (whatToCount == enWhattToCount::countAll)
			return str.length();


		short counter = 0;

		for (int i = 0; i < str.length(); i++) {

			if (whatToCount == enWhattToCount::capitalLaters && isupper(str[i]))
				counter++;
			if (whatToCount == enWhattToCount::smallLaters && islower(str[i]))
				counter++;

		}

		return counter;
	}

	short countCharInString(string str, char ch, bool matchCase = true) {

		short counter = 0;

		for (char c : str) {

			if (matchCase) {
				if (c == ch)
					counter++;
			}
			else {
				if (tolower(c) == tolower(ch)) {
					counter++;
				}
			}
		}

		return counter;
	}

	bool isVowel(char ch) {

		char c = tolower(ch);

		return ((c == 'i') || (c == 'e') || (c == 'o') || (c == 'u') || (c == 'a'));
	}

	short countVowels(string str) {

		short counter = 0;
		for (char c : str) {
			if (isVowel(c))
				counter++;
		}
		return counter;
	}

	void printVowels(string str) {

		cout << "vowels are : ";
		for (char c : str) {
			if (isVowel(c))
				cout << c << "  ";
		}
		cout << endl;
	}

	void printEachWordInString(string str) {


		string delm = " ";
		short pos = 0;
		string word = "";

		while ((pos = str.find(delm)) != str.npos) {

			word = str.substr(0, pos);

			if (word != "") {
				cout << word << endl;
			}

			str.erase(0, pos + delm.length());
		}

		if (str != "")
			cout << str << endl;


	}

	vector<string> splitString(string str, string delm) {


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

	string join(vector<string> v, string delm) {

		string str = "";

		for (string& s : v) {
			str += s + delm;
		}
		return str.substr(0, str.length() - delm.length());
	}

	string join(string arr[], short length, string delm) {


		string str = "";

		for (short i = 0; i < length; i++) {
			str += arr[i] + delm;
		}
		return str.substr(0, str.length() + delm.length());
	}

	string reverseWord(string str) {

		string reverse = "";

		vector<string> v = splitString(str, " ");

		vector<string>::iterator iter = v.end();

		while (iter != v.begin()) {
			iter--;
			reverse += *iter + " ";
		}

		return reverse.substr(0, reverse.length() - 1);
	}

	string replace(string str, string originString, string newString) {

		short pos = str.find(originString);


		while (pos != str.npos) {
			str.replace(pos, newString.length(), newString);
			pos = str.find(originString);
		}
		return str;
	}

	string replaceUsingSplit(string str, string originString, string newString, bool matchCase = true) {

		vector<string> v = splitString(str, " ");

		for (string& s : v) {

			if (matchCase) {

				if (originString == s) {
					s = newString;
				}

			}
			else {

				if (toLowerCaseAllLeters(originString) == toLowerCaseAllLeters(s)) {
					s = newString;
				}


			}

		}
		return join(v, " ");

	}

	string removePunctuations(string str) {

		string s = "";

		for (short i = 0; i < str.length(); i++) {

			if (!ispunct(str[i])) {
				s += str[i];
			}

		}
		return s;
	}

}
