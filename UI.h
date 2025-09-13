#pragma once
#include "Organizer.h"
#include <iostream>
#include <fstream>
#include <string>
#include "LinkedQueue.h"
#include "priQueue.h"
#include "Hospital.h"
#include "Patient.h"
#include "EP.h"
#include "NP.h"
#include "SP.h"
using namespace std;

class UI {
    string pmode;

public:
    void FileLoading(const string& filename,
        LinkedQueue<Patient*>& PatientList,
        LinkedQueue<Patient*>& CancellationList,
        Hospital*& HospitalList,
        int& hospitalCount, int& scarsSpeed, int& ncarsSpeed, int& outcarFP, int& SCarCheck, int& NCarCheck,
        int**& distanceMatrix) {
        ifstream inputFile(filename);
        if (!inputFile.is_open()) {
            cerr << "Error: Could not open the file!" << endl;
            return;
        }

        inputFile >> hospitalCount >> scarsSpeed >> ncarsSpeed >> outcarFP >> SCarCheck >> NCarCheck;

        HospitalList = new Hospital[hospitalCount+1];
        for (int i = 1; i < hospitalCount + 1; i++) {
            HospitalList[i].setHID(i);
        }

        distanceMatrix = new int* [hospitalCount];
        for (int i = 0; i < hospitalCount; ++i) {
            distanceMatrix[i] = new int[hospitalCount];
            for (int j = 0; j < hospitalCount; ++j) {
                inputFile >> distanceMatrix[i][j];
            }
        }

		for (int i = 1; i < hospitalCount+1; ++i) {
			int SCNum;
			inputFile >> SCNum;
			for (int j = 0; j < SCNum; j++) {
                HospitalList[i].addSC(j);
			}
			int NCNum;
			inputFile >> NCNum;

			for (int j = 0; j < NCNum; j++) {
                HospitalList[i].addNC(j);
			}
		}
            int numRequests;
            inputFile >> numRequests;
            for (int i = 0; i < numRequests; ++i) {
                string type;
                inputFile >> type;

                int reqTime, PID, HID, distance;
                if (type == "EP") {
                    int severity;
                    inputFile >> reqTime >> PID >> HID >> distance >> severity;

                    EP* newPatient = new EP(PID, HID, reqTime, distance, severity);
                    PatientList.enqueue(newPatient);
                }
                else if (type == "NP") {
                    inputFile >> reqTime >> PID >> HID >> distance;

                    NP* newPatient = new NP(PID, HID, reqTime, distance);
                    PatientList.enqueue(newPatient);
                }
                else if (type == "SP") {
                    inputFile >> reqTime >> PID >> HID >> distance;

                    SP* newPatient = new SP(PID, HID, reqTime, distance);
                    PatientList.enqueue(newPatient);
                }
            }

            int numCancellations;
            inputFile >> numCancellations;

            for (int i = 0; i < numCancellations; ++i) {
                int cancelTime, PID, HID;
                inputFile >> cancelTime >> PID >> HID;

                Patient* canceledPatient = new Patient(PID, HID, cancelTime, -1);
                CancellationList.enqueue(canceledPatient);
            }
            inputFile.close();
        }
    void PrintFinishPID(LinkedQueue<Patient*>&finishList) {
        Node<Patient*>* currentNode = finishList.getFront();

        while (currentNode != nullptr) {
            Patient* currentP = currentNode->getItem();
            std::cout << currentP->getPID() << ", ";
            currentNode = currentNode->getNext();
        }
        std::cout << endl;
    }
    void PrintData(char pmode, Hospital*& HospitalList, int HospCount, LinkedQueue<Patient*>& finishList, OCPriQueue& OutCarsQueue, priQueue<Car*>BackCarsQueue, int timestep) {


        if (pmode == 'a')
        {
            std::cout << "Current Timestep: " << timestep << "\n";
            for (int i = 1; i < HospCount + 1; i++) {
                Hospital* ch = &HospitalList[i];
                std::cout << "================ Hospital #" << i << " data ==================\n";
                std::cout << ch->getEPQueue().getCount() << " EP requests: "; ch->PrintEPID();
                std::cout << ch->getSPQueue().getCount() << " SP requests: "; ch->PrintSPID();
                std::cout << ch->getNQueue().getCount() << " NP requests: "; ch->PrintNPID();
                std::cout << " Free Cars: " << ch->SCcount() << " SCars," << ch->NCcount() << " NCars\n";
                ch->printCheckup();
                std::cout << "================ Hospital #" << i << " data end ==================\n";
                std::cout << "------------------------------------------------------------------------\n";
                std::cout << "Press any key to display next hospital...\n";
                std::cin.get();
            }

            std::cout << OutCarsQueue.getCount() << "Out Cars: ";
            OutCarsQueue.printCarData();

            std::cout << BackCarsQueue.getCount() << "Back Cars: "; 
            BackCarsQueue.printCarData();

            std::cout << "------------------------------------------------------------------------\n";
            std::cout << finishList.getCount() << " finished patients: "; PrintFinishPID(finishList);
            std::cout << std::endl;
            
            
        }
    }
    void OutputFile(char pmode, Hospital*& HospitalList, int HospCount, LinkedQueue<Patient*>& finishList,int timestep) {
        if (pmode == 's') {
            cout << "Silent Mode,Simulation starts...\n";
            cout << "Simulation ends,Output file created.\n";

        }
        Patient* p;
        int EPcount = 0;
        int SPcount = 0;
        int NPcount = 0;
        int sum = 0;
        ofstream outFile("output.txt");
        if (!outFile) {
            cerr << "Error opening file!" << endl;
            return;
        }

        // Write the table header
        outFile << "FT        PID       QT        WT" << endl;

        while (!finishList.isEmpty()) {
            finishList.dequeue(p);
            if (p->getPtype() == "EP")
            {
                EPcount++;
                sum = sum + p->getPWT();
            }
            else if (p->getPtype() == "SP")
            {
                SPcount++;
                sum = sum + p->getPWT();
            }
            else if (p->getPtype() == "NP")
            {
                NPcount++;
                sum = sum + p->getPWT();
            }

            // Example rows

            outFile << p->getFT() << p->getPID() << p->getReqTime() << p->getPWT() << endl;
            // outFile << "352       20        5         30" << endl;
            // outFile << "352       1         1         56" << endl;
        }
        // Dots for separation
       // outFile << "....................................................." << endl;
        int SCarCount = 0, NCarCount = 0;
        for (int i = 1; i <= HospCount; i++) {
            SCarCount += HospitalList[i].getSCQueue().getCount();
            NCarCount += HospitalList[i].getNCQueue().getCount();
        }
        // Summary section
        outFile << "patients: " << EPcount + SPcount + NPcount << "[NP: " << NPcount << ",SP: " << SPcount << ",EP: " << EPcount << "]" << endl;
        outFile << "Hospitals = " << HospCount << endl;
        outFile << "cars: " << SCarCount + NCarCount << "[SCar: " << SCarCount << ", NCar: " << NCarCount << "]" << endl;
        outFile << "Avg wait time = " << (sum) / (EPcount + SPcount + NPcount) << endl;

        outFile << endl;

        int avgBusyTime = Car::getBusyTime() / (NCarCount + SCarCount);
        int avgUtilization = (avgBusyTime / timestep) * 100;

        outFile << "Avg busy time = " << avgBusyTime << endl;
        outFile << "Avg utilization = " << avgUtilization << "%" << endl;

        outFile.close();

        cout << "File 'output.txt' created successfully!" << endl;
        return;





    }
        

    
    };

