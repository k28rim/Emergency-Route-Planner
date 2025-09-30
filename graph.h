#include <unordered_map>
#include <string>
#include <vector>
#include <queue>
#include <iostream>
#include <fstream>

class Edge {
public:
    double distance;
    double speed;
    double adjustmentFactor;

    Edge(double dist = 0, double spd = 0, double adjFactor = 1.0)
        : distance(dist), speed(spd), adjustmentFactor(adjFactor) {}
};

class Graph {
private:
    std::unordered_map<int, std::unordered_map<int, Edge>> adjList;

public:
    void insert(int a, int b, double distance, double speed, double adjustmentFactor = 1.0);
    bool traffic(int a, int b, double adjustmentFactor);
    bool deleteVertex(int a);
    void printAdjacentVertices(int a);
    bool update(std::string filename);
    void load(std::string filename);
    void path(int a, int b);
    double lowest(int a, int b);
};

