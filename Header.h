#pragma once
#include<iostream>
using namespace std;

struct EmergencyUnit {
	int unitID;
	string type;
	bool status; // 1 is available , 0 is busy 
	EmergencyUnit* nextUnit; // points to the next unit in the same zone
public:
	EmergencyUnit(int id = 0, string type = "") {
		this->unitID = id;
		this->type = type;
		status = true;
		nextUnit = nullptr;
	}
};


struct zone {
	int zoneID;
	zone* next;
	EmergencyUnit* head; // points to the head of the unit list

public:
	zone() {
		zoneID = int();
		next = nullptr;
		head = nullptr;
	}
	void addAtTail(int UnitID, string type) {
		EmergencyUnit* temp = new EmergencyUnit(UnitID, type);

		if (head == nullptr) {
			head = temp;
			temp->nextUnit = nullptr;
			return;
		}
		// go to the last
		EmergencyUnit* ptr = head;
		while (ptr->nextUnit != nullptr) {
			ptr = ptr->nextUnit;
		}
		// at the last unit
		ptr->nextUnit = temp;
		temp->nextUnit = nullptr;
		cout << "New unit Added.." << endl;
		cout << endl;
	}
	void display() {
		EmergencyUnit* ptr = head;
		while (ptr != nullptr) {
			cout << "--------------------------------------" << endl;
			cout << "Unit ID : " << ptr->unitID << endl;
			cout << "Type : " << ptr->type << endl;
			if (ptr->status)
				cout << "Status : Available " << endl;
			else
				cout << "Status : Busy" << endl;

			cout << "--------------------------------------" << endl;
			cout << endl;
			ptr = ptr->nextUnit;
		}
	}

};

struct Queue {
	int requestID;
	int zoneID;
	string emergencyType;
	int severityLevel;

	Queue* next;

	Queue(int id, int zid, string type, int sev) {
		requestID = id;
		zoneID = zid;
		emergencyType = type;
		severityLevel = sev;
		next = nullptr;
	}
};
struct Node {
	int reqID;
	Node* next;
	Node(int id) {
		this->reqID = id;
		next = nullptr;
	}
};

class Stack {
	// resolved emergencies will be stored in stack
	Node* top;
public:
	Stack() {
		top = nullptr;
	}
	void recordIncident(int requestid) {
		// make a new node
		Node* temp = new Node(requestid);
		temp->next = top;
		top = temp;
		cout << "Incident recorded in history" << endl;

	}
	void undoLastIncident() {
		if (top == nullptr) {
			cout << "No incident to Undo" << endl;
			return;
		}
		Node* temp = top;
		top = top->next;
		cout << "Undoing the incident of request ID : " << temp->reqID << endl;
		delete temp;
		temp = nullptr;

	}
	void displayIncidentHistory() {
		if (top == nullptr) {
			cout << "No incident histroy" << endl;
			return;
		}
		Node* ptr = top;
		cout << "------------------- Incident History -------------------" << endl;
		while (ptr != nullptr) {
			cout << "Request ID : " << ptr->reqID << endl;
			ptr = ptr->next;
		}
		cout << endl;
	}
	~Stack() {

		while (top != nullptr) {

			Node* temp = top;
			top = top->next;

			delete temp;
		}
	}
};
class EmergencySystem {

	zone* head;
	Queue* front;
	Queue* rear;
	Stack history;

public:
	EmergencySystem() {
		front = nullptr;
		rear = nullptr;
		head = nullptr;
	}
	void addZone(int id) {
		// check duplicates first
		zone* ptr = head;
		while (ptr != nullptr) {
			if (ptr->zoneID == id) {
				cout << "Zone already exists" << endl;
				return;
			}
			ptr = ptr->next;
		}

		zone* temp = new zone;
		temp->zoneID = id;

		if (head == nullptr) {
			head = temp;
			return;
		}

		// go to the last zone
		ptr = head;
		while (ptr->next != nullptr) {
			ptr = ptr->next;
		}
		ptr->next = temp;
	}
	void addUnit(int zoneID, string type, int unitID) {
		// first check if unitID exists in any zone
		zone* zptr = head;
		while (zptr != nullptr) {
			EmergencyUnit* uptr = zptr->head;
			while (uptr != nullptr) {
				if (uptr->unitID == unitID) {
					cout << "Unit ID already exists" << endl;
					return;
				}
				uptr = uptr->nextUnit;
			}
			zptr = zptr->next;
		}

		// now find the requested zone
		zptr = head;
		while (zptr != nullptr) {
			if (zptr->zoneID == zoneID) {
				cout << "Zone Found..." << endl;
				cout << "Adding new Unit...." << endl;
				zptr->addAtTail(unitID, type);
				return;
			}
			zptr = zptr->next;
		}

		cout << "Zone not founded.." << endl;
	}
	void removeUnit(int unitID) {
		zone* zoneptr = head;
		while (zoneptr != nullptr) {
			EmergencyUnit* curr = zoneptr->head;
			EmergencyUnit* prev = nullptr;
			while (curr != nullptr) {
				if (curr->unitID == unitID) { // found
					cout << "Unit found.." << endl;
					if (prev == nullptr) { // deleting the first node
						zoneptr->head = curr->nextUnit;
					}
					else {
						prev->nextUnit = curr->nextUnit;

					}
					delete curr;
					cout << "Unit removed..." << endl;
					cout << endl;
					curr = nullptr;
					return;
				}
				prev = curr;
				curr = curr->nextUnit;

			}

			zoneptr = zoneptr->next;
		}
		cout << "Unit not found..." << endl;
	}
	void displayAllZones() {
		zone* zptr = head;
		while (zptr != nullptr) {
			cout << "--------------------- Zone " << zptr->zoneID << "---------------------" << endl;
			zptr->display();
			cout << endl;
			zptr = zptr->next;
		}

	}
	// ------------------------- part 2 ------------------------------
	void enqueueRequest(int reqID, int zoneID, string type, int severeity) {
		Queue* temp = new Queue(reqID, zoneID, type, severeity);
		// at the start 
		if (front == nullptr) {
			front = rear = temp;
			cout << "Request Added in Queue" << endl;
			return;
		}
		rear->next = temp;
		rear = temp;
		cout << "Request Added in Queue" << endl;

	}
	void displayPendingRequests() {
		Queue* ptr = front;
		cout << "--------------- Pending Requests ---------------" << endl;
		while (ptr != nullptr) {
			cout << "Request ID : " << ptr->requestID << endl;
			cout << "Zone : " << ptr->zoneID << endl;
			cout << "Type : " << ptr->emergencyType << endl;
			cout << "Severity : " << ptr->severityLevel << endl;
			cout << "---------------------------" << endl;
			cout << endl;
			ptr = ptr->next;
		}
		cout << endl;
	}
	void dispatchUnit() {

		if (front == nullptr) {
			cout << "No Pending Requests" << endl;
			return;
		}

		Queue* req = front;
		// finding the requested zonex	
		zone* zptr = head;
		zone* targetZone = nullptr;

		while (zptr != nullptr) {
			if (zptr->zoneID == req->zoneID) {
				targetZone = zptr;
				break;
			}
			zptr = zptr->next;
		}

		if (targetZone == nullptr) {
			cout << "Zone not found" << endl;
			return;
		}

		// search units in requested zone
		EmergencyUnit* uptr = targetZone->head;
		while (uptr != nullptr) {
			if (uptr->type == req->emergencyType && uptr->status) {
				uptr->status = false;
				cout << "Unit " << uptr->unitID << " dispatched from Zone " << targetZone->zoneID << endl;

				front = front->next;
				if (front == nullptr)
					rear = nullptr;
				int id = req->requestID;

				delete req;
				history.recordIncident(id);
				return;
			}
			uptr = uptr->nextUnit;
		}

		// search neighboring zones
		zptr = head;
		while (zptr != nullptr) {

			if (zptr != targetZone) {

				uptr = zptr->head;

				while (uptr != nullptr) {

					if (uptr->type == req->emergencyType && uptr->status) {

						uptr->status = false;

						cout << "Unit " << uptr->unitID << " dispatched from neighboring Zone " << zptr->zoneID << endl;

						front = front->next;

						if (front == nullptr)
							rear = nullptr;
						int id = req->requestID;

						delete req;
						history.recordIncident(id);
						
						return;
					}

					uptr = uptr->nextUnit;
				}
			}

			zptr = zptr->next;
		}

		cout << "No available unit in any zone" << endl;
	}
	void recordIncident(int requestID) {
		history.recordIncident(requestID);
	}
	void undoLastIncident() {
		history.undoLastIncident();
	}
	void displayIncidentHistory() {
		history.displayIncidentHistory();
	}
	void analyzeCityLoad() {

		if (front == nullptr) {
			cout << "No emergency data available" << endl;
			return;
		}

		Queue* ptr = front;

		int zoneLoad[100] = { 0 };
		int ambulanceCount[100] = { 0 };
		int fireCount[100] = { 0 };
		int policeCount[100] = { 0 };

		// count requests
		while (ptr != nullptr) {

			int z = ptr->zoneID;

			zoneLoad[z]++;

			if (ptr->emergencyType == "Ambulance")
				ambulanceCount[z]++;
			else if (ptr->emergencyType == "FireTruck")
				fireCount[z]++;
			else if (ptr->emergencyType == "Police")
				policeCount[z]++;

			ptr = ptr->next;
		}

		// traverse zones
		zone* zptr = head;

		while (zptr != nullptr) {

			int zid = zptr->zoneID;

			if (zoneLoad[zid] > 0) {

				cout << "Zone " << zid << " : ";

				if (zoneLoad[zid] >= 5)
					cout << "High emergency load" << endl;
				else if (zoneLoad[zid] >= 3)
					cout << "Medium emergency load" << endl;
				else
					cout << "Low emergency load" << endl;

				cout << "Recommendation : ";

				if (ambulanceCount[zid] > 0)
					cout << "Add " << ambulanceCount[zid] << " ambulances ";

				if (fireCount[zid] > 0)
					cout << "Add " << fireCount[zid] << " fire trucks ";

				if (policeCount[zid] > 0)
					cout << "Add " << policeCount[zid] << " police units ";

				cout << endl << endl;
			}

			zptr = zptr->next;
		}
	}
	~EmergencySystem() {

		// delete queue
		while (front != nullptr) {

			Queue* temp = front;
			front = front->next;

			delete temp;
		}

		// delete zones and units
		while (head != nullptr) {

			zone* tempZone = head;
			head = head->next;

			EmergencyUnit* unitPtr = tempZone->head;

			while (unitPtr != nullptr) {

				EmergencyUnit* tempUnit = unitPtr;
				unitPtr = unitPtr->nextUnit;

				delete tempUnit;
			}

			delete tempZone;
		}
	}
};