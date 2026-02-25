#pragma once

#include<iostream>
using namespace std;

namespace myMathLip {

	int mySum(int a, int b , int c = 0 , int d =0) {
		return (a + b + c + d);
	}

	double mySum(double a, double b , double c = 0 , double d = 0) {
		return (a + b + c + d);
	}

	int getRandomNumber(int from, int to) {
		return rand() % (to - from + 1) + from;
	}

	
}