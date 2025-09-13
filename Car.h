#pragma once
#include<string>
#include"Patient.h"
using namespace std;
class Car {
private:
	string carStatus;
	Patient* AssignedPatient;
	int CarID;
protected:
	string cType;
	int HID;
	static int SCarSpeed;
	static int NCarSpeed;
	static int OutCarFP;
	static int SCarCheckTime;
	static int NCarCheckTime;
	static int TotalBusyTime;
	int CheckTimeStart;
	bool isFailed;
public:
	Car(string s = "Ready", int id = 0) {
		carStatus = s;
		CarID = id;
		AssignedPatient = nullptr;
		isFailed = false;
	}
	int getCarID() {
		return CarID;
	}
	//car from out to back
	bool CheckPickUp(int timestep, priQueue<Car*>&backCars) {
		if (AssignedPatient->getPickTime() == timestep) {
			carStatus = "Loaded";
			int speed;
			if (cType == "NCar") { speed = NCarSpeed; }
			else speed = SCarSpeed;
			int FinishTime = AssignedPatient->getDistance() / speed + timestep;
			AssignedPatient->setPWT(AssignedPatient->getPickTime() - AssignedPatient->getReqTime());
			AssignedPatient->setFinishTime(FinishTime);
			backCars.enqueue(this, -FinishTime);
			return true;
		}
		return false;
	}

	void outCarFailure(int timestep, priQueue<Car*>& backCars) {
		int arrivalTime = timestep * 2 - AssignedPatient->getAssignTime(); //takes same time to go back
		backCars.enqueue(this, -arrivalTime);
		setCarStatus("Failed");
		isFailed = true;//check for isFailed when dequeuing from backQueue
	}

	Patient* getAssigendPatient() { 
		return AssignedPatient;
	}
	int getAssignedPID() {
		return AssignedPatient->getPID();
	}
	string getCarType() {
		return cType;
	}
	void setAssignedPatient(Patient* AP) {
		AssignedPatient = AP;
	}
	void setCarStatus(string type) {
		carStatus =  type;
	}
	int getHID() {
		return HID;
	}
	static int getNSpeed() {
		return NCarSpeed;
	}
	static void setNSpeed(int s) {
		NCarSpeed = s;
	}
	static int getSSpeed() {
		return SCarSpeed;
	}
	static void setSSpeed(int s) {
		SCarSpeed = s;
	}
	static void setOutCarFP(int f) {
		OutCarFP = f;
	}
	static int getOutCarFP() {
		return OutCarFP;
	}
	static void setSCarCheckTime(int t) {
		SCarCheckTime = t;
	}
	static void setNCarCheckTime(int t) {
		NCarCheckTime = t;
	}
	static int getSCarCheckTime() {
		return SCarCheckTime;
	}
	static int getNCarCheckTime() {
		return NCarCheckTime;
	}
	void setCheckTimeStart(int t) {
		CheckTimeStart = t;
	}
	int getCheckTimeStart() {
		return CheckTimeStart;
	}
	bool getIsFailed() {
		return isFailed;
	}
	static void addBusyTime(int t) {
		TotalBusyTime += t;
	}
	static int getBusyTime() {
		return TotalBusyTime;
	}
	void setIsFailed(bool b) {
		isFailed = b;
	}
};
int Car::SCarSpeed = 0;  // Static member initialization
int Car::NCarSpeed = 0;  // Static member initialization
int Car::OutCarFP = 0;   // Static member initialization
int Car::SCarCheckTime = 0;   // Static member initialization
int Car::NCarCheckTime = 0;   // Static member initialization
int Car::TotalBusyTime = 0; // Static member inititalization