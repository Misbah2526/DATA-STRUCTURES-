#include <iostream>       // For input and output
#include <queue>          // For using queue
using namespace std;      // To use cout without std::

int adj[8][8] = {0};      // Directed adjacency matrix

int main()
{
    int indegree[8] = {0}; // Initially indegree of every vertex is zero

    // Add directed edges (only one direction)

    adj[0][1] = 1; // A -> B
    adj[1][3] = 1; // B -> D
    adj[0][3] = 1; // A -> D
    adj[0][2] = 1; // A -> C
    adj[3][4] = 1; // D -> E
    adj[3][5] = 1; // D -> F
    adj[3][2] = 1; // D -> C
    adj[4][2] = 1; // E -> C
    adj[4][6] = 1; // E -> G
    adj[1][7] = 1; // B -> H
    adj[7][6] = 1; // H -> G

    // Calculate indegree of every vertex
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (adj[i][j] == 1) // Check if an edge exists
            {
                indegree[j]++;  // Increase destination indegree
            }
        }
    }

    queue<int> q;             // Create an empty queue

    // Insert vertices having zero indegree
    for (int i = 0; i < 8; i++)
    {
        if (indegree[i] == 0) // Check for zero indegree
        {
            q.push(i);        // Insert vertex into queue
        }
    }

    cout << "Topological Sorting: "; // Display heading

    int count = 0;            // Count processed vertices

    while (!q.empty())        // Repeat until queue is empty
    {
        int node = q.front(); // Get first vertex
        q.pop();              // Remove it from queue

        cout << char('A' + node) << " "; // Display vertex

        count++;              // Increase processed vertex count

        // Check all neighbours of current vertex
        for (int i = 0; i < 8; i++)
        {
            if (adj[node][i] == 1) // Check if edge exists
            {
                indegree[i]--;    // Decrease neighbour's indegree

                if (indegree[i] == 0) // Check if indegree becomes zero
                {
                    q.push(i);    // Insert neighbour into queue
                }
            }
        }
    }

    // Check whether graph contains a cycle
    if (count == 8)
    {
        cout << "\nGraph does not contain a cycle."; // No cycle
    }
    else
    {
        cout << "\nGraph contains a cycle."; // Cycle exists
    }

    return 0;                 // End program
}