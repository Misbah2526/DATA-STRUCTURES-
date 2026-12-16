#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

Node* insertionSortLinkedList(Node* head) {
    if (!head || !head->next) return head;

    Node* sorted = nullptr; // Head of sorted list
    Node* current = head;

    while (current != nullptr) {
        Node* next = current->next;

        // Insert current into sorted list
        if (sorted == nullptr || sorted->data >= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;
    }
    return sorted;
}

void printList(Node* head) {
    while (head) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL\n";
}

int main() {
    Node* head = new Node(12);
    head->next = new Node(11);
    head->next->next = new Node(13);
    head->next->next->next = new Node(5);
    head->next->next->next->next = new Node(6);

    head = insertionSortLinkedList(head);
    cout << "Sorted Linked List: ";
    printList(head);

    return 0;
}