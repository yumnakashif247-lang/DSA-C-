#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <fstream>

using namespace std;


extern double fuelRate;

struct Edge {
    string destination;
    double distance;
    int time;
    double fuelUsage;
    string roadName;
    bool blocked;
    string reason;
};

struct Node {
    string name;
    string type;
};

struct result {
    vector<string> path;
    double totalDistance = 0;
    double totalTime = 0;
    double totalFuel = 0;
    bool found = false;
};