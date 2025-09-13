#pragma once
#include "Hospital.h"
#include "Car.h"
#include "OCPriQueue.h"
#include <cstdlib>
#include <ctime>
#include"UI.h"
class Organizer {
	int HospCount;
    Hospital* HospitalList;
	priQueue<Car*> BackCarsQueue;
	OCPriQueue OutCarsQueue;
    LinkedQueue<Patient*> PatientList;
	LinkedQueue<Patient*> cancelList;
	LinkedQueue<Patient*> finishList;
    int timestep;
    int** distanceMatrix;
    char mode;
    int patientCount;
public:
    Organizer() {}

    bool isFinishListFull() {
        return (finishList.getCount() == patientCount);
    }

    void PrintFinishPID() {
        Node<Patient*>* currentNode = finishList.getFront();

        while (currentNode != nullptr) {
            Patient* currentP = currentNode->getItem();
            std::cout << currentP->getPID() << ", ";
            currentNode = currentNode->getNext();
        }
        cout << endl;
    }
    //cancel request
    void CheckCancel(int timestep) {
        Patient* p;
        cancelList.peek(p);
        if (p->getReqTime() == timestep)//check if the cancel time (stored as the request time) is the timestep
        {
            cancelList.dequeue(p);
            Car* c = OutCarsQueue.cancelCar(p->getPID());
            if (c) {
                int arrivaltime = 2 * timestep - c->getAssigendPatient()->getAssignTime();
                c->setAssignedPatient(nullptr);
                BackCarsQueue.enqueue(c, -arrivaltime);
            }
        }
    }
    void FailureAction() {
        std::srand(std::time(nullptr));
        int randomFP = 1 + (std::rand() % 100);
        if (randomFP < Car::getOutCarFP()) {
            Car* ptr = OutCarsQueue.getRandomCar();
            ptr->outCarFailure(timestep, BackCarsQueue);
            OutCarsQueue.failCar(ptr);
            Patient* p = ptr->getAssigendPatient();
            int AssignedHospID = p->getHospID();
            if (p->getPtype() == "NP") {
                HospitalList[AssignedHospID].enqueueFailedNP(static_cast<NP*>(p));
            }
            else if (p->getPtype() == "SP") {
                HospitalList[AssignedHospID].enqueueFailedSP(static_cast<SP*>(p));
            }
            else {
                HospitalList[AssignedHospID].enqueueFailedEP(static_cast<EP*>(p));
            }
        }
    }

    void addPatientToHospital() {
        Patient* p = nullptr;
        PatientList.peek(p);
        if (p && p->getReqTime() == timestep) {
            PatientList.dequeue(p);
            if (p->getPtype() == "EP") {
                EP* ep = static_cast<EP*>(p);
                HospitalList[p->getHospID()].addEP(ep, ep->getSeverity());
            }
            else if (p->getPtype() == "NP") {
                NP* np = static_cast<NP*>(p);
                HospitalList[p->getHospID()].addNP(np);
            }
            else if (p->getPtype() == "SP") {
                SP* sp = static_cast<SP*>(p);
                HospitalList[p->getHospID()].addSP(sp);
            }
            addPatientToHospital();
        }
    }

    void assignPatientToCar() {
        for (int j = 1; j <= HospCount; j++) {
            Hospital* ch = &HospitalList[j];
            EP* ep = nullptr;
            int pri;
            ch->getEPQueue().peek(ep, pri);

            if (ep) {
                Hospital* temp = ch;
                bool assigned = false;
                while (!assigned) {
                    if (temp->AssignEP(timestep, OutCarsQueue)) {
                        ep->setAssignTime(timestep);
                        assigned = true;
                    }
                    else {
                        int shortestQueueSize = INT_MAX;
                        int bestHospitalIndex = -1;
                        int shortestDistance = INT_MAX;

                        // Find the hospital with the shortest EP queue
                        for (int i = 1; i <= HospCount; i++) {
                            if (i == j) continue;

                            int currentQueueSize = HospitalList[i].getEPQueue().getCount();
                            int currentDistance = distanceMatrix[j - 1][i - 1];

                            if (currentQueueSize < shortestQueueSize ||
                                (currentQueueSize == shortestQueueSize && currentDistance < shortestDistance)) {
                                shortestQueueSize = currentQueueSize;
                                shortestDistance = currentDistance;
                                bestHospitalIndex = i;
                            }
                        }
                        // Reassign the patient
                        if (bestHospitalIndex != -1) {
                            temp = &HospitalList[bestHospitalIndex];
                            temp->addEP(ep, ep->getSeverity());
                            if (temp->AssignEP(timestep, OutCarsQueue)) {
                                ep->setAssignTime(timestep);
                                assigned = true;
                            }
                        }
                        else {
                            break;
                        }
                    }
                }
            }
            NP* np = nullptr;
            ch->getNQueue().peek(np);
            if (np) {
                if (HospitalList[j].AssignNP(timestep, OutCarsQueue)) {
                    np->setAssignTime(timestep);
                }
            }
            SP* sp = nullptr;
            ch->getSPQueue().peek(sp);
            if (sp) {
                if (HospitalList[j].AssignSP(timestep, OutCarsQueue)) {
                    sp->setAssignTime(timestep);  // Set assignment time
                }
            }
        }
    }

    void MainSimulatorFunction() {
        UI* ui = new UI();
        int SCarSP, NCarSP, OCFP, SCarCheck, NCarCheck;
        ui->FileLoading("inputfile.txt", PatientList, cancelList, HospitalList, HospCount, SCarSP, NCarSP, OCFP, SCarCheck, NCarCheck, distanceMatrix);
        Car::setSSpeed(SCarSP);
        Car::setNSpeed(NCarSP);
        Car::setOutCarFP(OCFP);
        Car::setSCarCheckTime(SCarCheck);
        Car::setNCarCheckTime(NCarCheck);
        patientCount = PatientList.getCount();
        timestep = 0;
        cout << "Enter s for silent mode or a for active mode: \n";
        cin >> mode;
        while (mode != 's' && mode != 'a') {
            std::cout << "Error,please enter s for silent mode or a for active mode";
            cin >> mode;
        }
        while (!isFinishListFull()) {
            timestep++;
            addPatientToHospital();
            assignPatientToCar();
            CheckCancel(timestep);
            FailureAction();
            int temp;
            Car* c = nullptr;
            if (BackCarsQueue.peek(c, temp)) {
                HospitalList[c->getHID()].CheckArrivalCar(timestep, BackCarsQueue, finishList);
            }
            if (OutCarsQueue.peek(c, temp)) {
                if (c->CheckPickUp(timestep, BackCarsQueue)) { Car* c; int temp; OutCarsQueue.dequeue(c, temp); }
            }

            ui->PrintData(mode, HospitalList, HospCount, finishList, OutCarsQueue, BackCarsQueue, timestep);

        }
    }
};
