#include "graph.h"
#include <fstream>
#include <limits>
#include <queue>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm> 

struct CompareDist {
    std::unordered_map<int, double> distanceMap;

    CompareDist(std::unordered_map<int, double> dist): distanceMap(dist) {}

    bool operator()(int left, int right) {
        return distanceMap[left] > distanceMap[right];
    }
};

void Graph::insert(int a, int b, double distance, double speed, double adjustmentFactor) {
    if (adjList.find(a) != adjList.end() && adjList[a].find(b) != adjList[a].end()) {
        adjList[a][b].distance = distance;
        adjList[a][b].speed = speed;
    } else {
        adjList[a][b] = Edge(distance, speed, adjustmentFactor);
    }

    if (adjList.find(b) != adjList.end() && adjList[b].find(a) != adjList[b].end()) {
        adjList[b][a].distance = distance;
        adjList[b][a].speed = speed;
    } else {
        adjList[b][a] = Edge(distance, speed, adjustmentFactor);
    }
}

bool Graph::traffic(int a, int b, double adjustmentFactor) {
    if (adjList.find(a) != adjList.end() && adjList[a].find(b) != adjList[a].end()) {
        adjList[a][b].adjustmentFactor = adjustmentFactor;
        adjList[b][a].adjustmentFactor = adjustmentFactor;
        return true; 
    } 
    return false; 
}

bool Graph::deleteVertex(int a) {
    if (adjList.find(a) != adjList.end()) {
        for (auto it = adjList[a].begin(); it != adjList[a].end(); it++) {
            adjList[it->first].erase(a);
        }
        adjList.erase(a);
        return true;
    }
    return false;
}

void Graph::printAdjacentVertices(int a) {
    if (adjList.find(a) != adjList.end()) {
        for (auto neighborIt = adjList[a].begin(); neighborIt != adjList[a].end(); neighborIt++) {
            std::cout << neighborIt->first << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "failure" << std::endl;
    }
}

bool Graph::update(std::string filename) {
    std::ifstream file(filename);
    int a, b;
    double adjustmentFactor;
    int count = 0; 

    while (file >> a >> b >> adjustmentFactor) {
        if(traffic(a, b, adjustmentFactor)) count++;
    }

    return (count > 0); 
}

void Graph::load(std::string filename) {
    std::ifstream file(filename);
    int a, b;
    double distance, speed;

    while (file >> a >> b >> distance >> speed) {
        insert(a, b, distance, speed);
    }
}

void Graph::path(int a, int b) {
    if (adjList.find(a) == adjList.end() || adjList.find(b) == adjList.end()) {
        std::cout << "failure" << std::endl;
        return;
    }

    std::unordered_map<int, double> dist;
    std::unordered_map<int, int> prev;
    CompareDist comp(dist);
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;


    for (auto node = adjList.begin(); node != adjList.end(); node++) {
        dist[node->first] = std::numeric_limits<double>::infinity();
        prev[node->first] = -1;
    }

    dist[a] = 0;
    pq.push(a);

    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();

        if (u == b) break;

        for (auto neighborIt = adjList[u].begin(); neighborIt != adjList[u].end(); neighborIt++) {
            int v = neighborIt->first;
            double weight = neighborIt->second.distance / (neighborIt->second.speed * neighborIt->second.adjustmentFactor);
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                prev[v] = u;
                pq.push(v);
            }
        }

    }

    if (dist[b] == std::numeric_limits<double>::infinity()) {
        std::cout << "failure" << std::endl;
        return;
    }

    std::vector<int> path;
    for (int at = b; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end()); 

    for (int p : path) {
        std::cout << p << " ";
    }
    std::cout << std::endl;
}

double Graph::lowest(int a, int b) {
    if (adjList.find(a) == adjList.end() || adjList.find(b) == adjList.end()) {
        return -1; 
    }

    std::unordered_map<int, double> dist;
    CompareDist comp(dist);
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq;

    for (auto node = adjList.begin(); node != adjList.end(); node++) {
        dist[node->first] = std::numeric_limits<double>::infinity();
    }

    dist[a] = 0;
    pq.push(a);

    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();

        if (u == b) break;

        for (auto neighborIt = adjList[u].begin(); neighborIt != adjList[u].end(); neighborIt++) {
            int v = neighborIt->first;
            double weight = neighborIt->second.distance / (neighborIt->second.speed * neighborIt->second.adjustmentFactor);
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push(v);
            }
        }
    }

    return dist[b] == std::numeric_limits<double>::infinity() ? -1 : dist[b];
}