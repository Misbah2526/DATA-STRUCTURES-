#include <iostream>       // For input and output
using namespace std;      // To use cout without std::

int adj[8][8] = {0};      // 2D array to store graph connections
bool visited[8] = {false}; // Stores whether a vertex is visited or not

void DFS(int node)        // Function for Depth First Search
{
    visited[node] = true; // Mark current vertex as visited

    cout << char('A' + node) << " "; // Display vertex name

    for (int i = 0; i < 8; i++) // Check all vertices in current row
    {
        // Check if connection exists and vertex is not visited
        if (adj[node][i] == 1 && !visited[i])
        {
            DFS(i);       // Recursively visit the connected vertex
        }
    }
}

int main()
{
    // Add undirected edges in adjacency matrix

    adj[0][1] = adj[1][0] = 1; // A-B
    adj[0][3] = adj[3][0] = 1; // A-D
    adj[0][2] = adj[2][0] = 1; // A-C
    adj[1][3] = adj[3][1] = 1; // B-D
    adj[1][7] = adj[7][1] = 1; // B-H
    adj[2][3] = adj[3][2] = 1; // C-D
    adj[2][4] = adj[4][2] = 1; // C-E
    adj[3][4] = adj[4][3] = 1; // D-E
    adj[3][5] = adj[5][3] = 1; // D-F
    adj[4][6] = adj[6][4] = 1; // E-G
    adj[6][7] = adj[7][6] = 1; // G-H

    cout << "DFS Traversal: "; // Display heading

    DFS(0);                   // Start DFS from A (index 0)

    return 0;                 // End program
}