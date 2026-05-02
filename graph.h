#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
using namespace std;

struct Edge {
    int to;
    double distance;
    double time;
    double cost;
    string type;
};

class Graph {
public:
    vector<vector<Edge>> adj;

    Graph(int n);
    void addEdge(int from, int to, double distance, double time, double cost, string type);
};

#endif