#include <iostream>
using namespace std;

// Singly linked list node
struct Node {
    int data;       // stored value
    Node* next;     // pointer to next node
};

// Insert at end (build list in order)
Node* insertEnd(Node* head, int value) {
    Node* newNode = new Node;      // allocate new node
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL)              // empty list ? new node is head
        return newNode;

    Node* temp = head;             // walk to last node
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;          // attach at end
    return head;
}

// Display list (stops safely even if cycle exists: use counter limit)
void display(Node* head, int limit = 20) {
    Node* temp = head;
    int count = 0;
    while (temp != NULL && count < limit) {
        cout << temp->data;
        if (temp->next != NULL && count < limit - 1) cout << " -> ";
        temp = temp->next;
        count++;
    }
    cout << (temp == NULL ? " -> NULL" : " -> ... (cycle)") << "\n";
}

// -------- Part A: Find middle using slow/fast pointers --------
// Returns the SECOND middle node for even-length lists.
Node* findMiddle(Node* head) {
    if (head == NULL) return NULL;

    Node* slow = head;   // moves 1 step per iteration
    Node* fast = head;   // moves 2 steps per iteration

    // Continue while fast and the node after fast exist.
    // Using fast->next->next != NULL makes slow land on the
    // SECOND middle node for even lengths.
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;            // slow moves one
        fast = fast->next->next;      // fast moves two
        cout << "  loop: slow=" << slow->data;
        if (fast) cout << ", fast=" << fast->data;
        else      cout << ", fast=NULL";
        cout << "\n";
    }
    return slow;   // slow is the middle (2nd middle for even n)
}

// -------- Part B: Cycle detection (Floyd's algorithm) --------
bool hasCycle(Node* head) {
    Node* slow = head;   // tortoise
    Node* fast = head;   // hare

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;            // 1 step
        fast = fast->next->next;      // 2 steps
        if (slow == fast)             // pointers met ? cycle
            return true;
    }
    return false;                     // fast reached NULL ? no cycle
}

int main() {
    // ---- Part A demonstration ----
    cout << "=== Part A: Middle node ===\n";
    Node* head = NULL;
    int vals[] = {10, 20, 30, 40, 50, 60, 70};
    for (int i = 0; i < 7; i++)
        head = insertEnd(head, vals[i]);

    cout << "List: "; display(head);
    cout << "Trace of loop iterations:\n";
    Node* mid = findMiddle(head);
    cout << "Middle node = " << mid->data << "\n\n";

    // Even-length example to show 2nd middle choice
    Node* head2 = NULL;
    int vals2[] = {10, 20, 30, 40, 50, 60};
    for (int i = 0; i < 6; i++)
        head2 = insertEnd(head2, vals2[i]);
    cout << "Even list: "; display(head2);
    mid = findMiddle(head2);
    cout << "Middle (2nd middle rule) = " << mid->data << "\n\n";

    // ---- Part B demonstration ----
    cout << "=== Part B: Cycle detection ===\n";

    // Normal list
    cout << "Normal list cycle? "
         << (hasCycle(head) ? "YES" : "NO") << "\n";

    // Create a cycle: last node (70) points back to node (30)
    Node* temp = head;
    Node* target = NULL;
    while (temp->next != NULL) {
        if (temp->data == 30) target = temp;   // remember node 30
        temp = temp->next;
    }
    temp->next = target;                       // 70 -> 30 creates cycle

    cout << "Cyclic list cycle? "
         << (hasCycle(head) ? "YES" : "NO") << "\n";

    return 0;
}