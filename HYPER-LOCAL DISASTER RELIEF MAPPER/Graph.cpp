#include "Graph.h"
#include "UI.h"

// Define definitions allocated globally
double fuelRate = 10.0;
unordered_map<string, list<Edge>> graph;
unordered_map<string, bool> blockedNode;
vector<Node> Places;
set<string> addedPlaces;

string findNode(string input) {
    input = formatName(input);
    if (graph.find(input) != graph.end())
        return input;

    string bestMatch = "";
    int bestScore = 0;

    for (auto& node : graph) {
        string stored = node.first;
        int matchCount = 0;
        for (char c : input) {
            if (stored.find(c) != string::npos)
                matchCount++;
        }
        if (matchCount > bestScore) {
            bestScore = matchCount;
            bestMatch = stored;
        }
    }

    if (bestScore >= 3) {
        cout << "Did you mean: " << bestMatch << " ?\n";
        return bestMatch;
    }
    return "";
}

void addPlace(string name, string type) {
    name = formatName(name);
    if (addedPlaces.find(name) == addedPlaces.end()) {
        Places.push_back({ name, type });
        addedPlaces.insert(name);
    }
}

void addEdge(string u, string v, double d, int t, string r, bool b) {
    double f = d / fuelRate;
    u = formatName(u);
    v = formatName(v);
    graph[u].push_back({ v, d, t, f, r, b, "" });
    graph[v].push_back({ u, d, t, f, r, b, "" });
}

void saveBlockRoadFile(string u, string reason) {
    ofstream outBlock("block.txt", ios::app);
    if (!outBlock.is_open()) {
        cout << "Error opening file to write details.\n";
        return;
    }
    outBlock << u << "|" << reason << endl;
    outBlock.close();
}

void removeBlockRoadFromFile(string u) {
    ifstream inBlock("block.txt", ios::in);
    if (!inBlock.is_open()) {
        cout << "Error opening file to remove block road.\n";
        return;
    }

    int block_count = 0;
    string line;
    while (getline(inBlock, line)) {
        if (!line.empty()) {
            block_count++;
        }
    }
    inBlock.clear();
    inBlock.seekg(0);

    string* block = new string[block_count];
    int indexBlock = 0;
    while (getline(inBlock, line)) {
        if (line.empty()) continue;

        size_t pos1 = line.find('|');
        string fileu = line.substr(0, pos1);
        if (fileu == u) {
            continue;
        }
        block[indexBlock++] = line;
    }
    inBlock.close();

    ofstream outBlock("block.txt", ios::out);
    for (int i = 0; i < indexBlock; i++) {
        outBlock << block[i] << endl;
    }
    outBlock.close();
    delete[] block;
}

void blockNode(string u, string Reason, bool saveFile) {
    u = formatName(u);
    string matched = findNode(u);
    if (matched == "") {
        cout << "Area Not Found!\n";
        return;
    }
    u = matched;
    if (blockedNode[u]) {
        cout << u << " is Already Blocked.\n";
        return;
    }

    blockedNode[u] = true;
    for (auto& edge : graph[u]) {
        edge.blocked = true;
        edge.reason = Reason;
        for (auto& reverse : graph[edge.destination]) {
            if (reverse.destination == u) {
                reverse.blocked = true;
                reverse.reason = Reason;
                break;
            }
        }
    }

    cout << "Due to " << Reason << " " << u << " is Blocked!\n";
    if (saveFile) {
        saveBlockRoadFile(u, Reason);
    }
}

void loadBlockRoadFile() {
    ifstream inBlock("block.txt", ios::in);
    if (!inBlock.is_open()) return;

    string line;
    while (getline(inBlock, line)) {
        if (line.empty()) continue;
        size_t pos1 = line.find('|');
        string node = line.substr(0, pos1);
        string reason = line.substr(pos1 + 1);

        blockNode(node, reason, false);
        cout << endl << endl;
    }
    inBlock.close();
}

void unBlockedNode(string u) {
    u = formatName(u);
    string matched = findNode(u);
    if (matched == "") {
        cout << "Area Not Found!\n";
        return;
    }
    u = matched;
    if (!blockedNode[u]) {
        cout << u << " is Already Open.\n";
        return;
    }

    blockedNode.erase(u);
    for (auto& edge : graph[u]) {
        edge.blocked = false;
        edge.reason = "";
        for (auto& reverse : graph[edge.destination]) {
            if (reverse.destination == u) {
                reverse.blocked = false;
                reverse.reason = "";
                break;
            }
        }
    }
    cout << u << " is Now Open.\n";
    removeBlockRoadFromFile(u);
}

void showBlockedNodes() {
    bool blocked = false;
    for (auto& edge : blockedNode) {
        if (edge.second == true) {
            cout << edge.first << " is Blocked .\n";
            blocked = true;
        }
    }
    if (!blocked) {
        cout << "No Node is Blocked Yet.\n";
    }
    cout << endl;
}

bool isBlocked(string node) {
    if (blockedNode.find(node) != blockedNode.end()) {
        return blockedNode[node];
    }
    return false;
}

void drawGraph() {
    addEdge("Chilas Haven", "Fauji Foundation Medical Center Chilas", 0.45, 1, "DC House Road", false);
    addPlace("Chilas Haven", "Hospital");
    addPlace("Fauji Foundation Medical Center Chilas", "Hospital");
    addEdge("Fauji Foundation Medical Center Chilas", "GB Moon Hotel & Restaurant", 1.4, 4, "Mansehra-Naran-Jalkhad-Chilas", false);
    addPlace("GB Moon Hotel & Restaurant", "Hotel");
    addEdge("GB Moon Hotel & Restaurant", "Chilas", 1.5, 4, "Mansehra-Naran-Jalkhad-Chilas", false);
    addPlace("Chilas", "City");
    addEdge("Fauji Foundation Medical Center Chilas", "Amazon Hardware", 1, 3, "Mansehra-Naran-Jalkhad-Chilas", false);
    addPlace("Amazon Hardware", "Workshop");
    addEdge("Amazon Hardware", "Chilas", 1.7, 5, "Mansehra-Naran-Jalkhad-Chilas", false);
    addEdge("Chilas", "Bab-E-Chilas", 1.4, 3, "Bazar Road", false);
    addPlace("Bab-E-Chilas", "Tourist Point");
    addEdge("Bab-E-Chilas", "Chilas Continental Hotel", 1.3, 2, "Karakoram Highway", false);
    addPlace("Chilas Continental Hotel", "Hotel");
    addEdge("Chilas Continental Hotel", "Chilas Rock Inscriptions", 0.55, 1, "Karakoram Highway", false);
    addPlace("Chilas Rock Inscriptions", "Tourist Point");
    addEdge("Chilas Rock Inscriptions", "Zero Point Chilas", 4.4, 7, "Karakoram Highway", false);
    addPlace("Zero Point Chilas", "Tourist Point");
    addEdge("Zero Point Chilas", "Gini Chilas", 6.1, 8, "Karakoram Highway", false);
    addPlace("Gini Chilas", "City");
    addEdge("Gini Chilas", "Alhayat Hotel & Shinwari Restaurant", 2.1, 6, "Karakoram Highway", false);
    addPlace("Alhayat Hotel & Shinwari Restaurant", "Hotel");
    addEdge("Alhayat Hotel & Shinwari Restaurant", "Cadet College Chilas", 29, 37, "Karakoram Highway", false);
    addPlace("Cadet College Chilas", "College");
    addEdge("Cadet College Chilas", "FWO Camp Tatta Pani", 7.6, 10, "Karakoram Highway", false);
    addPlace("FWO Camp Tatta Pani", "Tourist Point");
    addEdge("FWO Camp Tatta Pani", "Tatta Pani N-35 Gilgit B", 0.55, 1, "Karakoram Highway", false);
    addPlace("Tatta Pani N-35 Gilgit B", "Tourist Point");
    addEdge("Tatta Pani N-35 Gilgit B", "Raikot Bridge", 3.8, 8, "Karakoram Highway", false);
    addPlace("Raikot Bridge", "Bridge");
    addEdge("Raikot Bridge", "Fairy Meadows Jeep Stop", 16, 44, "Fairy Meadows Road", false);
    addPlace("Fairy Meadows Jeep Stop", "Tourist Point");
    addEdge("Fairy Meadows Jeep Stop", "Fairy Meadows National Park", 5.2, 115, "Tracking", false);
    addPlace("Fairy Meadows National Park", "Tourist Point");
    addEdge("Raikot Bridge", "Astore Morr", 12, 13, "Karakoram Highway", false);
    addPlace("Astore Morr", "Road Junction");
    addEdge("Astore Morr", "Nanga Parbat View Hotel", 1.3, 1, "Karakoram Highway", false);
    addPlace("Nanga Parbat View Hotel", "Hotel");
    addEdge("Nanga Parbat View Hotel", "National Hotel Jaglot", 13.7, 15, "Karakoram Highway", false);
    addPlace("National Hotel Jaglot", "Hotel");
    addEdge("Astore Morr", "Astore Valley", 96, 158, "Astore Valley Road", false);
    addPlace("Astore Valley", "Tourist Point");
    addEdge("Astore Valley", "Attock Petroleum Jaglot", 115, 181, "Astore Valley Road", false);
    addPlace("Attock Petroleum Jaglot", "Petrol Pump");
    addEdge("National Hotel Jaglot", "Attock Petroleum Jaglot", 5, 6, "Karakoram Highway", false);
    addEdge("Attock Petroleum Jaglot", "Three Mountain Ranges & Two River Junction Point", 3.7, 4, "Karakoram Highway", false);
    addPlace("Three Mountain Ranges & Two River Junction Point", "Tourist Point");
    addEdge("Three Mountain Ranges & Two River Junction Point", "Skardu Moor", 2.8, 3, "Karakoram Highway", false);
    addPlace("Skardu Moor", "Road Junction");
    addEdge("Skardu Moor", "Javaid & Suns Filling Station", 3.7, 4, "Karakoram Highway", false);
    addPlace("Javaid & Suns Filling Station", "Petrol Pump");
    addEdge("Javaid & Suns Filling Station", "Prince Hotel", 5.5, 6, "Karakoram Highway", false);
    addPlace("Prince Hotel", "Hotel");
    addEdge("Prince Hotel", "HASCOL Minawaar", 13, 14, "Karakoram Highway", false);
    addPlace("HASCOL Minawaar", "Petrol Pump");
    addEdge("HASCOL Minawaar", "Sangi Khan Serai", 8.9, 11, "Gilgit Road", false);
    addPlace("Sangi Khan Serai", "Hotel");
    addEdge("HASCOL Minawaar", "Danyor Hub", 8.9, 11, "Karakoram Highway", false);
    addPlace("Danyor Hub", "Tourist Point");
    addEdge("Sangi Khan Serai", "Pizza King GB", 3.6, 8, "Shahr-e-Quaid-e-Azam", false);
    addPlace("Pizza King GB", "Restaurant");
    addEdge("Pizza King GB", "Gilgit Gateway Hotel", 1.6, 5, "Shahr-e-Quaid-e-Azam", false);
    addPlace("Gilgit Gateway Hotel", "Hotel");
    addEdge("Sangi Khan Serai", "Gilgit Serena Hotel", 3.6, 9, "Shahr-e-Quaid-e-Azam", false);
    addEdge("Gilgit Serena Hotel", "Gilgit Gateway Hotel", 2.1, 8, "Shahr-e-Quaid-e-Azam", false);
    addPlace("Gilgit Serena Hotel", "Hotel");
    addEdge("Gilgit Gateway Hotel", "Edhi Welfare Gilgit", 0.95, 3, "Shahr-e-Quaid-e-Azam", false);
    addPlace("Edhi Welfare Gilgit", "Hospital");
    addEdge("Edhi Welfare Gilgit", "Gilgit", 2, 4, "Shaheed-e-Millat Road", false);
    addPlace("Gilgit", "City");
    addEdge("Gilgit Gateway Hotel", "Park Hotel Gilgit", 1.6, 4, "Airport Road", false);
    addPlace("Park Hotel Gilgit", "Hotel");
    addEdge("Park Hotel Gilgit", "Gilgit", 1.6, 4, "Airport Road", false);
    addEdge("Gilgit", "Danyor Hub", 8.3, 17, "Karakoram Highway", false);
    addEdge("Danyor Hub", "Hascol Petrol Pump (Sultan Abad)", 3.6, 5, "Karakoram Highway", false);
    addPlace("Hascol Petrol Pump (Sultan Abad)", "Petrol Pump");
    addEdge("Hascol Petrol Pump (Sultan Abad)", "Tamurr Resort & Restaurant", 21, 24, "Karakoram Highway", false);
    addPlace("Tamurr Resort & Restaurant", "Hotel");
    addEdge("Tamurr Resort & Restaurant", "Jaglot", 10, 15, "Karakoram Highway", false);
    addPlace("Jaglot", "City");
    addEdge("Jaglot", "Collision Point of Two Intercontinental Plates", 12, 19, "Karakoram Highway", false);
    addPlace("Collision Point of Two Intercontinental Plates", "Tourist Point");
    addEdge("Collision Point of Two Intercontinental Plates", "Yadgar-e-Shuhada", 0.75, 1, "Karakoram Highway", false);
    addPlace("Yadgar-e-Shuhada", "Tourist Point");
    addEdge("Yadgar-e-Shuhada", "PSO Petrol & Diesel Filling Station", 4.5, 5, "Karakoram Highway", false);
    addPlace("PSO Petrol & Diesel Filling Station", "Petrol Pump");
    addEdge("PSO Petrol & Diesel Filling Station", "Old Silk Route Park", 1.4, 2, "Karakoram Highway", false);
    addPlace("Old Silk Route Park", "Tourist Point");
    addEdge("Old Silk Route Park", "Civil Hospital", 2, 3, "Karakoram Highway", false);
    addPlace("Civil Hospital", "Hospital");
    addEdge("Civil Hospital", "Al Hayat Guest House", 3.2, 4, "Karakoram Highway", false);
    addPlace("Al Hayat Guest House", "Hotel");
    addEdge("Al Hayat Guest House", "Jangir-e-Lai", 4, 5, "Karakoram Highway", false);
    addPlace("Jangir-e-Lai", "Bridge");
    addEdge("Jangir-e-Lai", "Rakaposhi View Point Hotel & Restaurant", 6.2, 8, "Karakoram Highway", false);
    addPlace("Rakaposhi View Point Hotel & Restaurant", "Hotel");
    addEdge("Rakaposhi View Point Hotel & Restaurant", "Hunza Hills Hotel", 18, 20, "Karakoram Highway", false);
    addPlace("Hunza Hills Hotel", "Hotel");
    addEdge("Hunza Hills Hotel", "Hunza Bazar", 4.2, 7, "Karakoram Highway", false);
    addPlace("Hunza Bazar", "Tourist Point");
    addEdge("Hunza Bazar", "Arcadian Inn Hotel", 2.1, 3, "Karakoram Highway", false);
    addPlace("Arcadian Inn Hotel", "Hotel");
    addEdge("Arcadian Inn Hotel", "Hunza Valley", 2.3, 3, "Karakoram Highway", false);
    addPlace("Hunza Valley", "City");
    addEdge("Hunza Valley", "Karakoram Highway Monument", 2.1, 3, "Karakoram Highway", false);
    addPlace("Karakoram Highway Monument", "Road Junction");
    addEdge("Karakoram Highway Monument", "Lahori Stay Area", 4.4, 6, "Karakoram Highway", false);
    addPlace("Lahori Stay Area", "Hotel");
    addEdge("Lahori Stay Area", "Baskochi Meadows Ayeenabad", 3.5, 8, "Karakoram Highway", false);
    addPlace("Baskochi Meadows Ayeenabad", "Tourist Point");
    addEdge("Baskochi Meadows Ayeenabad", "Attabad Lake", 0.7, 2, "Karakoram Highway", false);
    addPlace("Attabad Lake", "Tourist Point");
    addEdge("Skardu Moor", "Alam Bridge Inscription", 0.55, 1, "S-1", false);
    addPlace("Alam Bridge Inscription", "Bridge");
    addEdge("Alam Bridge Inscription", "Alamdar Masjid", 27, 24, "S-1", false);
    addPlace("Alamdar Masjid", "Hotel");
    addEdge("Alamdar Masjid", "Karakoram Fueling Station", 0.6, 1, "S-1", false);
    addPlace("Karakoram Fueling Station", "Petrol Pump");
    addEdge("Karakoram Fueling Station", "Kutwal Lake (hotel)", 3.1, 3, "S-1", false);
    addPlace("Kutwal Lake (hotel)", "Hotel");
    addEdge("Kutwal Lake (hotel)", "Baroluma Bridge", 25, 25, "S-1", false);
    addPlace("Baroluma Bridge", "Bridge");
    addEdge("Baroluma Bridge", "Chamachu Village", 8.5, 9, "S-1", false);
    addPlace("Chamachu Village", "Tourist Point");
    addEdge("Chamachu Village", "Dorote Subsar", 5, 6, "S-1", false);
    addPlace("Dorote Subsar", "Tourist Point");
    addEdge("Dorote Subsar", "Quality 1 Midway Filling Station", 9.6, 12, "S-1", false);
    addPlace("Quality 1 Midway Filling Station", "Petrol Pump");
    addEdge("Quality 1 Midway Filling Station", "Chashma Hotel", 14, 14, "S-1", false);
    addPlace("Chashma Hotel", "Hotel");
    addEdge("Chashma Hotel", "Mulakor", 12, 15, "S-1", false);
    addPlace("Mulakor", "Tourist Point");
    addEdge("Mulakor", "Markhor View Hotel", 10, 12, "S-1", false);
    addPlace("Markhor View Hotel", "Hotel");
    addEdge("Markhor View Hotel", "Garbidas", 11, 11, "S-1", false);
    addPlace("Garbidas", "Tourist Point");
    addEdge("Garbidas", "Ten Bed Hospital", 4.6, 6, "S-1", false);
    addPlace("Ten Bed Hospital", "Hospital");
    addEdge("Ten Bed Hospital", "Chuscha View Point", 8.7, 11, "S-1", false);
    addPlace("Chuscha View Point", "Tourist Point");
    addEdge("Chuscha View Point", "Shabees Filling Station", 8.7, 11, "S-1", false);
    addPlace("Shabees Filling Station", "Petrol Pump");
    addEdge("Shabees Filling Station", "Wamiq Skardu Resort", 6.6, 9, "S-1", false);
    addPlace("Wamiq Skardu Resort", "Hotel");
    addEdge("Wamiq Skardu Resort", "Skardu", 7.1, 17, "S-1", false);
    addPlace("Skardu", "City");
}