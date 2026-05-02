#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include <limits>
#include <set>
#include <iomanip>
#include "graph.h"

using namespace std;

// Dijkstra declaration
vector<int> dijkstra(Graph& g, int start, int target, int mode,
                     double a, double b, double c, double& totalCost,
                     vector<bool>& blocked,
                     set<string>& blockedTypes);

// Helper to evaluate edge weights for output matching
double getWeightMain(const Edge& e, int mode, double a, double b, double c) {
    if (mode == 1) return e.distance;
    if (mode == 2) return e.time;
    if (mode == 3) return e.cost;
    if (mode == 4) return a * e.distance + b * e.time + c * e.cost;
    return e.distance;
}

int main() {
    ifstream file("map.txt");

    if (!file) {
        cout << "Error opening file\n";
        return 1;
    }

    int n, m;
    file >> n >> m;

    Graph g(n);

    // Read edges
    for (int i = 0; i < m; i++) {
        int from, to;
        double d, t, c;
        string type;

        if (!(file >> from >> to >> d >> t >> c >> type)) {
            cout << "Error reading file at line " << i+1 << endl;
            break;
        }

        if (from < 0 || from >= n || to < 0 || to >= n) {
            cout << "Invalid edge in file\n";
            continue;
        }

        g.addEdge(from, to, d, t, c, type);
        g.addEdge(to, from, d, t, c, type);
    }

    file.close();

    // Input start & target
    int start, target;

    cout << "Enter start node: ";
    cin >> start;

    cout << "Enter target node: ";
    cin >> target;

    if (start < 0 || start >= n || target < 0 || target >= n) {
        cout << "Invalid nodes\n";
        return 1;
    }


    // Blocked nodes
    vector<bool> blocked(n, false);

    int k;
    cout << "How many nodes to avoid? ";
    cin >> k;

    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        if (x >= 0 && x < n)
            blocked[x] = true;
    }

    
    // Blocked edge types
    set<string> blockedTypes;

    int bt;
    cout << "How many transport types to avoid? ";
    cin >> bt;

    for (int i = 0; i < bt; i++) {
        string t;
        cin >> t;
        blockedTypes.insert(t);
    }

  
    // Mode selection
    int mode;
    cout << "\nChoose mode:\n";
    cout << "1 = Distance\n";
    cout << "2 = Time\n";
    cout << "3 = Cost\n";
    cout << "4 = Custom (a*distance + b*time + c*cost)\n";
    cout << "5 = Compare All Strategies\n";
    cout << "Enter mode: ";
    cin >> mode;

    if (mode < 1 || mode > 5) {
        cout << "Invalid mode\n";
        return 1;
    }

  
    // Weights for mode 4
    double a = 0, b = 0, c = 0;

    if (mode == 4) {
        cout << "Enter weights (a b c): ";
        cin >> a >> b >> c;
    }

    if (mode == 5) {
        cout << "\n";
        for (int m = 1; m <= 3; m++) {
            double loopTotalCost = 0;
            
            clock_t startT = clock();
            vector<int> p = dijkstra(g, start, target, m, 0, 0, 0, loopTotalCost, blocked, blockedTypes);
            clock_t endT = clock();
            
            double loopElapsed = double(endT - startT) / CLOCKS_PER_SEC;

            if (p.empty() || loopTotalCost == numeric_limits<double>::infinity()) {
                cout << "Shortest path (by ";
                if (m == 1) cout << "distance";
                else if (m == 2) cout << "time";
                else if (m == 3) cout << "cost";
                cout << "):\nNo path found\n\n";
                continue;
            }

            cout << "Shortest path (by ";
            if (m == 1) cout << "distance";
            else if (m == 2) cout << "time";
            else if (m == 3) cout << "cost";
            cout << "):\n";

            for (size_t i = 0; i < p.size(); i++) {
                cout << p[i];
                if (i != p.size() - 1) cout << " -> ";
            }
            cout << "\n\n";

            cout << "Path details:\n";
            cout << "Step | From | To | Transport | Distance (km) | Time (min) | Cost\n";
            cout << "----------------------------------------------------------------------------\n";

            int step = 1;
            cout << fixed << setprecision(2);
            for (size_t i = 0; i < p.size() - 1; i++) {
                int u = p[i];
                int v = p[i + 1];

                Edge bestEdge;
                double minWeight = numeric_limits<double>::infinity();

                for (const Edge& e : g.adj[u]) {
                    if (e.to == v && blockedTypes.count(e.type) == 0) {
                        double w = getWeightMain(e, m, 0, 0, 0);
                        if (w < minWeight) {
                            minWeight = w;
                            bestEdge = e;
                        }
                    }
                }

                cout << setw(4) << step << " | "
                     << setw(4) << u << " | "
                     << setw(2) << v << " | "
                     << setw(10) << bestEdge.type << " | "
                     << setw(12) << bestEdge.distance << " | "
                     << setw(10) << bestEdge.time << " | "
                     << setw(6) << bestEdge.cost << "\n";
                
                step++;
            }
            cout << "----------------------------------------------------------------------------\n";
            cout << "Computation time: " << loopElapsed << " sec\n\n";
        }
    } else {
        double totalCost;

        // Run Dijkstra
        clock_t startTime = clock();

        vector<int> path = dijkstra(g, start, target, mode,
                                   a, b, c, totalCost,
                                   blocked, blockedTypes);

        clock_t endTime = clock();
        double elapsed = double(endTime - startTime) / CLOCKS_PER_SEC;


        // Output
        cout << "\n=== Result (Mode " << mode << ") ===\n";

        if (path.empty() || totalCost == numeric_limits<double>::infinity()) {
            cout << "Path found: No\n";
            return 0;
        }

        //Calculate totals
        double totalDistance = 0, totalTime = 0, totalCostActual = 0;

        for (int i = 0; i < path.size() - 1; i++) {
            int u = path[i];
            int v = path[i + 1];

            Edge bestEdge;
            double minWeight = numeric_limits<double>::infinity();

            for (const Edge& e : g.adj[u]) {
                if (e.to == v && blockedTypes.count(e.type) == 0) {
                    double w = getWeightMain(e, mode, a, b, c);
                    if (w < minWeight) {
                        minWeight = w;
                        bestEdge = e;
                    }
                }
            }

            totalDistance += bestEdge.distance;
            totalTime += bestEdge.time;
            totalCostActual += bestEdge.cost;
        }

        //Summary
        cout << "Path found: Yes\n";
        cout << fixed << setprecision(2);
        cout << "Total distance: " << totalDistance << " km\n";
        cout << "Total time: " << totalTime << " min\n";
        cout << "Total cost: " << totalCostActual << "\n\n";

        //Path
        cout << "Shortest path (by ";
        if (mode == 1) cout << "distance";
        else if (mode == 2) cout << "time";
        else if (mode == 3) cout << "cost";
        else cout << "custom";
        cout << "):\n";

        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << "\n\n";

        //Table header
        cout << "Path details:\n";
        cout << "Step | From | To | Transport | Distance (km) | Time (min) | Cost\n";
        cout << "----------------------------------------------------------------------------\n";

        //Table rows
        int step = 1;

        for (int i = 0; i < path.size() - 1; i++) {
            int u = path[i];
            int v = path[i + 1];

            Edge bestEdge;
            double minWeight = numeric_limits<double>::infinity();

            for (const Edge& e : g.adj[u]) {
                if (e.to == v && blockedTypes.count(e.type) == 0) {
                    double w = getWeightMain(e, mode, a, b, c);
                    if (w < minWeight) {
                        minWeight = w;
                        bestEdge = e;
                    }
                }
            }

            cout << setw(4) << step << " | "
                 << setw(4) << u << " | "
                 << setw(2) << v << " | "
                 << setw(10) << bestEdge.type << " | "
                 << setw(12) << bestEdge.distance << " | "
                 << setw(10) << bestEdge.time << " | "
                 << setw(6) << bestEdge.cost << "\n";

            step++;
        }

        cout << "----------------------------------------------------------------------------\n";
        cout << "Total computation time: " << elapsed << " sec\n";
    }

    return 0;
}
