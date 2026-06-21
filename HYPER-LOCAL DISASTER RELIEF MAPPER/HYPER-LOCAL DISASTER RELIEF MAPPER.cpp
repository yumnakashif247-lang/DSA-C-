#include "Global.h"
#include "UI.h"
#include "Graph.h"
#include "Routing.h"

void userMenu() {
    int choice;
    string src, dest, type;
    do {
        cout << "\t\t+++++++++++++++++++++++++++++++++++++++++\n";
        cout << "\t\t|            USER MENU                  |\n";
        cout << "\t\t+++++++++++++++++++++++++++++++++++++++++\n";
        cout << "1. Find Route.\n2. Find Emergency Services.\n3. View Blocked Areas.\n4. Exit.\nEnter Your Choice:";
        choice = inputChoice();
        cout << endl;

        if (choice == 1) {
            cout << "\t\t--- SELECTING SOURCE ---\n\n";
            src = selectPlace();
            cout << "\n\t\t--- SELECTING DESTINATION ---\n\n";
            dest = selectPlace();

            int routeChoice;
            cout << "\nChoose Route Type:\n1. Shortest Route\n2. Fastest Route\nEnter Choice: ";
            routeChoice = inputChoice();

            result r;
            if (routeChoice == 1) {
                r = shortestPath(src, dest);
                cout << "\n\t\t===== SHORTEST ROUTE =====\n";
            }
            else if (routeChoice == 2) {
                r = fastestPath(src, dest);
                cout << "\n\t\t===== FASTEST ROUTE =====\n";
            }
            else {
                cout << "Invalid Choice!\n";
                continue;
            }

            if (!r.found) {
                cout << "Route Not Found!\n";
                recommendNearestHotel(src);
                continue;
            }

            for (size_t i = 0; i < r.path.size(); i++) {
                cout << "\t[" << i + 1 << "] " << r.path[i] << "\n";
                if (i != r.path.size() - 1)
                    cout << "\t    |\n\t    v\n";
            }
            cout << "\nTotal Distance : " << r.totalDistance << " km";
            cout << "\nTotal Time     : " << convertTime(r.totalTime);
            cout << "\nAverage Fuel   : " << r.totalFuel << " Liters\n";
        }
        else if (choice == 2) {
            cout << "\nSelect Your Current Location:\n";
            src = selectPlace();
            cout << "\nEnter Emergency Type: ";
            getline(cin, type);
            emergencyService(type, src);
        }
        else if (choice == 3) {
            showBlockedNodes();
        }
    } while (choice != 4);
}

void adminMenu() {
    int choice;
    string src, reason;
    do {
        cout << "\t\t+++++++++++++++++++++++++++++++++++++++++\n";
        cout << "\t\t|            ADMIN MENU                  |\n";
        cout << "\t\t+++++++++++++++++++++++++++++++++++++++++\n";
        cout << "1. Block Node.\n2. Unblock Node.\n3. Show Block Nodes.\n4. Exit.\nEnter Your Choice:";
        choice = inputChoice();
        cout << endl;

        if (choice == 1) {
            cout << "\t\t--- SELECTING NODE TO BLOCK ---\n";
            src = selectPlace();
            if (src == "") continue;
            cout << "Enter the reason of blockage: ";
            getline(cin, reason);
            blockNode(src, reason);
        }
        else if (choice == 2) {
            cout << "\t\t--- SELECTING NODE TO UNBLOCK ---\n";
            src = selectPlace();
            if (src == "") continue;
            unBlockedNode(src);
        }
        else if (choice == 3) {
            showBlockedNodes();
        }
    } while (choice != 4);
}

int main() {
    consoleDesign();
    drawGraph();
    loadBlockRoadFile();

    string option;
    do {
        cout << "\t\t===== MAIN MENU ====\n";
        cout << "1. Admin Menu.\n2. User Menu.\n3. Exit.\nEnter your choice: ";
        getline(cin, option);
        if (option == "1") {
            adminMenu();
        }
        else if (option == "2") {
            userMenu();
        }
        else if (option != "3") {
            cout << "Invalid choice.\n";
        }
    } while (option != "3");
    return 0;
}
