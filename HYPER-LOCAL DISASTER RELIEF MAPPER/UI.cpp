#include "UI.h"
#include "Graph.h"

string formatName(string name) {
    while (!name.empty() && name[0] == ' ') {
        name.erase(0, 1);
    }
    while (!name.empty() && name[name.length() - 1] == ' ') {
        name.erase(name.length() - 1, 1);
    }
    for (size_t i = 0; i < name.length(); i++) {
        name[i] = tolower(name[i]);
    }
    while (name.find("  ") != string::npos)
        name.erase(name.find("  "), 1);

    return name;
}

void consoleDesign() {
    cout << "\t\t\t+ ******************************************************************** +\n";
    cout << "\t\t\t* *\n";
    cout << "\t\t\t* HYPER-LOCAL DISASTER RELIEF MAPPER - GILGIT-BALTISTAN         *\n";
    cout << "\t\t\t* *\n";
    cout << "\t\t\t* Course: Data Structures & Algorithms Lab                       *\n";
    cout << "\t\t\t* Spring 2026                                                    *\n";
    cout << "\t\t\t* *\n";
    cout << "\t\t\t* Features:                                                      *\n";
    cout << "\t\t\t* - Graph-Based Road Network System.                             *\n";
    cout << "\t\t\t* - Shortest Route Finder.                                       *\n";
    cout << "\t\t\t* - Emergency Services Locator.                                  *\n";
    cout << "\t\t\t* - Road Blocking & Unblocking System.                           *\n";
    cout << "\t\t\t* - Automatic Alternative Route.                                 *\n";
    cout << "\t\t\t* - Dijkstra's Algorithm                                         *\n";
    cout << "\t\t\t* *\n";
    cout << "\t\t\t+ ******************************************************************** +\n";
    cout << endl;
}

int inputChoice() {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid Input! Enter Again: ";
        }
        else {
            cin.ignore();
            return choice;
        }
    }
}

void showCategories() {
    set<string> categories;
    for (auto& p : Places) {
        categories.insert(p.type);
    }
    cout << "\t===== AVAILABLE CATEGORIES =====\n";
    int index = 1;
    for (auto& c : categories) {
        cout << index << ". " << c << endl;
        index++;
    }
}

string selectPlace() {
    vector<string> categories;
    set<string> uniqueCategories;
    for (auto& p : Places) {
        uniqueCategories.insert(p.type);
    }
    for (auto& c : uniqueCategories) {
        categories.push_back(c);
    }

    int categoryChoice;
    while (true) {
        cout << "\t===== SELECT CATEGORY =====\n";
        for (size_t i = 0; i < categories.size(); i++) {
            cout << i + 1 << ". " << categories[i] << endl;
        }
        cout << "Enter Category Choice: ";
        categoryChoice = inputChoice();
        if (categoryChoice >= 1 && categoryChoice <= (int)categories.size()) {
            break;
        }
        cout << "Invalid Category Choice! Try Again.\n";
    }

    string selectedCategory = categories[categoryChoice - 1];
    vector<string> placesList;
    for (auto& p : Places) {
        if (p.type == selectedCategory) {
            placesList.push_back(p.name);
        }
    }

    int placeChoice;
    while (true) {
        cout << "\t===== PLACES IN " << selectedCategory << " =====\n";
        for (size_t i = 0; i < placesList.size(); i++) {
            cout << i + 1 << ". " << placesList[i] << endl;
        }
        cout << "Enter Place Choice: ";
        placeChoice = inputChoice();
        if (placeChoice >= 1 && placeChoice <= (int)placesList.size()) {
            break;
        }
        cout << "Invalid Place Choice! Try Again.\n";
    }
    return placesList[placeChoice - 1];
}