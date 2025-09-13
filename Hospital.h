#pragma once
#include"SP.h"
#include"NP.h"
#include"EP.h"
#include"NC.h"
#include"SC.h"

#include "OCPriQueue.h"
#include"LinkedQueue.h"
#include"priQueue.h"
#include "NPQueue.h"
#include<iostream>
#include "Organizer.h"

class Hospital {
private:
	int HospID;
	LinkedQueue<SC*>SCQueue;
	LinkedQueue<NC*>NCQueue;
	priQueue<EP*>EPQueue;
	NPQueue NQueue;
	LinkedQueue<SP*>SPQueue;
	priQueue<Car*> CheckupList;
public:
	Hospital() {
		HospID = 0;
	}
	int SCcount() {
		return SCQueue.getCount();
	}
	int NCcount() {
		return NCQueue.getCount();
	}


	void SCID() {
		Node<SC*>* currentNode = SCQueue.getFront();

		while (currentNode != nullptr) {
			SC* currentC = currentNode->getItem();
			std::cout << currentC->getCarID() << ", ";
			currentNode = currentNode->getNext();
		}
		std::cout << std::endl;
	}


	void NCID() {
		Node<NC*>* currentNode = NCQueue.getFront();

		while (currentNode != nullptr) {
			NC* currentC = currentNode->getItem();
			std::cout << currentC->getCarID() << ", ";
			currentNode = currentNode->getNext();
		}
		std::cout << std::endl;
	}


	void PrintNPID() {
		Node<NP*>* currentNode = NQueue.getFront();

		while (currentNode != nullptr) {
			NP* currentP = currentNode->getItem();
			std::cout << currentP->getPID() << ", ";
			currentNode = currentNode->getNext();
		}
		std::cout << std::endl;
	}
	void PrintSPID() {
		Node<SP*>* currentNode = SPQueue.getFront();

		while (currentNode != nullptr) {
			SP* currentP = currentNode->getItem();
			std::cout << currentP->getPID() << ", ";
			currentNode = currentNode->getNext();
		}
		std::cout << std::endl;
	}

	void PrintEPID() {
		int pri=0;
		priNode<EP*>* currentNode = EPQueue.getHead();

		while (currentNode != nullptr) {
			EP* currentP = currentNode->getItem(pri);
			std::cout << currentP->getPID() << ", ";
			currentNode = currentNode->getNext();
		}
		std::cout << std::endl;
	}

	void printCheckup() {
		priNode<Car*>* ptr = CheckupList.getHead();
		int SCount = 0, NCount = 0;
		int pri = 0;
		while (ptr) {
			if (ptr->getItem(pri)->getCarType() == "SCar") {
				SCount++;
			}
			else {
				NCount++;
			}
			ptr = ptr->getNext();
		}
		std::cout << "Checkup List: " << SCount << " SCars, " << NCount << " NCars" << std::endl;
	}

	//car from free to out
	void RequestCar(int timestep, OCPriQueue& outCars, Patient* p, char type) {
		int arrivalTime;
		SC* sc;
		if (type=='s') {
			SCQueue.peek(sc);
			sc->setAssignedPatient(p);
			arrivalTime = (p->getDistance() / sc->getSSpeed()) + timestep;
			p->setPickTime(arrivalTime);
			SCQueue.dequeue(sc);
			outCars.enqueue(sc, -arrivalTime);
			sc->setCarStatus("Assigned");
			sc->addBusyTime(2 * (arrivalTime - timestep));
		}
		if (type=='n') {
			NC* nc;
			NCQueue.peek(nc);
			nc->setAssignedPatient(p);
			arrivalTime = (p->getDistance() / nc->getNSpeed()) + timestep;
			p->setPickTime(arrivalTime);
			NCQueue.dequeue(nc);
			outCars.enqueue(nc, -arrivalTime);
			nc->setCarStatus("Assigned");
			nc->addBusyTime(2 * (arrivalTime - timestep));
		}
	}
	//car from back to free or checkuplist
	void CheckArrivalCar(int timestep, priQueue<Car*> BackCar, LinkedQueue<Patient*>finishList) {
		Car* c;
		int arrivalTime;
		if (!BackCar.isEmpty()) {
			BackCar.peek(c, arrivalTime);
			arrivalTime = -arrivalTime;
			if (timestep == arrivalTime) {
				int temp;
				BackCar.dequeue(c, temp);
				if (!c->getIsFailed()) {

					//move patient to finish list if the patient didn't cancel
					if (c->getAssigendPatient() == nullptr)
					{
						finishList.enqueue(c->getAssigendPatient());
						c->setAssignedPatient(nullptr);
					}
					if (c->getCarType() == "NCar") {
						NC* nc = static_cast<NC*>(c);
						nc->setCarStatus("Ready");
						NCQueue.enqueue(nc);
					}
					else {
						SC* sc = static_cast<SC*>(c);
						sc->setCarStatus("Ready");
						SCQueue.enqueue(sc);
					}
				}
				else {
					if (c->getCarType() == "NCar") {
						CheckupList.enqueue(c, -(arrivalTime + c->getNCarCheckTime()));
					}
					else {
						CheckupList.enqueue(c, -(arrivalTime + c->getSCarCheckTime()));
					}
					c->setCarStatus("Checkup");
					c->setCheckTimeStart(arrivalTime);
				}
			}
		}
	}
	void checkFixed(int timestep) {
		Car* c = nullptr;
		int freeTime;
		CheckupList.peek(c, freeTime);
		freeTime = -freeTime;
		bool fixed = false;
		if (c && c->getCarType() == "SCar") {
			if (timestep == freeTime) {
				c->setIsFailed(false);
				c->setCarStatus("Ready");
				CheckupList.dequeue(c, freeTime);
				SCQueue.enqueue(static_cast<SC*>(c));
				fixed = true;
			}
		}
		else if (c && c->getCarType() == "NCar") {
			if (timestep == freeTime) {
				c->setIsFailed(false);
				c->setCarStatus("Ready");
				CheckupList.dequeue(c, freeTime);
				NCQueue.enqueue(static_cast<NC*>(c));
				fixed = true;
			}
		}
		if (fixed) {
			checkFixed(timestep);
		}
	}
	void enqueueFailedNP(NP* NPatient) {
		Node<NP*>* front = NQueue.getFront();
		Node<NP*>* newPatient = new Node<NP*>(NPatient);
		newPatient->setNext(front);
		NQueue.setFront(newPatient);
	}

	void addEP(EP* p, int s) {
		EPQueue.enqueue(p, s);
	}

	void addNP(NP* p) {
		NQueue.enqueue(p);
	}

	void addSP(SP* p) {
		SPQueue.enqueue(p);
	}

	bool AssignEP(int timestep, OCPriQueue&outcars) {
		if (!EPQueue.isEmpty()) {
			EP* patient;
			int severity;
			NC* nCar;
			if (!NCQueue.isEmpty()) {
				EPQueue.dequeue(patient, severity);
				RequestCar(timestep, outcars, patient, 'n');
				return true;
			}
			SC* sCar;
			if (!SCQueue.isEmpty()) {
				EPQueue.dequeue(patient, severity);
				RequestCar(timestep, outcars, patient, 's');
				return true;
			}
		}
		return false;
	}

	bool AssignSP(int timestep, OCPriQueue& outcars) {
		if (!SPQueue.isEmpty()) {
			SP* patient;
			SC* sCar;
			if (!SCQueue.isEmpty()) {
				SPQueue.dequeue(patient);
				RequestCar(timestep, outcars, patient, 's');
				return true;
			}
		}
		return false;
	}
	bool AssignNP(int timestep, OCPriQueue& outcars) {
		if (!NQueue.isEmpty()) {
			NP* patient;
			NC* nCar;
			if (!NCQueue.isEmpty()) {
				NQueue.dequeue(patient);
				RequestCar(timestep, outcars, patient, 'n');
				return true;
			}
		}
		return false;
	}
	void enqueueFailedSP(SP* SPatient) {
		Node<SP*>* front = SPQueue.getFront();
		Node<SP*>* newPatient = new Node<SP*>(SPatient);
		newPatient->setNext(front);
		SPQueue.setFront(newPatient);
	}

	void enqueueFailedEP(EP* EPatient) {
		EPQueue.enqueue(EPatient, 11);
	}

	void setHID(int id) {
		HospID = id;
	}

	LinkedQueue<SC*>& getSCQueue() {
		return SCQueue;
	}
	void addSC(int id) { SCQueue.enqueue(new SC(id)); }

	LinkedQueue<NC*>& getNCQueue() {
		return NCQueue;
	}
	void addNC(int id) { NCQueue.enqueue(new NC(id)); }

	priQueue<EP*>& getEPQueue() {
		return EPQueue;
	}

	NPQueue& getNQueue() {
		return NQueue;
	}

	LinkedQueue<SP*>& getSPQueue() {
		return SPQueue;
	}

	int getHID() {
		return HospID;
	}

	friend std::ostream& operator<<(std::ostream& os, const Hospital& hospital) {
		os << hospital.HospID;
		return os;
	}
};