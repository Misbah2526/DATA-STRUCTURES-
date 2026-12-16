#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

void selectionSortLinkedList(Node* head) {
    Node* current = head;

    while (current != nullptr) {
        Node* minNode = current;
        Node* temp = current->next;

        // Find the minimum element in the remaining unsorted list
        while (temp != nullptr) {
            if (temp->data < minNode->data) {
                minNode = temp;
            }
            temp = temp->next;
        }

        // Swap data
        if (minNode != current) {
            swap(current->data, minNode->data);
        }

        current = current->next;
    }
}

void printList(Node* head) {
    while (head) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL\n";
}

int main() {
    Node* head = new Node(10);
    head->next = new Node(2);
    head->next->next = new Node(7);
    head->next->next->next = new Node(4);

    selectionSortLinkedList(head);
    cout << "Sorted Linked List: ";
    printList(head);

    return 0;
}