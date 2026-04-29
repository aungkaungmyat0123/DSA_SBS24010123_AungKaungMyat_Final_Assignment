/*
 * ============================================================
 *  main.cpp — SwiftLoad Logistics System Entry Point
 *  Unit 19: Data Structures & Algorithms — Final Assignment
 * ============================================================
 *
 *  This file ties together all components and demonstrates:
 *    - Goods ADT          (Task 1.1) → see goods.h
 *    - FIFO Queue         (Task 1.2)
 *    - Dijkstra's routing (Task 2.3)
 *    - Full system run
 *
 *  Other components have their own standalone files:
 *    - sorting.cpp  → Task 1.3  (Bubble Sort & QuickSort)
 *    - stack.cpp    → Task 2.1, 2.2 (Stack ADT)
 *    - avl.cpp      → Task 3.1–3.4  (AVL Tree)
 *
 *  Compile all:
 *    g++ -std=c++17 -o goods    goods.cpp
 *    g++ -std=c++17 -o sorting  sorting.cpp
 *    g++ -std=c++17 -o stack    stack.cpp
 *    g++ -std=c++17 -o avl      avl.cpp
 *    g++ -std=c++17 -o main     main.cpp
 *
 *  Run: ./main
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <climits>
#include <iomanip>
#include <algorithm>
#include "goods.h"
#include "queue.h"
#include "sorting.h"
#include "Avl.h"

using namespace std;


// ============================================================
// SECTION 2 — DIJKSTRA'S SHORTEST PATH (Task 2.3)
// ============================================================

/*
 * SwiftLoad distribution map (6 nodes):
 *
 *   Node 0 = W  (Warehouse — source)
 *   Node 1 = A
 *   Node 2 = B
 *   Node 3 = C
 *   Node 4 = E
 *   Node 5 = D  (Depot — destination)
 *
 * Edge list:
 *   W → A : 10 km
 *   W → C :  8 km
 *   A → B :  6 km
 *   A → E :  7 km
 *   C → E :  5 km
 *   B → D :  4 km
 *   E → D :  9 km
 *
 * Shortest path W → D = W → A → B → D = 20 km
 */

const int NODES = 6;
const int INF   = INT_MAX;
const string NODE_NAMES[] = {
    "W(Warehouse)", "A", "B", "C", "E", "D(Depot)"
};

void dijkstra(int graph[NODES][NODES], int src) {
    vector<int>  dist(NODES, INF);
    vector<bool> visited(NODES, false);
    vector<int>  prev(NODES, -1);
    vector<int>  stepsTo(NODES, 0);    // track how many steps to reach each node

    dist[src] = 0;

    cout << "\n  Step-by-step distance table:\n";
    cout << "  " << string(65, '-') << "\n";
    cout << "  " << left
         << setw(6)  << "Step"
         << setw(18) << "Node visited"
         << setw(8)  << "W"
         << setw(6)  << "A"
         << setw(6)  << "B"
         << setw(6)  << "C"
         << setw(6)  << "E"
         << setw(6)  << "D" << "\n";
    cout << "  " << string(65, '-') << "\n";

    for (int step = 0; step < NODES; step++) {
        // Find unvisited node with smallest known distance
        int u = -1;
        for (int v = 0; v < NODES; v++)
            if (!visited[v] && (u == -1 || dist[v] < dist[u]))
                u = v;

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        // Update neighbours
        for (int v = 0; v < NODES; v++) {
            if (!visited[v] && graph[u][v] != 0 && dist[u] != INF) {
                int newDist = dist[u] + graph[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
        }

        // Print current state of distance table
        cout << "  " << setw(6) << (step + 1)
             << setw(18) << NODE_NAMES[u];
        for (int v = 0; v < NODES; v++) {
            if (dist[v] == INF) cout << setw(6) << "inf";
            else                 cout << setw(6) << dist[v];
        }
        cout << "\n";
    }

    // Print final shortest paths
    cout << "\n  " << string(65, '-') << "\n";
    cout << "  Final shortest paths from " << NODE_NAMES[src] << ":\n";
    cout << "  " << string(65, '-') << "\n";

    for (int i = 0; i < NODES; i++) {
        cout << "  To " << left << setw(16) << NODE_NAMES[i] << ": ";
        if (dist[i] == INF) {
            cout << "Unreachable\n";
            continue;
        }
        cout << right << setw(3) << dist[i] << " km  |  Path: ";

        // Reconstruct path by tracing prev[] backwards
        vector<int> path;
        for (int at = i; at != -1; at = prev[at])
            path.push_back(at);
        reverse(path.begin(), path.end());

        for (int j = 0; j < (int)path.size(); j++) {
            cout << NODE_NAMES[path[j]];
            if (j + 1 < (int)path.size()) cout << " → ";
        }
        cout << "\n";
    }
}


// ============================================================
// DEMO FUNCTIONS
// ============================================================

void demoGoodsADT() {
    cout << "\n[TASK 1.1] GOODS ADT\n";
    cout << string(60, '=') << "\n";

    // Create valid cargo items
    Goods g1("Laptop",      CargoType::FRAGILE,     2.5f);
    Goods g2("Steel Rods",  CargoType::STANDARD,  450.0f);
    Goods g3("Vaccine Box", CargoType::PERISHABLE,  8.0f);
    Goods g4("Fuel Drum",   CargoType::HAZARDOUS,  80.0f);

    cout << "  Valid cargo items created:\n";
    cout << "    " << g1.toString() << "\n";
    cout << "    " << g2.toString() << "\n";
    cout << "    " << g3.toString() << "\n";
    cout << "    " << g4.toString() << "\n";

    // Demonstrate updateWeight
    cout << "\n  Updating Steel Rods weight from 450 to 480 kg:\n";
    g2.updateWeight(480.0f);
    cout << "    " << g2.toString() << "\n";

    // Demonstrate error handling
    cout << "\n  Attempting to create invalid Goods:\n";
    try {
        Goods bad("", CargoType::STANDARD, -10.0f);
    } catch (const invalid_argument& e) {
        cout << "    Caught: " << e.what() << "\n";
    }
    try {
        Goods bad2("Box", CargoType::STANDARD, -10.0f);
    } catch (const out_of_range& e) {
        cout << "    Caught: " << e.what() << "\n";
    }
}

void demoFIFOQueue() {
    cout << "\n[TASK 1.2] FIFO QUEUE — TRUCK LOADING BAY\n";
    cout << string(60, '=') << "\n";

    TruckQueue bay;

    cout << "\n  Trucks arriving at SwiftLoad loading bay:\n";
    bay.arrive("Truck-A | Electronics | 08:00");
    bay.arrive("Truck-B | Furniture   | 08:15");
    bay.arrive("Truck-C | Food Supply | 08:30");

    cout << "\n";
    bay.printState();

    cout << "\n  Loading bay opens — processing in arrival order:\n";
    bay.loadNext();
    bay.printState();

    bay.loadNext();
    bay.printState();

    bay.loadNext();
    cout << "  Queue empty: " << (bay.isEmpty() ? "true" : "false") << "\n";

    // Error handling: empty queue
    cout << "\n  Attempting to load from empty queue:\n";
    try {
        bay.loadNext();
    } catch (const underflow_error& e) {
        cout << "    Caught: " << e.what() << "\n";
    }
}

void demoDijkstra() {
    cout << "\n[TASK 2.3] DIJKSTRA'S SHORTEST PATH ROUTING\n";
    cout << string(60, '=') << "\n";

    cout << "\n  Distribution map:\n";
    cout << "          10          6\n";
    cout << "    W ─────────── A ─────────── B\n";
    cout << "    │             │              │\n";
    cout << "  8 │           7 │              │ 4\n";
    cout << "    │             │              │\n";
    cout << "    C ─────────── E ──────────── D\n";
    cout << "          5                  9\n\n";

    // Adjacency matrix: 0=W, 1=A, 2=B, 3=C, 4=E, 5=D
    int graph[NODES][NODES] = {
        //  W    A    B    C    E    D
        {   0,  10,   0,   8,   0,   0 },  // W
        {  10,   0,   6,   0,   7,   0 },  // A
        {   0,   6,   0,   0,   0,   4 },  // B
        {   8,   0,   0,   0,   5,   0 },  // C
        {   0,   7,   0,   5,   0,   9 },  // E
        {   0,   0,   4,   0,   9,   0 }   // D
    };

    dijkstra(graph, 0);

    cout << "\n  Optimal delivery route: W → A → B → D = 20 km\n";
}


// ── Main ──────────────────────────────────────────────────────
int main() {
    cout << "============================================================\n";
    cout << "  SwiftLoad Logistics System — Main Demo\n";
    cout << "  Unit 19: Data Structures & Algorithms\n";
    cout << "============================================================\n";
    cout << "\n  Other modules:\n";
    cout << "    Run ./goods   → Task 1.1 Goods ADT demo\n";
    cout << "    Run ./sorting → Task 1.3 Bubble Sort & QuickSort\n";
    cout << "    Run ./stack   → Task 2.1/2.2 Stack ADT\n";
    cout << "    Run ./avl     → Task 3.1-3.4 AVL Tree\n";

    // Shifted behavior: launch specific tasks (1.2 and 2.3)
    cout << "\n== Running Task 1.2: FIFO Queue Demo ==\n";
    extern int queueDemoMain();
    queueDemoMain();

    // Task 1.3 — Sorting performance comparison (bubble vs quick)
    cout << "\n== Running Task 1.3: Sorting Performance Comparison ==\n";
    vector<float> sample = {45.0f,120.0f,8.0f,67.0f,200.0f,33.0f,95.0f,14.0f,78.0f,150.0f,55.0f,30.0f};
    comparePerformance(sample);

    cout << "\n== Running Task 2.3: Dijkstra Demo ==\n";
    int graph[NODES][NODES] = {
        {   0,  10,   0,   8,   0,   0 },
        {  10,   0,   6,   0,   7,   0 },
        {   0,   6,   0,   0,   0,   4 },
        {   8,   0,   0,   0,   5,   0 },
        {   0,   7,   0,   5,   0,   9 },
        {   0,   0,   4,   0,   9,   0 }
    };
    dijkstra(graph, 0);

    cout << "\n== Running Task 3.x: AVL Memory Measurement ==\n";
    measureAVLMemory();
    runAVLTests();




    cout << "\n============================================================\n";
    cout << "  Main Demo Complete.\n";
    cout << "============================================================\n";
    return 0;
}