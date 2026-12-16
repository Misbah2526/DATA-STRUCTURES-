#include <iostream>
using namespace std;

const int SIZE = 10;

// Node structure
struct Node {
    int data;
    Node* next;
};

// Hash table
Node* hashTable[SIZE] = {NULL};

// Hash function
int hashFunction(int value) {
    return value % SIZE;
}

// Insert function
void insert(int value) {

    int index = hashFunction(value);

    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = hashTable[index];

    hashTable[index] = newNode;

    cout << value << " inserted successfully.\n";
}

// Search function
void searchValue(int value) {

    int index = hashFunction(value);

    Node* temp = hashTable[index];

    while (temp != NULL) {

        if (temp->data == value) {

            cout << "Value found at index "
                 << index << endl;

            return;
        }

        temp = temp->next;
    }

    cout << "Value not found!\n";
}

// Display function
void display() {

    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++) {

        cout << i << " : ";

        Node* temp = hashTable[i];

        while (temp != NULL) {

            cout << temp->data << " -> ";

            temp = temp->next;
        }

        cout << "NULL\n";
    }
}

// Main function
int main() {

    // Insert values
    insert(10);
    insert(20);
    insert(15);
    insert(25);
    insert(30);

    // Display hash table
    display();

    // Search a value
    int value;

    cout << "\nEnter value to search: ";
    cin >> value;

    searchValue(value);

    return 0;
}