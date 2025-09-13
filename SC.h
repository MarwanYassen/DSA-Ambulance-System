#pragma once
#include"Car.h"
#include"LinkedQueue.h"
#include<string>
using namespace std;
class SC :public Car {
public:
	SC(string st="Ready", int id = 0) : Car(st, id) {
		cType = "SCar";
	}
	SC(int id) {
		Car("Ready", id);
		cType = "SCar";
	}
};