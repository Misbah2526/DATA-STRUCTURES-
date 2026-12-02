#include <iostream>
#include <string>
using namespace std;

const int SIZE = 50;

// Structure of Patient
struct Patient
{
    int id;
    string name;
    string condition;
    int priority;
};

// Priority Queue using Max Heap
class PriorityQueue
{
    Patient heap[SIZE];
    int size;

public:

    PriorityQueue()
    {
        size = 0;
    }

    // Function to insert patient
    void insert(Patient p)
    {
        if (size == SIZE)
        {
            cout << "Queue is Full!" << endl;
            return;
        }

        int i = size;
        heap[i] = p;
        size++;

        // Move patient upward
        while (i > 0 && heap[(i - 1) / 2].priority
                         < heap[i].priority)
        {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }

        cout << "Patient Registered Successfully!" << endl;
    }

    // Function to delete highest priority patient
    void deletePatient()
    {
        if (size == 0)
        {
            cout << "No patients in queue!" << endl;
            return;
        }

        cout << "\nPatient Being Treated: "
             << heap[0].name << endl;

        cout << "Condition: "
             << heap[0].condition << endl;

        // Replace root with last element
        heap[0] = heap[size - 1];
        size--;

        // Heapify downward
        int i = 0;

        while (true)
        {
            int largest = i;
            int left = (2 * i) + 1;
            int right = (2 * i) + 2;

            if (left < size &&
                heap[left].priority > heap[largest].priority)
            {
                largest = left;
            }

            if (right < size &&
                heap[right].priority > heap[largest].priority)
            {
                largest = right;
            }

            if (largest == i)
                break;

            swap(heap[i], heap[largest]);
            i = largest;
        }
    }

    // Display all patients
    void display()
    {
        if (size == 0)
        {
            cout << "Queue is Empty!" << endl;
            return;
        }

        cout << "\nRegistered Patients:\n";

        for (int i = 0; i < size; i++)
        {
            cout << "\nID: " << heap[i].id;
            cout << "\nName: " << heap[i].name;
            cout << "\nCondition: " << heap[i].condition;
            cout << "\nPriority: " << heap[i].priority;
            cout << endl;
        }
    }
};

// Main Function
int main()
{
    PriorityQueue pq;
    Patient p;
    int choice;

    do
    {
        cout << "\n===== HOSPITAL REGISTRATION SYSTEM =====";
        cout << "\n1. Register Patient";
        cout << "\n2. Treat Highest Priority Patient";
        cout << "\n3. Display Patients";
        cout << "\n4. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Patient ID: ";
                cin >> p.id;

                cout << "Enter Patient Name: ";
                cin >> p.name;

                cout << "Enter Condition: ";
                cin >> p.condition;

                cout << "Enter Priority (1-5): ";
                cin >> p.priority;

                if (p.priority < 1 || p.priority > 5)
                {
                    cout << "Invalid Priority!" << endl;
                    break;
                }

                pq.insert(p);
                break;

            case 2:
                pq.deletePatient();
                break;

            case 3:
                pq.display();
                break;

            case 4:
                cout << "Exiting System...";
                break;

            default:
                cout << "Invalid Choice!";
        }

    } while (choice != 4);

    return 0;
}