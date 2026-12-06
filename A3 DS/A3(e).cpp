#include <iostream>       // For input and output
#include <vector>         // For using vector
#include <string>         // For using string
#include <utility>        // For using swap
using namespace std;      // To avoid writing std::

struct Plane              // Structure to store airplane information
{
    string name;           // Stores plane name
    int fuel;              // Stores remaining fuel
    int time;              // Stores time to reach airport
    int passengers;        // Stores number of passengers
};

class MinHeap              // Class for implementing Min Heap
{
    vector<Plane> heap;    // Vector to store planes in heap
    int priority;          // Stores which priority is selected

public:

    MinHeap(int p)         // Constructor
    {
        priority = p;      // Set priority value
    }

    // Function to compare priority of two planes
    bool swapPriority(Plane a, Plane b)
    {
        if (priority == 1) // If fuel priority is selected
            return a.fuel < b.fuel; // Less fuel gets higher priority

        else if (priority == 2) // If time priority is selected
            return a.time < b.time; // Less arrival time gets priority

        else                    // If passenger priority is selected
            return a.passengers < b.passengers; // Fewer passengers get priority
    }

    // Function to insert a plane into Min Heap
    void insert(Plane p)
    {
        heap.push_back(p);       // Insert plane at the end

        int i = heap.size() - 1; // Get index of newly inserted plane

        // Move plane upward until Min Heap property is satisfied
        while (i > 0)
        {
            int parent = (i - 1) / 2; // Calculate parent index

            // Check if child has higher priority than parent
            if (swapPriority(heap[i], heap[parent]))
            {
                swap(heap[i], heap[parent]); // Swap child and parent
                i = parent;                  // Move to parent's position
            }
            else
            {
                break;                       // Stop if heap property is satisfied
            }
        }
    }

    // Function to remove highest-priority plane
    Plane deleteMin()
    {
        Plane minPlane = heap[0]; // Store root (minimum priority plane)

        heap[0] = heap.back();    // Move last plane to root

        heap.pop_back();          // Remove last element

        int i = 0;                // Start heapify from root
        int size = heap.size();   // Get current heap size

        // Move root downward to restore Min Heap
        while (true)
        {
            int left = 2 * i + 1;  // Calculate left child index
            int right = 2 * i + 2; // Calculate right child index

            int smallest = i;     // Assume current node is smallest

            // Check whether left child has higher priority
            if (left < size &&
                swapPriority(heap[left], heap[smallest]))
            {
                smallest = left;  // Update smallest index
            }

            // Check whether right child has higher priority
            if (right < size &&
                swapPriority(heap[right], heap[smallest]))
            {
                smallest = right; // Update smallest index
            }

            // If child has higher priority, perform swapping
            if (smallest != i)
            {
                swap(heap[i], heap[smallest]); // Swap parent and child
                i = smallest;                  // Move to child's position
            }
            else
            {
                break;                         // Stop if heap is correct
            }
        }

        return minPlane;       // Return removed highest-priority plane
    }

    // Function to display heap in tree format
    void displayHeap()
    {
        cout << "\nMin Heap (Tree Format):\n"; // Display heading

        int level = 0;       // Start from level zero
        int index = 0;       // Start from first element
        int size = heap.size(); // Get total number of planes

        // Continue until all heap elements are displayed
        while (index < size)
        {
            int nodes = 1;   // First level contains one node

            // Calculate number of nodes at current level
            for (int i = 0; i < level; i++)
            {
                nodes *= 2;  // Each level can have double nodes
            }

            cout << "Level " << level << ": "; // Display level number

            // Display all nodes at current level
            for (int i = 0; i < nodes && index < size; i++)
            {
                cout << heap[index].name << " "; // Display plane name

                index++;      // Move to next heap element
            }

            cout << endl;     // Move to next level
            level++;          // Increase level number
        }
    }

    // Function to display landing order
    void landingOrder()
    {
        cout << "\nLanding Order:\n"; // Display heading

        // Continue until all planes are removed
        while (!heap.empty())
        {
            Plane p = deleteMin(); // Remove highest-priority plane

            // Display removed plane details
            cout << p.name
                 << " | Fuel: " << p.fuel
                 << " | Time: " << p.time
                 << " | Passengers: " << p.passengers
                 << endl;
        }
    }
};

int main()
{
    int n;                         // Variable for number of airplanes

    cout << "Enter number of airplanes: ";
    cin >> n;                      // Take number of planes from user

    vector<Plane> planes(n);       // Create vector for plane information

    // Take information of all airplanes
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter details of Plane " << i + 1 << endl;

        cout << "Plane Name: ";
        cin >> planes[i].name;     // Input plane name

        cout << "Remaining Fuel: ";
        cin >> planes[i].fuel;     // Input remaining fuel

        cout << "Time to Reach Airport: ";
        cin >> planes[i].time;     // Input arrival time

        cout << "Number of Passengers: ";
        cin >> planes[i].passengers; // Input passengers
    }

    // FIRST PRIORITY: FUEL
    cout << "\n===== FUEL PRIORITY =====\n";

    MinHeap fuelHeap(1);           // Create heap with fuel priority

    // Insert all planes into fuel heap
    for (int i = 0; i < n; i++)
    {
        fuelHeap.insert(planes[i]); // Insert plane
    }

    fuelHeap.displayHeap();        // Display fuel priority heap
    fuelHeap.landingOrder();       // Display fuel landing order

    // SECOND PRIORITY: TIME
    cout << "\n===== TIME PRIORITY =====\n";

    MinHeap timeHeap(2);           // Create heap with time priority

    // Insert all planes into time heap
    for (int i = 0; i < n; i++)
    {
        timeHeap.insert(planes[i]); // Insert plane
    }

    timeHeap.displayHeap();        // Display time priority heap
    timeHeap.landingOrder();       // Display time landing order

    // THIRD PRIORITY: PASSENGERS
    cout << "\n===== PASSENGER PRIORITY =====\n";

    MinHeap passengerHeap(3);      // Create heap with passenger priority

    // Insert all planes into passenger heap
    for (int i = 0; i < n; i++)
    {
        passengerHeap.insert(planes[i]); // Insert plane
    }

    passengerHeap.displayHeap();   // Display passenger priority heap
    passengerHeap.landingOrder();  // Display passenger landing order

    return 0;                      // End program
}