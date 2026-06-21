#pragma once
#include "Global.h"


extern unordered_map<string, list<Edge>> graph;
extern unordered_map<string, bool> blockedNode;
extern vector<Node> Places;
extern set<string> addedPlaces;

string findNode(string input);
void addPlace(string name, string type);
void addEdge(string u, string v, double d, int t, string r, bool b);
void drawGraph();
void saveBlockRoadFile(string u, string reason);
void removeBlockRoadFromFile(string u);
void blockNode(string u, string Reason, bool saveFile = true);
void loadBlockRoadFile();
void unBlockedNode(string u);
void showBlockedNodes();
bool isBlocked(string node);