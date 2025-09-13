#pragma once
#include"LinkedQueue.h"
#include"Patient.h"
#include<string>
using namespace std;
class NP:public Patient{
private:
public:
	NP(int id = 0, int hid = 0, int r = 0, int d = 0): Patient(id, hid, r, d) {
		pType = "NP";
	}
};