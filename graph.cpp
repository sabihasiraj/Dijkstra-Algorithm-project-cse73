#include "graph.h"

Graph::Graph(int n) {
    adj.resize(n);
}

void Graph::addEdge(int from, int to, double distance, double time, double cost, string type) {
    adj[from].push_back({to, distance, time, cost, type});
}