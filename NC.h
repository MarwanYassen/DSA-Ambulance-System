#pragma once
#include"Car.h"
#include"LinkedQueue.h"
#include<string>
using namespace std;
class NC :public Car {

public:
	NC(string st = "Ready", int id = 0) : Car(st, id) {
		cType = "NCar";
	}
	NC(int id) {
		Car("Ready", id);
		cType = "NCar";
	}
};