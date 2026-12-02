#include <iostream>
using namespace std;

const int V = 5;

int graph[V][V] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 1},
    {1, 0, 0, 0, 1},
    {0, 1, 0, 0, 0},
    {0, 1, 1, 0, 0}
};

bool visited[V] = {false};

void DFS(int vertex)
{
    visited[vertex] = true;

    cout << vertex << " ";

    for (int i = 0; i < V; i++)
    {
        if (graph[vertex][i] == 1 && visited[i] == false)
        {
            DFS(i);
        }
    }
}

int main()
{
    DFS(0);

    return 0;
}