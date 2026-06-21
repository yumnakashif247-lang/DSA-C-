#include "Routing.h"
#include "Graph.h"
#include "UI.h"

string convertTime(double mins) {
    int hours = mins / 60;
    int minutes = (int)mins % 60;
    string result = "";
    if (hours > 0) {
        result += to_string(hours) + " hour";
        if (hours > 1) result += "s ";
    }
    result += to_string(minutes) + " min";
    return result;
}

result shortestPath(string src, string dest) {
    src = formatName(src);
    dest = formatName(dest);
    src = findNode(src);
    dest = findNode(dest);

    result res;
    if (src == "" || dest == "") return res;

    unordered_map<string, double> findDistance;
    unordered_map<string, double> findTime;
    unordered_map<string, string> findPath;

    for (auto& u : graph) {
        findDistance[u.first] = 1e18;
        findTime[u.first] = 1e18;
    }

    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;
    findDistance[src] = 0;
    findTime[src] = 0;
    pq.push({ 0, src });

    while (!pq.empty()) {
        string u = pq.top().second;
        pq.pop();

        if (isBlocked(u)) continue;
        if (u == dest) break;

        for (auto& e : graph[u]) {
            if (e.blocked || isBlocked(e.destination)) continue;

            double newDistance = findDistance[u] + e.distance;
            double newTime = findTime[u] + e.time;

            if (newDistance < findDistance[e.destination]) {
                findDistance[e.destination] = newDistance;
                findTime[e.destination] = newTime;
                findPath[e.destination] = u;
                pq.push({ newDistance, e.destination });
            }
        }
    }

    if (findDistance[dest] == 1e18) {
        res.found = false;
        return res;
    }

    string current = dest;
    while (true) {
        res.path.push_back(current);
        if (current == src) break;
        current = findPath[current];
    }
    reverse(res.path.begin(), res.path.end());

    res.totalDistance = findDistance[dest];
    res.totalTime = findTime[dest];
    res.totalFuel = findDistance[dest] / fuelRate;
    res.found = true;
    return res;
}

result fastestPath(string src, string dest) {
    src = formatName(src);
    dest = formatName(dest);
    src = findNode(src);
    dest = findNode(dest);

    result res;
    if (src == "" || dest == "") return res;

    unordered_map<string, double> findDistance;
    unordered_map<string, double> findTime;
    unordered_map<string, string> findPath;

    for (auto& e : graph) {
        findDistance[e.first] = 1e18;
        findTime[e.first] = 1e18;
    }

    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;
    findDistance[src] = 0;
    findTime[src] = 0;
    pq.push({ 0, src });

    while (!pq.empty()) {
        string u = pq.top().second;
        pq.pop();

        if (isBlocked(u)) continue;
        if (u == dest) break;

        for (auto& e : graph[u]) {
            if (e.blocked || isBlocked(e.destination)) continue;

            double newDistance = findDistance[u] + e.distance;
            double newTime = findTime[u] + e.time;

            if (newTime < findTime[e.destination]) {
                findTime[e.destination] = newTime;
                findDistance[e.destination] = newDistance;
                findPath[e.destination] = u;
                pq.push({ newTime, e.destination });
            }
        }
    }

    if (findTime[dest] == 1e18) {
        res.found = false;
        return res;
    }

    string current = dest;
    while (true) {
        res.path.push_back(current);
        if (current == src) break;
        current = findPath[current];
    }
    reverse(res.path.begin(), res.path.end());

    res.totalDistance = findDistance[dest];
    res.totalTime = findTime[dest];
    res.totalFuel = findDistance[dest] / fuelRate;
    res.found = true;
    return res;
}

void recommendNearestHotel(string src) {
    src = formatName(src);
    string srcNode = findNode(src);
    if (srcNode == "") {
        cout << "Invalid Source Location!\n";
        return;
    }

    double bestDistance = 1e18;
    result bestRoute;
    string nearestHotel = "";

    for (auto& p : Places) {
        string type = formatName(p.type);
        if (type != "hotel") continue;

        result r = fastestPath(srcNode, p.name);
        if (r.found && r.totalDistance < bestDistance) {
            bestDistance = r.totalDistance;
            bestRoute = r;
            nearestHotel = p.name;
        }
    }

    if (!bestRoute.found) {
        cout << "No hotel is reachable right now.\n";
        return;
    }

    cout << "\n===== NEAREST SAFE PLACE ======\n";
    cout << " No route found to destination.\n";
    cout << " Recommended Safe Hotel: " << nearestHotel << endl;
    cout << "=================================\n";
    cout << "\tRoute:\n";

    for (size_t i = 0; i < bestRoute.path.size(); i++) {
        cout << "[" << i + 1 << "] " << bestRoute.path[i] << endl;
        if (i != bestRoute.path.size() - 1)
            cout << "   |\n   v\n";
    }

    cout << "\nDistance    : " << bestRoute.totalDistance << " km";
    cout << "\nTime        : " << convertTime(bestRoute.totalTime);
    cout << "\nAverage Fuel: " << bestRoute.totalFuel << " Liters\n";
}

void emergencyService(string type, string src) {
    src = formatName(src);
    type = formatName(type);
    string srcNode = findNode(src);

    if (srcNode == "") {
        cout << "Invalid Source Location!\n";
        return;
    }

    double bestCost = 1e18;
    result bestRoute;
    string nearestPlace = "";
    bool foundAny = false;

    for (auto& p : Places) {
        string placeType = formatName(p.type);
        if (placeType.find(type) == string::npos) continue;

        foundAny = true;
        result r = fastestPath(srcNode, p.name);
        if (r.found && r.totalDistance < bestCost) {
            bestCost = r.totalDistance;
            bestRoute = r;
            nearestPlace = p.name;
        }
    }

    if (!foundAny) {
        cout << "No places found for this service type!\n";
        return;
    }
    if (!bestRoute.found) {
        cout << "No route found from your location!\n";
        recommendNearestHotel(src);
        return;
    }

    cout << "\t\t===== EMERGENCY SERVICE RESULT =====\n";
    cout << "Nearest " << type << ": " << nearestPlace << "\n\n";
    cout << "\tRoute:\n";
    for (size_t i = 0; i < bestRoute.path.size(); i++) {
        cout << "\t[" << i + 1 << "]" << bestRoute.path[i] << endl;
        if (i != bestRoute.path.size() - 1)
            cout << "\t    |\n\t    v\n";
    }

    cout << "\n\nTotal Distance: " << bestRoute.totalDistance << " km";
    cout << "\nTotal Time      : " << convertTime(bestRoute.totalTime);
    cout << "\nAverage Fuel    : " << bestRoute.totalFuel << " Liter\n";
}