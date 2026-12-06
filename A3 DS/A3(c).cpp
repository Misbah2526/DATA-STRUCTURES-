#include <iostream>       // For input and output
#include <climits>        // For INT_MAX (infinity)
using namespace std;      // To use cout without std::

int adj[8][8] = {0};      // Matrix stores weights of graph edges

void dijkstra(int source) // Function takes starting vertex
{
    int dist[8];          // Stores shortest distance from source
    bool visited[8] = {false}; // Tracks visited vertices
    int parent[8];        // Stores previous vertex for shortest path

    for (int i = 0; i < 8; i++) // Initialize all vertices
    {
        dist[i] = INT_MAX; // Initially distance is infinity
        parent[i] = -1;    // Initially no parent exists
    }

    dist[source] = 0;      // Distance from A to A is zero

    for (int count = 0; count < 8; count++) // Repeat for all vertices
    {
        int min = INT_MAX; // Store minimum distance
        int u = -1;        // Store vertex having minimum distance

        // Find unvisited vertex with minimum distance
        for (int i = 0; i < 8; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i]; // Update minimum distance
                u = i;         // Store selected vertex
            }
        }

        if (u == -1)         // If no reachable vertex is found
            break;           // Stop the loop

        visited[u] = true;   // Mark selected vertex as visited

        // Check all neighbours of selected vertex
        for (int v = 0; v < 8; v++)
        {
            // Check if edge exists and neighbour is unvisited
            if (adj[u][v] > 0 && !visited[v])
            {
                // Calculate new distance and compare it
                if (dist[u] + adj[u][v] < dist[v])
                {
                    dist[v] = dist[u] + adj[u][v]; // Update distance
                    parent[v] = u;                 // Store previous vertex
                }
            }
        }
    }

    cout << "\nShortest Distances:\n"; // Display heading

    // Display distance and path of every vertex
    for (int i = 0; i < 8; i++)
    {
        cout << "A to " << char('A' + i); // Display destination

        cout << " = " << dist[i];        // Display shortest distance

        cout << " | Path: ";             // Display path heading

        int path[8];                     // Temporary array for path
        int size = 0;                    // Initially path is empty

        int temp = i;                    // Start from destination

        // Move backwards using parent array
        while (temp != -1)
        {
            path[size] = temp;            // Store current vertex
            size++;                       // Increase path size
            temp = parent[temp];          // Move to previous vertex
        }

        // Print path in correct order
        for (int j = size - 1; j >= 0; j--)
        {
            cout << char('A' + path[j]); // Display vertex name

            if (j != 0)                 // If not the last vertex
                cout << " -> ";         // Print arrow
        }

        cout << endl;                   // Move to next line
    }
}

int main()
{
    // Add weighted undirected edges

    adj[0][1] = adj[1][0] = 1;  // A-B weight 1
    adj[0][3] = adj[3][0] = 3;  // A-D weight 3
    adj[0][2] = adj[2][0] = 2;  // A-C weight 2

    adj[1][3] = adj[3][1] = 5;  // B-D weight 5
    adj[1][7] = adj[7][1] = 12; // B-H weight 12

    adj[2][3] = adj[3][2] = 2;  // C-D weight 2
    adj[2][4] = adj[4][2] = 4;  // C-E weight 4

    adj[3][4] = adj[4][3] = 1;  // D-E weight 1
    adj[3][5] = adj[5][3] = 1;  // D-F weight 1

    adj[4][6] = adj[6][4] = 6;  // E-G weight 6
    adj[6][7] = adj[7][6] = 2;  // G-H weight 2

    dijkstra(0);                 // Start Dijkstra from A

    return 0;                    // End program
}