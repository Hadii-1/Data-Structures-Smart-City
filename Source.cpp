#include "Header.h"
#include"Question2.h"
#include <iostream>
using namespace std;

int main() {

    EmergencySystem system;

    int choice;

    do {
        cout << "\n=========== SMART EMERGENCY SYSTEM ===========\n";
        cout << "1. Add Zone\n";
        cout << "2. Add Emergency Unit\n";
        cout << "3. Remove Emergency Unit\n";
        cout << "4. Display All Zones\n";
        cout << "----------------------------------------------\n";
        cout << "5. Add Emergency Request\n";
        cout << "6. Dispatch Unit\n";
        cout << "7. Display Pending Requests\n";
        cout << "----------------------------------------------\n";
        cout << "8. Show Incident History\n";
        cout << "9. Undo Last Incident\n";
        cout << "----------------------------------------------\n";
        cout << "10. Analyze City Load\n";
        cout << "0. Exit\n";
        cout << "==============================================\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            // ------------------ TASK 1 ------------------
        case 1: {
            int zoneID;
            cout << "Enter Zone ID: ";
            cin >> zoneID;
            system.addZone(zoneID);
            break;
        }

        case 2: {
            int zoneID, unitID;
            string type;

            cout << "Enter Zone ID: ";
            cin >> zoneID;

            cout << "Enter Unit ID: ";
            cin >> unitID;

            cout << "Enter Unit Type (Ambulance / FireTruck / Police): ";
            cin >> type;

            system.addUnit(zoneID, type, unitID);
            break;
        }

        case 3: {
            int unitID;
            cout << "Enter Unit ID to remove: ";
            cin >> unitID;

            system.removeUnit(unitID);
            break;
        }

        case 4:
            system.displayAllZones();
            break;

            // ------------------ TASK 2 ------------------
        case 5: {
            int reqID, zoneID, severity;
            string type;

            cout << "Enter Request ID: ";
            cin >> reqID;

            cout << "Enter Zone ID: ";
            cin >> zoneID;

            cout << "Enter Emergency Type (Ambulance / FireTruck / Police): ";
            cin >> type;

            cout << "Enter Severity Level (1-5): ";
            cin >> severity;

            system.enqueueRequest(reqID, zoneID, type, severity);
            break;
        }

        case 6:
            system.dispatchUnit();
            break;

        case 7:
            system.displayPendingRequests();
            break;

            // ------------------ TASK 3 ------------------
        case 8:
            system.displayIncidentHistory();
            break;

        case 9:
            system.undoLastIncident();
            break;

            // ------------------ TASK 4 ------------------
        case 10:
            system.analyzeCityLoad();
            break;

        case 0:
            cout << "Exiting system...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}





//int main() {
//
//    TransportNetwork network;
//    RouteStack routeStack;
//
//    int choice;
//
//    do {
//        cout << "\n=========== SMART TRANSPORT SYSTEM ===========\n";
//        cout << "1. Add Station\n";
//        cout << "2. Delete Station\n";
//        cout << "3. Display Layer\n";
//        cout << "4. Display Full Network\n";
//        cout << "----------------------------------------------\n";
//        cout << "5. Find Optimal Path\n";
//        cout << "----------------------------------------------\n";
//        cout << "6. Push Station (Visit)\n";
//        cout << "7. Undo Last Move\n";
//        cout << "8. Display Route History\n";
//        cout << "----------------------------------------------\n";
//        cout << "9. Optimize Network\n";
//        cout << "0. Exit\n";
//        cout << "==============================================\n";
//
//        cout << "Enter choice: ";
//        cin >> choice;
//
//        switch (choice) {
//
//            // ------------------ TASK 1 ------------------
//        case 1: {
//            int layer, stationID;
//            cout << "Enter Layer (1-5): ";
//            cin >> layer;
//
//            cout << "Enter Station ID: ";
//            cin >> stationID;
//
//            network.addStation(layer, stationID);
//            break;
//        }
//
//        case 2: {
//            int layer, stationID;
//            cout << "Enter Layer (1-5): ";
//            cin >> layer;
//
//            cout << "Enter Station ID to delete: ";
//            cin >> stationID;
//
//            network.deleteStation(layer, stationID);
//            break;
//        }
//
//        case 3: {
//            int layer;
//            cout << "Enter Layer (1-5): ";
//            cin >> layer;
//
//            network.displayLayer(layer);
//            break;
//        }
//
//        case 4:
//            network.displayNetwork();
//            break;
//
//            // ------------------ TASK 2 ------------------
//        case 5: {
//            int start, end;
//            cout << "Enter Start Station: ";
//            cin >> start;
//
//            cout << "Enter End Station: ";
//            cin >> end;
//
//            network.getOptimalPath(start, end);
//            break;
//        }
//
//              // ------------------ TASK 3 ------------------
//        case 6: {
//            int stationID;
//            cout << "Enter Station ID visited: ";
//            cin >> stationID;
//
//            routeStack.pushStation(stationID);
//            break;
//        }
//
//        case 7:
//            routeStack.undoLastMove();
//            break;
//
//        case 8:
//            routeStack.displayRouteHistory();
//            break;
//
//            // ------------------ TASK 4 ------------------
//        case 9:
//            network.optimizeNetwork();
//            break;
//
//        case 0:
//            cout << "Exiting system...\n";
//            break;
//
//        default:
//            cout << "Invalid choice!\n";
//        }
//
//    } while (choice != 0);
//
//    return 0;
//}