/*
    LAB 12 - LAB TASK 1: Implement the MST part of your project
    Project: City Ambulance Dispatch System

    The city wants to lay an emergency phone/cable line along the roads so that
    ALL 5 areas are connected, using the LEAST total km of cable.
    Prim's algorithm starts from the hospital area and keeps adding the cheapest
    road that connects a new area, until every area is in the tree.
*/

#include <iostream>     // gives us cin and cout
#include <string>       // gives us the string type for area names
using namespace std;    // lets us write cout instead of std::cout

const int N = 5;        // the city has 5 areas (vertices)
const int INF = 9999;   // a very big number meaning "no road found yet" (infinity)

string area[N] = { "G-8", "H-8", "F-8", "I-8", "Blue Area" };  // names of areas 0 to 4

int road[N][N] = {          // same city map as the project: road[i][j] = km, 0 = no road
    // G-8 H-8 F-8 I-8 Blue    (columns)
    {  0,  3,  0,  6,  5 },  // row 0: roads from G-8
    {  3,  0,  0,  3,  6 },  // row 1: roads from H-8
    {  0,  0,  0,  0,  4 },  // row 2: roads from F-8
    {  6,  3,  0,  0,  0 },  // row 3: roads from I-8
    {  5,  6,  4,  0,  0 }   // row 4: roads from Blue Area
};                           // end of the matrix

int hospitalArea = 0;       // the hospital (PIMS) is in area 0, G-8; the tree starts here

// finds the area (not yet in the MST) that has the smallest key
int minKey(int key[], bool inMST[]) {
    int min = INF, minIndex = -1;              // smallest key so far, and its area number
    for (int v = 0; v < N; v++)                // check every area
        if (!inMST[v] && key[v] < min) {       // not in the tree yet and cheaper than current min?
            min = key[v];                      // remember the new smallest key
            minIndex = v;                      // and which area it belongs to
        }                                      // end of the if
    return minIndex;                           // return the cheapest area to add next
}                                              // end of minKey

// prints the roads chosen for the MST and the total length
void printMST(int parent[]) {
    int total = 0;                             // total km of cable needed
    cout << "\n--- Emergency Network Plan (Prim's MST) ---\n";   // heading
    for (int i = 0; i < N; i++) {              // go through every area
        if (parent[i] == -1) continue;         // skip the root (it has no road to a parent)
        cout << area[parent[i]] << " <--> " << area[i]           // print the two connected areas
             << "   " << road[i][parent[i]] << " km\n";          // and the length of that road
        total = total + road[i][parent[i]];    // add this road to the total
    }                                          // end of the loop
    cout << "Total cable needed: " << total << " km\n";        // print the total length
}                                              // end of printMST

// builds the minimum spanning tree using Prim's algorithm
void primMST() {
    int parent[N];                             // parent[v] = area that v is connected to in the MST
    int key[N];                                // key[v] = cheapest road found so far that reaches v
    bool inMST[N];                             // inMST[v] = true when v has been added to the tree

    for (int i = 0; i < N; i++) {              // start-up for every area
        key[i] = INF;                          // no road found yet, so cost is infinity
        inMST[i] = false;                      // nothing is in the tree yet
    }                                          // end of the start-up loop

    key[hospitalArea] = 0;                     // start from the hospital area (G-8) with cost 0
    parent[hospitalArea] = -1;                 // the starting area has no parent (it is the root)

    for (int count = 0; count < N - 1; count++) {   // a tree with N areas needs N-1 roads
        int u = minKey(key, inMST);            // pick the cheapest area not yet in the tree
        inMST[u] = true;                       // add it to the tree

        for (int v = 0; v < N; v++)            // look at every neighbour v of u
            if (road[u][v] != 0 && !inMST[v] && road[u][v] < key[v]) {  // road exists, v not in tree, and cheaper?
                parent[v] = u;                 // connect v to the tree through u
                key[v] = road[u][v];           // remember this cheaper cost
            }                                  // end of the if
    }                                          // end of the main loop

    printMST(parent);                          // show the result
}                                              // end of primMST

int main() {                                   // the program starts here
    cout << "City roads (all 6):\n";           // show the original roads first
    int all = 0;                               // total km of all roads
    for (int i = 0; i < N; i++)                // every area i
        for (int j = i + 1; j < N; j++)        // every area j after i (so each road prints once)
            if (road[i][j] != 0) {             // if there is a road between i and j
                cout << area[i] << " - " << area[j] << "   " << road[i][j] << " km\n";  // print it
                all = all + road[i][j];        // add it to the total
            }                                  // end of the if
    cout << "Total of all roads: " << all << " km\n";   // print the total of all roads

    primMST();                                 // build and print the MST

    return 0;                                  // end the program successfully
}                                              // end of main