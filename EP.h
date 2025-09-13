#pragma once
#include"priQueue.h"
#include"Patient.h"
#include<string>
using namespace std;
class EP :public Patient {
private:
	int severity;
public:
	EP(int id, int hid, int r, int d, int s = 0): Patient(id, hid, r, d), severity(s) {
		pType = "EP";
	}
	int getSeverity() {
		return severity;
	}
};