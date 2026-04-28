#pragma once
#include<iostream>
using namespace std;

struct stationNode {
	int stationID;
	int layer;

	stationNode* next;
	stationNode* prev;
	stationNode* up;
	stationNode* down;

	stationNode(int i, int l) {
		stationID = i;
		layer = l;
		next = prev = up = down = nullptr;
	}
};

class TransportNetwork {

	stationNode* layers[5];

public:

	TransportNetwork() {
		for (int i = 0; i < 5; i++)
			layers[i] = nullptr;
	}

	void addStation(int layer, int stationID) {

		int index = layer - 1;

		stationNode* temp = layers[index];

		// check duplicate
		while (temp != nullptr) {
			if (temp->stationID == stationID) {
				cout << "Station already exists"<<endl;
				return;
			}
			temp = temp->next;
		}

		stationNode* newNode = new stationNode(stationID, layer);

		// empty layer
		if (layers[index] == nullptr) {
			layers[index] = newNode;
			return;
		}

		stationNode* curr = layers[index];

		// insert at head
		if (stationID < curr->stationID) {
			newNode->next = curr;
			curr->prev = newNode;
			layers[index] = newNode;
			return;
		}

		// find position
		while (curr->next != nullptr && curr->next->stationID < stationID) {
			curr = curr->next;
		}

		newNode->next = curr->next;

		if (curr->next != nullptr)
			curr->next->prev = newNode;

		curr->next = newNode;
		newNode->prev = curr;
		connectVerticle();
	}
	void connectVerticle() {

		for (int i = 0; i < 4; i++) {   

			stationNode* upper = layers[i];

			while (upper != nullptr) {

				stationNode* lower = layers[i + 1];

				while (lower != nullptr) {

					if (upper->stationID == lower->stationID) {

						upper->down = lower;
						lower->up = upper;

						break; // if found search the next node 
					}

					lower = lower->next;
				}

				upper = upper->next;
			}
		}
	}
	void deleteStation(int layer, int stationID) {

		int index = layer - 1;

		if (layers[index] == nullptr)
			return;

		stationNode* curr = layers[index];
		stationNode* Prev = nullptr;

		while (curr != nullptr) {

			// found node
			if (curr->stationID == stationID) {

				// remove vertical links
				if (curr->up)
					curr->up->down = nullptr;

				if (curr->down)
					curr->down->up = nullptr;

				// deleting head
				if (Prev == nullptr) {
					layers[index] = curr->next;

					if (curr->next)
						curr->next->prev = nullptr;
				}
				else {

					Prev->next = curr->next;

					if (curr->next)
						curr->next->prev = Prev;
				}

				delete curr;
				curr = nullptr;
				connectVerticle();
				return;
			}

			Prev = curr;
			curr = curr->next;
		}
	}
	void displayLayer(int layer) {

		if (layer < 1 || layer > 5) {
			cout << "Invalid layer"<<endl;
			return;
		}

		int index = layer - 1;
		stationNode* temp = layers[index];

		if (layer == 1)
			cout << "HyperLoop : ";
		else if (layer == 2)
			cout << "Metro : ";
		else if (layer == 3)
			cout << "Bus : ";
		else if (layer == 4)
			cout << "Bike : ";
		else
			cout << "Walk : ";

		if (temp == nullptr) {
			cout << "Empty"<<endl;
			return;
		}

		while (temp != nullptr) {
			cout << "[" << temp->stationID << "]";

			if (temp->next)
				cout << " -> ";

			temp = temp->next;
		}

		cout << endl;
	}
	void displayNetwork() {

		cout << "Smart Transportation Network"<<endl;
		cout << "---------------------------------"<<endl;

		for (int i = 1; i <= 5; i++) {
			displayLayer(i);
		}

		cout << "---------------------------------"<<endl;
	}
	stationNode* fastest(int station, int& layer){
		for (int i = 0; i < 5; i++){
			stationNode* temp = layers[i];

			while (temp != nullptr){
				if (temp->stationID == station){
					layer = i;
					return temp;
				}

				temp = temp->next;   // move forward
			}
		}

		layer = -1;
		return nullptr;
	}
	void getOptimalPath(int startStation, int endStation) {
		if (startStation == endStation) {
			cout << "Already at final position" << endl;
			return;
		}

		int currentLayer = -1;

		stationNode* current = fastest(startStation, currentLayer);

		if (current == nullptr) {
			cout << "Start station not found" << endl;
			return;
		}

		string layerNames[5] = { "HyperLoop", "Metro", "Bus", "Bike", "Walk" };

		cout << layerNames[currentLayer] << ": ";
		cout << current->stationID;

		// decide direction
		bool forward = (startStation < endStation);

		while (current->stationID != endStation) {

			if (forward) {
				// move forward
				if (current->next != nullptr && current->next->stationID <= endStation) {
					current = current->next;
					cout << " -> " << current->stationID;
				}
				else {
					// move down
					if (current->down == nullptr) {
						cout << endl << "Path cannot reach destination" << endl;
						return;
					}

					current = current->down;
					currentLayer++;

					cout << endl;
					cout << layerNames[currentLayer] << ": ";
					cout << current->stationID;
				}
			}
			else {
				// move backward
				if (current->prev != nullptr && current->prev->stationID >= endStation) {
					current = current->prev;
					cout << " -> " << current->stationID;
				}
				else {
					// move down
					if (current->down == nullptr) {
						cout << endl << "Path cannot reach destination" << endl;
						return;
					}

					current = current->down;
					currentLayer++;

					cout << endl;
					cout << layerNames[currentLayer] << ": ";
					cout << current->stationID;
				}
			}
		}

		cout << endl;
	}

	void optimizeNetwork()
	{
		cout << "\nNetwork Optimization Suggestions"<< endl;
		cout << "---------------------------------" << endl;

		stationNode* temp = layers[4]; // start from slowest layer (Walking)

		while (temp != nullptr)
		{
			int station = temp->stationID;

			bool foundInFastLayer = false;

			// check faster layers
			for (int i = 0; i < 3; i++)
			{
				stationNode* search = layers[i];

				while (search != nullptr)
				{
					if (search->stationID == station)
					{
						foundInFastLayer = true;
						break;
					}

					search = search->next;
				}

				if (foundInFastLayer)
					break;
			}

			if (!foundInFastLayer)
			{
				cout << "Station " << station
					<< " should be upgraded to Metro or HyperLoop\n";
			}

			temp = temp->next;
		}

		cout << "---------------------------------" << endl;
	}
	~TransportNetwork() {
		for (int i = 0; i < 5; i++) {
			stationNode* curr = layers[i];
			while (curr != nullptr) {
				stationNode* temp = curr;
				curr = curr->next;
				delete temp;
			}
			layers[i] = nullptr;
		}
	}
};

struct stackNode
{
	int stationID;
	stackNode* next;

	stackNode(int id)
	{
		stationID = id;
		next = nullptr;
	}
};
class RouteStack{
	stackNode* top;

public:

	RouteStack()
	{
		top = nullptr;
	}

	void pushStation(int stationID)
	{
		stackNode* newNode = new stackNode(stationID);

		newNode->next = top;
		top = newNode;

		cout << "Visited Station: " << stationID << endl;
	}

	void undoLastMove()
	{
		if (top == nullptr)
		{
			cout << "No moves to undo"<< endl;
			return;
		}

		stackNode* temp = top;

		cout << "Undo station: " << temp->stationID << endl;

		top = top->next;

		delete temp;
	}

	void displayRouteHistory()
	{
		if (top == nullptr)
		{
			cout << "No route history"<<endl;
			return;
		}

		cout << "Route History (latest first): "<<endl;

		stackNode* temp = top;

		while (temp != nullptr)
		{
			cout << temp->stationID << " ";
			temp = temp->next;
		}

		cout << endl;
	}
	~RouteStack() {
		while (top != nullptr) {
			stackNode* temp = top;
			top = top->next;
			delete temp;
		}
	}
};