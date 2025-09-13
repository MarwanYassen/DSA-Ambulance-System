#pragma once
#include "Hospital.h"
#include <string>
#include<iostream>
using namespace std;

class Patient {
private:
	int reqtime;
	int picktime;
	int assigntime;
	int distance;
	int PID;
	int FinishTime;
	int WaitTime;
protected:
	int nearHospID;
	string pType;
public:
	Patient(int id = 0,int hid = 0, int r = 0, int d = 0) {
		reqtime = r;
		picktime = 0;
		distance = d;
		PID = id;
		nearHospID = hid;
		pType = "";
	}
	//car from free to out
	int getReqTime() { 
		return reqtime;
	}
	int& getDistance() {
		return distance;
	}
	void setPickTime(int t) {
		picktime = t;
	}
	void setAssignTime(int t) {
		assigntime = t;
	}
	int getAssignTime() {
		return assigntime;
	}
	int getPickTime() {
		return picktime;
	}
	int getPWT() {
		return WaitTime;
	}
	void setPWT(int t) {
		WaitTime = t;
	}
	void setFinishTime(int t) {
		FinishTime = t;
	}
	int getFinishTime() {
		return FinishTime;
	}
	int getPID() {
		return PID;
	}
	int getFT() {
		return FinishTime;
	}
	string getPtype() {
		return pType;
	}
	int getHospID() {
		return nearHospID;
	}
	friend std::ostream& operator<<(std::ostream& os, const Patient& patient) {
		os << patient.PID << "     " << patient.reqtime;
		return os;
	}

};