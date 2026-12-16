#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    int data;
    Node* next;
};

Node* hashTable[SIZE] = {NULL};

// Hash function
int hashFunction(int key) {
    return key % SIZE;
}

// Insert value
void insert(int value) {

    int index = hashFunction(value);

    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = hashTable[index];

    hashTable[index] = newNode;
}

// Delete value using chaining
void deleteValue(int value) {

    int index = hashFunction(value);

    Node* current = hashTable[index];
    Node* previous = NULL;

    while (current != NULL) {

        if (current->data == value) {

            if (previous == NULL) {
                hashTable[index] = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;

            cout << "Value deleted successfully!\n";
            return;
        }

        previous = current;
        current = current->next;
    }

    cout << "Value not found!\n";
}

// Display hash table
void display() {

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

int main() {

    insert(10);
    insert(20);
    insert(15);
    insert(25);
    insert(30);

    cout << "Before Deletion:\n";
    display();

    deleteValue(20);

    cout << "\nAfter Deletion:\n";
    display();

    return 0;
}