#pragma once
#include "priQueue.h"
#include "Car.h"

class OCPriQueue: public priQueue<Car*> {
public:
	OCPriQueue() {}
	Car* cancelCar(int PID) {
		int pri=0;
		priNode<Car*>* prevPtr = head;
		priNode<Car*>* cancelPtr = nullptr;
		if (head) {
			if (head->getItem(pri)->getAssignedPID() == PID) {
				cancelPtr = head;
				head = head->getNext();
				return cancelPtr->getItem(pri);
			}
			while (prevPtr->getNext() != nullptr && prevPtr->getNext()->getNext() != nullptr) {
				if (prevPtr->getNext()->getItem(pri)->getAssignedPID() == PID) {
					cancelPtr = prevPtr->getNext();
					prevPtr->setNext(prevPtr->getNext()->getNext());
					return cancelPtr->getItem(pri);
				}
				prevPtr = prevPtr->getNext();
			}
			if (prevPtr->getNext() != nullptr && prevPtr->getNext()->getItem(pri)->getAssignedPID() == PID) {
				cancelPtr = prevPtr->getNext();
				prevPtr->setNext(nullptr);
				return cancelPtr->getItem(pri);
			}
		}
		return nullptr;
	}
	Car* getRandomCar() {
		std::srand(std::time(nullptr));
		int randIndex = std::rand() % size;
		int temp=0;
		priNode<Car*>* ptr = head;
		for (int i = 0; i < randIndex; i++) {
			ptr = ptr->getNext();
		}
		return ptr->getItem(temp);
	}

	void failCar(Car* failed) { //dequeues failed car from the Out Cars Queue
		int pri=0;
		priNode<Car*>* ptr;
		if (failed == head->getItem(pri)) {
			dequeue(failed, pri);
		}
		else {
			priNode<Car*>* prev = head;
			ptr = head->getNext();
			while (ptr->getItem(pri) != failed && ptr) {
				ptr = ptr->getNext();
				prev = prev->getNext();
			}
			if (ptr) { prev->setNext(ptr->getNext()); }
		}
	}
};

