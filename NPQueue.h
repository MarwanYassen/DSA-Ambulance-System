#pragma once
#include "LinkedQueue.h"
#include "Patient.h"


class NPQueue : public LinkedQueue<NP*> {
public:
	NPQueue(){}

	NP* cancelPatient(int PID) {
		Node<NP*>* prevPtr = frontPtr;
		Node<NP*>* cancelPtr = nullptr;
		if (frontPtr->getItem()->getPID() == PID) {
			cancelPtr = frontPtr;
			frontPtr = frontPtr->getNext();
			return cancelPtr->getItem();
		}
		while (prevPtr->getNext()->getNext() != nullptr) {
			if (prevPtr->getNext()->getItem()->getPID() == PID) {
				cancelPtr = prevPtr->getNext();
				prevPtr->setNext(prevPtr->getNext()->getNext());
				return cancelPtr->getItem();
			}
			prevPtr = prevPtr->getNext();
		}
		if (prevPtr->getNext()->getItem()->getPID() == PID) {
			cancelPtr = prevPtr->getNext();
			prevPtr->setNext(nullptr);
			backPtr = prevPtr;
		return cancelPtr->getItem();
		}
		return nullptr;
	}
};

