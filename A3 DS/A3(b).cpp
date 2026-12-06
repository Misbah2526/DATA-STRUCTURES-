#include <iostream>       // For input and output
#include <queue>          // For using queue
using namespace std;      // To avoid writing std::

int adj[8][8] = {0};      // Adjacency matrix of 8 vertices
bool visited[8] = {false}; // Initially all vertices are unvisited

void BFS(int start)       // BFS function takes starting vertex
{
    queue<int> q;         // Create an empty queue

    visited[start] = true; // Mark starting vertex as visited
    q.push(start);         // Insert starting vertex into queue

    while (!q.empty())     // Repeat while queue is not empty
    {
        int node = q.front(); // Get front vertex of queue
        q.pop();              // Remove front vertex from queue

        cout << char('A' + node) << " "; // Display current vertex

        for (int i = 0; i < 8; i++) // Check all vertices in its row
        {
            // Check connection and whether vertex is unvisited
            if (adj[node][i] == 1 && !visited[i])
            {
                visited[i] = true; // Mark vertex as visited
                q.push(i);          // Insert vertex into queue
            }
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

    cout << "BFS Traversal: "; // Display heading

    BFS(0);                    // Start BFS from A

    return 0;                  // End program
}