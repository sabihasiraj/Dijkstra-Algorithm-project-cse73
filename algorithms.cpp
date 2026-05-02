#include "graph.h"
#include <queue>
#include <vector>
#include <limits>
#include <algorithm>
#include <set>

using namespace std;

double getWeight(const Edge& e, int mode, double a, double b, double c) {
    if (mode == 1) return e.distance;
    if (mode == 2) return e.time;
    if (mode == 3) return e.cost;
    if (mode == 4) return a * e.distance + b * e.time + c * e.cost;
    return e.distance;
}

vector<int> dijkstra(Graph& g, int start, int target, int mode,
                     double a, double b, double c, double& totalCost,
                     vector<bool>& blocked,
                     set<string>& blockedTypes) {

    int n = g.adj.size();

    vector<double> dist(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        pair<double, int> top = pq.top();
        double currentDist = top.first;
        int u = top.second;
        pq.pop();

        if (currentDist > dist[u]) continue;
        if (blocked[u]) continue;

        for (const Edge& e : g.adj[u]) {

            if (blockedTypes.count(e.type)) continue;
            if (blocked[e.to]) continue;

            double weight = getWeight(e, mode, a, b, c);

            if (dist[u] + weight < dist[e.to]) {
                dist[e.to] = dist[u] + weight;
                parent[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    totalCost = dist[target];

    vector<int> path;

    if (totalCost == numeric_limits<double>::infinity()) {
        return path;
    }

    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());
    return path;
}