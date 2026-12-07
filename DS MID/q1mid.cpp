#include <iostream>
using namespace std;

class Stack {
    int arr[100];      // fixed-size array to hold stack elements
    int topIndex;      // index of the current top element

public:
    Stack() {          // constructor
        topIndex = -1; // -1 means empty stack
    }

    bool isEmpty() {   // stack empty check
        return topIndex == -1;
    }

    bool isFull() {    // stack full check
        return topIndex == 99;
    }

    void push(int x) { // add element at top
        if (isFull()) { // guard against overflow
            cout << "Stack Overflow\n";
            return;
        }
        arr[++topIndex] = x; // move top up, then store
    }

    int pop() {        // remove and return top
        if (isEmpty()) { // guard against underflow
            cout << "Stack Underflow\n";
            return -1;
        }
        return arr[topIndex--]; // return top, then move top down
    }

    int top() {        // peek at top without removing
        if (isEmpty()) return -1;
        return arr[topIndex];
    }

    int size() {       // number of elements (useful for printing)
        return topIndex + 1;
    }

    // Helper to print stack contents from bottom -> top
    void print(string name) {
        cout << name << " (bottom->top): [ ";
        for (int i = 0; i <= topIndex; i++)
            cout << arr[i] << " ";
        cout << "]\n";
    }
};

// -------- Queue built from exactly TWO stacks --------
class MyQueue {
    Stack s1, s2;      // s1 = enqueue stack, s2 = dequeue stack

public:
    void enqueue(int x) {
        s1.push(x);    // always push new items onto s1
    }

    int dequeue() {
        if (isEmpty()) {           // both stacks empty ? queue empty
            cout << "Queue is empty\n";
            return -1;
        }
        if (s2.isEmpty()) {        // only refill s2 when it is empty
            while (!s1.isEmpty())  // move all from s1 to s2 (reverses order)
                s2.push(s1.pop());
        }
        return s2.pop();           // s2 top is now the oldest element (FIFO)
    }

    int front() {
        if (isEmpty()) return -1;
        if (s2.isEmpty()) {        // ensure s2 has the front element
            while (!s1.isEmpty())
                s2.push(s1.pop());
        }
        return s2.top();           // peek without removing
    }

    bool isEmpty() {
        return s1.isEmpty() && s2.isEmpty(); // queue empty only if both empty
    }

    // Print both stacks after every operation for the trace
    void show(string op) {
        cout << "After " << op << ":\n";
        s1.print("  s1");
        s2.print("  s2");
        cout << "--------------------------\n";
    }
};

int main() {
    MyQueue q;

    q.enqueue(15); q.show("enqueue(15)");
    q.enqueue(25); q.show("enqueue(25)");
    q.enqueue(35); q.show("enqueue(35)");

    cout << "dequeue() returned: " << q.dequeue() << "\n";
    q.show("dequeue()");

    q.enqueue(45); q.show("enqueue(45)");

    cout << "front() returned: " << q.front() << "\n";
    q.show("front()");

    cout << "dequeue() returned: " << q.dequeue() << "\n";
    q.show("dequeue()");

    return 0;
}
