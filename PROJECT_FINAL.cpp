#include <iostream>     // gives us cin (input) and cout (output)
#include <string>       // gives us the string type for names and messages
#include <fstream>      // gives us ifstream and ofstream for file handling
#include <algorithm>    // gives us swap() for heap operations
using namespace std;    // lets us write standard library names without std::

const int N = 5;        // number of areas (vertices) in the city graph
const int INF = 9999;   // large value representing unreachable distance (infinity)

// ================= GRAPH =================

string area[N] = {      // array of area names indexed from 0 to N - 1
    "G-8", "H-8", "F-8", "I-8", "Blue Area"   // five areas in the city map
};                      // end of area names array

int road[N][N] = {      // 5x5 adjacency matrix of road distances in km (0 = no road)
    {0, 3, 0, 6, 5},    // roads from G-8 (0) to G-8, H-8, F-8, I-8, Blue Area
    {3, 0, 0, 3, 6},    // roads from H-8 (1) to G-8, H-8, F-8, I-8, Blue Area
    {0, 0, 0, 0, 4},    // roads from F-8 (2) to G-8, H-8, F-8, I-8, Blue Area
    {6, 3, 0, 0, 0},    // roads from I-8 (3) to G-8, H-8, F-8, I-8, Blue Area
    {5, 6, 4, 0, 0}     // roads from Blue Area (4) to G-8, H-8, F-8, I-8, Blue Area
};                      // end of road adjacency matrix

int hospitalArea = 0;   // index of the hospital area (0 = G-8)

// ================= DIJKSTRA =================

void dijkstra(int src, int dist[], int parent[]) {   // computes shortest paths from src

    bool visited[N];    // tracks whether each area's shortest distance is finalized

    for (int i = 0; i < N; i++) {   // initialize distance, parent, and visited arrays
        dist[i] = INF;              // set initial distance to infinity
        parent[i] = -1;             // set initial predecessor to -1 (none)
        visited[i] = false;         // mark area as unvisited initially
    }                               // end of initialization loop

    dist[src] = 0;      // distance from source area to itself is 0

    for (int k = 0; k < N; k++) {   // repeat up to N times to finalize all areas

        int u = -1;     // stores the unvisited area with minimum distance (-1 = none)

        for (int i = 0; i < N; i++) {   // scan all areas to find closest unvisited area

            if (!visited[i] &&          // area i has not been visited yet
                (u == -1 || dist[i] < dist[u])) {   // first candidate or closer than u

                u = i;                  // update closest unvisited area
            }                           // end of candidate check
        }                               // end of minimum-distance scan

        if (u == -1 || dist[u] == INF)  // stop if no reachable unvisited area remains
            break;                      // exit outer loop early

        visited[u] = true;              // mark area u as visited (distance finalized)

        for (int v = 0; v < N; v++) {   // check all neighbors/areas v reachable from u

            if (road[u][v] != 0 &&              // direct road exists between u and v
                dist[u] + road[u][v] < dist[v]) {   // shorter path found through u

                dist[v] = dist[u] + road[u][v]; // update shortest distance to v
                parent[v] = u;                  // record u as previous area on path to v
            }                                   // end of relaxation check
        }                                       // end of neighbor relaxation loop
    }                                           // end of main Dijkstra loop
}                                               // end of dijkstra

void printPath(int parent[], int v) {   // recursively prints shortest route to area v

    if (parent[v] != -1) {              // if v has a predecessor on the path
        printPath(parent, parent[v]);   // print path up to parent[v] first
        cout << " -> ";                 // print arrow separator between areas
    }                                   // end of predecessor check

    cout << area[v];                    // print current area name
}                                       // end of printPath

// ================= LINKED LIST =================

struct Ambulance {      // node representing an ambulance in linked list or queue

    int id;             // unique ambulance identifier (1, 2, 3)
    int location;       // current area index of the ambulance
    Ambulance* next;    // pointer to next ambulance in the singly linked list
};                      // end of Ambulance struct

Ambulance* freeList = NULL;     // head pointer of free ambulances linked list (NULL = empty)

void addAmbulance(Ambulance* a) {   // inserts a free ambulance at the head of freeList

    a->next = freeList;             // point new node's next to current head
    freeList = a;                   // update head to point to new node
}                                   // end of addAmbulance

Ambulance* removeNearest(int dist[]) {  // removes and returns closest free ambulance using dist[]

    if (freeList == NULL)               // if no free ambulances exist
        return NULL;                    // return NULL

    Ambulance* best = freeList;         // tracks closest ambulance found so far
    Ambulance* bestPrev = NULL;         // tracks node immediately before best
    Ambulance* prev = NULL;             // tracks node immediately before current p

    for (Ambulance* p = freeList;       // start traversal at head of freeList
         p != NULL;                     // continue until end of list
         prev = p, p = p->next) {       // advance prev and p to next node

        if (dist[p->location] <         // compare distance from p's location
            dist[best->location]) {     // with current best ambulance's location

            best = p;                   // update best ambulance pointer
            bestPrev = prev;            // update predecessor of best ambulance
        }                               // end of distance comparison
    }                                   // end of list traversal

    if (bestPrev == NULL)               // if best is the first node in freeList
        freeList = best->next;          // move freeList head to next node

    else                                // if best is after the first node
        bestPrev->next = best->next;    // unlink best by bypassing it

    return best;                        // return the removed nearest ambulance
}                                       // end of removeNearest

// ================= STACK =================

string historyStack[100];   // array storing up to 100 history log entries
int top = -1;               // index of top element in historyStack (-1 = empty)

// ================= FILE HANDLING: HISTORY =================

void saveHistoryFile() {    // writes all history stack entries to history.txt

    ofstream fout("history.txt");   // open history.txt for writing (overwrites existing file)

    if (!fout) {                    // check if file failed to open
        cout << "History file error!\n";    // print error message
        return;                     // exit function without writing
    }                               // end of file open check

    for (int i = 0; i <= top; i++) {    // iterate from bottom (oldest) to top (newest)
        fout << historyStack[i] << endl;    // write each history line to file
    }                                       // end of history write loop

    fout.close();                   // close the output file stream
}                                   // end of saveHistoryFile

void loadHistoryFile() {    // loads saved history entries from history.txt into stack

    ifstream fin("history.txt");    // open history.txt for reading

    if (!fin)                       // if file does not exist or cannot be opened
        return;                     // return without modifying stack

    string line;                    // holds each line read from file

    while (getline(fin, line)) {    // read file line by line until EOF

        if (top < 99)               // ensure stack capacity (100 items) is not exceeded
            historyStack[++top] = line;     // push line onto historyStack
    }                               // end of line reading loop

    fin.close();                    // close the input file stream
}                                   // end of loadHistoryFile

void push(string s) {       // pushes a new action onto historyStack and saves file

    if (top < 99) {         // check if stack has space

        historyStack[++top] = s;    // increment top and store message

        saveHistoryFile();          // persist updated history to history.txt
    }                               // end of capacity check
}                                   // end of push

void showHistory() {        // prints history entries from newest to oldest (LIFO)

    cout << "\n--- History (Latest First) ---\n";   // print section header

    if (top == -1)          // check if stack is empty
        cout << "Empty\n";  // inform user there is no history

    for (int i = top; i >= 0; i--) {    // iterate backwards from top to index 0
        cout << historyStack[i] << endl;    // print each history entry
    }                                       // end of reverse print loop
}                                           // end of showHistory

// ================= CIRCULAR QUEUE =================

Ambulance* dutyQueue[10];   // circular array storing pointers to on-duty ambulances (max 10)

int front = 0;              // index of front (oldest) element in dutyQueue
int rear = -1;              // index of rear (newest) element in dutyQueue

// FIXED: count renamed to queueCount
int queueCount = 0;         // number of ambulances currently in dutyQueue

void enqueue(Ambulance* a) {    // adds an ambulance to the rear of dutyQueue

    if (queueCount == 10) {     // check if circular queue is full

        cout << "Duty queue is full!\n";    // print full warning
        return;                 // do not enqueue when full
    }                           // end of full check

    rear = (rear + 1) % 10;     // advance rear circularly modulo 10

    dutyQueue[rear] = a;        // store ambulance pointer at rear index

    queueCount++;               // increment count of ambulances on duty
}                               // end of enqueue

Ambulance* dequeue() {      // removes and returns ambulance at front of dutyQueue (FIFO)

    if (queueCount == 0)    // check if dutyQueue is empty
        return NULL;        // return NULL when nothing to dequeue

    Ambulance* a = dutyQueue[front];    // retrieve ambulance at front index

    front = (front + 1) % 10;           // advance front circularly modulo 10

    queueCount--;                       // decrement count of ambulances on duty

    return a;                           // return dequeued ambulance pointer
}                                       // end of dequeue

// ================= MAX HEAP =================

struct Waiting {        // entry in the waiting priority max-heap

    int id;             // patient ID referencing record in BST
    int priority;       // triage priority (3 = Critical, 2 = Serious, 1 = Normal)
};                      // end of Waiting struct

Waiting heap[100];      // array backing the max-heap (capacity 100)

int heapSize = 0;       // current number of waiting patients in heap

void heapInsert(int id, int priority) {     // inserts a patient ID & priority into max-heap

    if (heapSize == 100)                    // if heap is at maximum capacity
        return;                             // ignore insertion

    int i = heapSize++;                     // place at next free index and increment heapSize

    heap[i].id = id;                        // store patient ID at index i
    heap[i].priority = priority;            // store priority at index i

    while (i > 0 &&                         // while not at root node
           heap[(i - 1) / 2].priority <     // and parent has lower priority
           heap[i].priority) {              // than current node

        swap(heap[i], heap[(i - 1) / 2]);   // swap current node with its parent (shift-up)

        i = (i - 1) / 2;                    // move index up to parent's position
    }                                       // end of shift-up loop
}                                           // end of heapInsert

Waiting heapRemove() {      // removes and returns highest-priority waiting entry (root)

    Waiting topItem = heap[0];              // save highest-priority item at root

    heap[0] = heap[--heapSize];             // move last element to root and shrink heapSize

    int i = 0;                              // start shift-down from root index 0

    while (true) {                          // restore max-heap property downward

        int l = 2 * i + 1;                  // index of left child
        int r = 2 * i + 2;                  // index of right child
        int big = i;                        // index of largest priority among i, l, r

        if (l < heapSize &&                 // left child exists within heap bounds
            heap[l].priority > heap[big].priority) {    // left child has higher priority

            big = l;                        // mark left child as largest so far
        }                                   // end of left child check

        if (r < heapSize &&                 // right child exists within heap bounds
            heap[r].priority > heap[big].priority) {    // right child has higher priority

            big = r;                        // mark right child as largest so far
        }                                   // end of right child check

        if (big == i)                       // if current node already has highest priority
            break;                          // heap property restored; stop shifting down

        swap(heap[i], heap[big]);           // swap node i with its higher-priority child

        i = big;                            // continue shifting down from big index
    }                                       // end of shift-down loop

    return topItem;                         // return the removed top-priority entry
}                                           // end of heapRemove

// ================= BST =================

struct Patient {        // node in the Binary Search Tree storing patient details

    int id;             // unique patient ID (BST search key)
    string name;        // patient's name
    int location;       // area index where patient is located
    int priority;       // priority level (3 = Critical, 2 = Serious, 1 = Normal)
    string status;      // current status ("Waiting" or "On the way")

    Patient* left;      // pointer to left child (smaller IDs)
    Patient* right;     // pointer to right child (larger or equal IDs)
};                      // end of Patient struct

Patient* root = NULL;   // root pointer of the patient BST (NULL = empty tree)

void bstInsert(Patient* p) {    // inserts a Patient node into the BST ordered by id

    if (root == NULL) {         // if BST is currently empty
        root = p;               // make p the root node
        return;                 // insertion complete
    }                           // end of empty root check

    Patient* cur = root;        // start traversal at root

    while (true) {              // walk down tree until insertion spot is found

        if (p->id < cur->id) {  // new ID is smaller than current node's ID

            if (cur->left == NULL) {    // if left child slot is empty
                cur->left = p;          // insert p as left child
                return;                 // insertion complete
            }                           // end of left slot check

            cur = cur->left;            // move down to left child
        }                               // end of left branch

        else {                          // new ID is greater than or equal to current ID

            if (cur->right == NULL) {   // if right child slot is empty
                cur->right = p;         // insert p as right child
                return;                 // insertion complete
            }                           // end of right slot check

            cur = cur->right;           // move down to right child
        }                               // end of right branch
    }                                   // end of traversal loop
}                                       // end of bstInsert

Patient* bstSearch(int id) {    // searches BST for patient with given id

    Patient* cur = root;        // begin search at root node

    while (cur != NULL && cur->id != id) {  // loop until match found or leaf reached

        if (id < cur->id)       // target ID is smaller than current node's ID
            cur = cur->left;    // search left subtree

        else                    // target ID is larger than current node's ID
            cur = cur->right;   // search right subtree
    }                           // end of search loop

    return cur;                 // return matching Patient pointer or NULL if not found
}                               // end of bstSearch

string level(int p) {   // converts numeric priority into human-readable severity label

    if (p == 3)         // priority 3 corresponds to Critical
        return "Critical";  // return "Critical"

    if (p == 2)         // priority 2 corresponds to Serious
        return "Serious";   // return "Serious"

    return "Normal";    // default / priority 1 corresponds to Normal
}                       // end of level

void inorder(Patient* p) {  // prints all patients sorted by ID using in-order traversal

    if (p == NULL)          // base case for null node
        return;             // nothing to print

    inorder(p->left);       // recursively visit left subtree (smaller IDs)

    cout << p->id << "  "               // print patient ID
         << p->name << "  ("            // print patient name
         << area[p->location] << ", "   // print patient area name
         << level(p->priority) << ")  " // print patient severity level
         << p->status << endl;          // print patient current status

    inorder(p->right);      // recursively visit right subtree (larger IDs)
}                           // end of inorder

// ================= FILE HANDLING: PATIENTS =================

int nextId = 101;       // next patient ID to assign (starts at 101)

void savePatients(Patient* p, ofstream& fout) { // recursively saves BST nodes in-order

    if (p == NULL)          // base case for null node
        return;             // nothing to write

    savePatients(p->left, fout);    // write left subtree records first

    fout << p->id << " "            // write patient ID
         << p->name << " "          // write patient name
         << p->location << " "      // write area index
         << p->priority << " ";     // write priority integer

    if (p->status == "Waiting")     // check if patient is still waiting
        fout << "Waiting";          // write "Waiting" token

    else                            // otherwise patient has been dispatched
        fout << "On_the_way";       // write underscore-joined status token

    fout << endl;                   // end current patient line

    savePatients(p->right, fout);   // write right subtree records next
}                                   // end of savePatients

void savePatientFile() {    // writes all patient records from BST to patients.txt

    ofstream fout("patients.txt");  // open patients.txt for writing (overwrites file)

    if (!fout) {                    // check if file failed to open
        cout << "Patient file error!\n";    // report file open failure
        return;                     // abort saving
    }                               // end of file check

    savePatients(root, fout);       // serialize BST starting at root

    fout.close();                   // close patients.txt stream
}                                   // end of savePatientFile

void loadPatients() {       // loads patient records from patients.txt into BST & heap

    ifstream fin("patients.txt");   // open patients.txt for reading

    if (!fin)                       // if file does not exist or cannot be opened
        return;                     // nothing to load

    int id, loc, pr;                // variables for parsed numeric fields
    string name, status;            // variables for parsed name and status tokens

    while (fin >> id >> name >> loc >> pr >> status) {  // read each patient record

        if (loc < 0 || loc >= N ||  // validate area index is within [0, N-1]
            pr < 1 || pr > 3) {     // validate priority is within [1, 3]

            continue;               // skip invalid record and read next line
        }                           // end of validation check

        Patient* p = new Patient;   // allocate new Patient node dynamically

        p->id = id;                 // assign loaded ID
        p->name = name;             // assign loaded name
        p->location = loc;          // assign loaded area index
        p->priority = pr;           // assign loaded priority

        if (status == "Waiting")    // check if saved status was "Waiting"
            p->status = "Waiting";  // set status to "Waiting"

        else                        // otherwise treat as dispatched/on the way
            p->status = "On the way";   // set status with spaces for display

        p->left = NULL;             // initialize left child pointer to NULL
        p->right = NULL;            // initialize right child pointer to NULL

        bstInsert(p);               // insert patient node into BST

        if (p->status == "Waiting") {   // if patient is still waiting for dispatch
            heapInsert(p->id, p->priority); // re-add patient to waiting max-heap
        }                               // end of waiting heap check

        if (id >= nextId)           // ensure nextId stays ahead of largest loaded ID
            nextId = id + 1;        // advance nextId to id + 1
    }                               // end of file record loop

    fin.close();                    // close patients.txt stream
}                                   // end of loadPatients

// ================= REGISTER PATIENT =================

void registerPatient(string name, int loc, int pr) {    // registers a new patient

    if (loc < 0 || loc >= N ||      // check if area index is out of bounds
        pr < 1 || pr > 3) {         // check if priority is out of [1..3]

        cout << "Invalid location or priority!\n";    // print validation error
        return;                     // cancel registration
    }                               // end of input check

    Patient* p = new Patient;       // allocate new Patient record

    p->id = nextId++;               // assign current nextId and increment nextId

    p->name = name;                 // set patient name
    p->location = loc;              // set patient area index
    p->priority = pr;               // set patient priority
    p->status = "Waiting";          // set initial status to "Waiting"

    p->left = NULL;                 // initialize left pointer to NULL
    p->right = NULL;                // initialize right pointer to NULL

    bstInsert(p);                   // insert patient into BST

    heapInsert(p->id, pr);          // insert patient ID and priority into max-heap

    push("Registered " + name);     // record registration action in history & file

    cout << name << " registered with ID "  // print registration confirmation
         << p->id << endl;          // print assigned patient ID and newline

    savePatientFile();              // save updated patient records to patients.txt
}                                   // end of registerPatient

// ================= DISPATCH AMBULANCE =================

void dispatch() {           // dispatches nearest free ambulance to top-priority patient

    if (heapSize == 0) {    // check if any waiting patients exist in heap

        cout << "No patient waiting.\n";    // inform user waiting list is empty
        return;             // nothing to dispatch
    }                       // end of empty heap check

    if (freeList == NULL) { // check if any free ambulances are available

        cout << "No ambulance free.\n";     // inform user no ambulance is free
        return;             // cannot dispatch without free ambulance
    }                       // end of free ambulance check

    Waiting w = heapRemove();   // remove and retrieve highest-priority waiting patient

    Patient* p = bstSearch(w.id);   // look up full Patient record in BST by ID

    if (p == NULL)          // safety check if patient record was not found
        return;             // abort dispatch

    int dist[N], parent[N]; // arrays to store Dijkstra shortest distances and parents

    dijkstra(p->location, dist, parent);    // compute shortest paths from patient's area

    Ambulance* a = removeNearest(dist);     // remove nearest free ambulance to patient

    if (a == NULL)          // safety check if no ambulance was returned
        return;             // abort dispatch

    cout << "\nPatient   : "    // print patient label
         << p->name << " ("         // print patient name and opening parenthesis
         << level(p->priority) << ")\n";    // print severity label and closing parenthesis

    cout << "Ambulance : A" << a->id        // print dispatched ambulance ID
         << " from " << area[a->location]   // print ambulance starting area name
         << " (" << dist[a->location]       // print distance from ambulance to patient
         << " km away)\n";                  // print unit and newline

    cout << "To hospital: ";    // print route-to-hospital label

    printPath(parent, hospitalArea);    // print shortest path from patient to hospital

    cout << " (" << dist[hospitalArea]  // print total distance to hospital
         << " km)\n";                   // print unit and newline

    p->status = "On the way";   // update patient status to "On the way"

    a->location = hospitalArea; // set ambulance location to hospital area

    enqueue(a);                 // add ambulance to circular on-duty queue

    push("Ambulance A" + to_string(a->id) + // build dispatch history message with ID
         " sent to " + p->name);        // append target patient name and push/save

    savePatientFile();          // persist updated patient status to patients.txt
}                               // end of dispatch

// ================= AMBULANCE RETURN =================

void ambulanceReturn() {    // returns oldest on-duty ambulance back to free list

    // FIXED: queueCount instead of count

    if (queueCount == 0) {  // check if any ambulance is currently on duty

        cout << "No ambulance on duty.\n";  // print message if duty queue is empty
        return;             // nothing to return
    }                       // end of empty duty queue check

    Ambulance* a = dequeue();   // dequeue first ambulance that was sent out (FIFO)

    addAmbulance(a);            // return ambulance to singly linked freeList

    cout << "Ambulance A" << a->id  // print return confirmation with ambulance ID
         << " is free again.\n";     // finish confirmation message

    push("Ambulance A" +        // start history message for ambulance return
         to_string(a->id) + " returned");   // append ambulance ID and " returned", then push/save
}                               // end of ambulanceReturn

// ================= SHORTEST ROUTE =================

void shortestRoute() {      // computes and prints shortest route between two chosen areas

    int s, d;               // s = source area index, d = destination area index

    for (int i = 0; i < N; i++) {   // display numbered list of all city areas
        cout << i << ". " << area[i] << endl;   // print index and area name
    }                               // end of area listing loop

    cout << "From: ";       // prompt for source area index
    cin >> s;               // read source area index

    cout << "To: ";         // prompt for destination area index
    cin >> d;               // read destination area index

    if (s < 0 || s >= N ||  // validate source area index is within bounds
        d < 0 || d >= N) {  // validate destination area index is within bounds

        cout << "Invalid area!\n";  // print invalid area error
        return;             // exit shortestRoute early
    }                       // end of bounds check

    int dist[N], parent[N]; // arrays to store Dijkstra distances and path parents

    dijkstra(s, dist, parent);  // compute shortest distances and paths from s

    if (dist[d] == INF) {   // check if destination d is unreachable from s

        cout << "No route available.\n";    // print unreachable message
        return;             // exit without printing path
    }                       // end of reachability check

    printPath(parent, d);   // print shortest route from s to d

    cout << " = " << dist[d] << " km\n";    // print total distance in km and newline
}                           // end of shortestRoute

// ================= MAIN PROGRAM =================

int main() {                // program entry point

    // Load previous patient records
    loadPatients();         // restore saved patients and waiting heap from patients.txt

    // Load previous history
    loadHistoryFile();      // restore saved history entries from history.txt

    // Create three ambulances

    int startLoc[3] = {2, 3, 4};    // initial area indices for ambulances A1, A2, A3

    for (int i = 0; i < 3; i++) {   // loop to instantiate 3 Ambulance nodes

        Ambulance* a = new Ambulance;   // allocate new Ambulance node

        a->id = i + 1;              // assign ambulance ID (1, 2, or 3)
        a->location = startLoc[i];  // assign starting area index

        addAmbulance(a);            // insert ambulance into freeList
    }                               // end of ambulance creation loop

    int ch;                 // stores user's menu selection

    do {                    // repeat menu until user selects 0 (Exit)

        cout << "\n===== AMBULANCE DISPATCH =====\n";   // print menu banner

        cout << "1. Register patient\n";    // menu option 1
        cout << "2. Dispatch ambulance\n";  // menu option 2
        cout << "3. Ambulance return\n";    // menu option 3
        cout << "4. Search patient\n";      // menu option 4
        cout << "5. All patients\n";        // menu option 5
        cout << "6. History\n";             // menu option 6
        cout << "7. Shortest route\n";      // menu option 7
        cout << "0. Exit\n";                // menu option 0

        cout << "Choice: "; // prompt for menu choice
        cin >> ch;          // read menu choice from user

        if (ch == 1) {      // handle Register patient option

            string name;    // patient name input
            int loc, pr;    // patient location index and priority input

            cout << "Name: ";   // prompt for patient name
            cin >> name;        // read patient name (single token)

            for (int i = 0; i < N; i++) {   // display available areas with indices
                cout << i << ". " << area[i] << endl;   // print area option
            }                               // end of area list

            cout << "Location: ";   // prompt for area index
            cin >> loc;             // read area index

            cout << "Priority (3=Critical 2=Serious 1=Normal): ";    // prompt for priority
            cin >> pr;              // read priority value

            registerPatient(name, loc, pr); // register patient in system and files
        }                                   // end of option 1 block

        else if (ch == 2) { // handle Dispatch ambulance option

            dispatch();     // dispatch nearest free ambulance to top-priority patient
        }                   // end of option 2 block

        else if (ch == 3) { // handle Ambulance return option

            ambulanceReturn();  // return oldest on-duty ambulance to free list
        }                       // end of option 3 block

        else if (ch == 4) { // handle Search patient option

            int id;         // target patient ID to search

            cout << "ID: "; // prompt for patient ID
            cin >> id;      // read patient ID

            Patient* p = bstSearch(id); // search BST for patient ID

            if (p == NULL) {    // if no patient with given ID exists

                cout << "Not found\n";  // print not found message
            }                           // end of not-found branch

            else {                      // if matching patient is found

                cout << p->name << ", "         // print patient name
                     << area[p->location] << ", "   // print patient area name
                     << level(p->priority) << ", "  // print severity level
                     << p->status << endl;          // print current status
            }                                       // end of found branch
        }                                           // end of option 4 block

        else if (ch == 5) { // handle All patients option

            inorder(root);  // print all patients sorted by ID
        }                   // end of option 5 block

        else if (ch == 6) { // handle History option

            showHistory();  // print history stack (latest first)
        }                   // end of option 6 block

        else if (ch == 7) { // handle Shortest route option

            shortestRoute();    // run shortest route query between two areas
        }                       // end of option 7 block

        else if (ch != 0) { // handle any other non-zero invalid choice

            cout << "Invalid choice!\n";    // inform user of invalid menu choice
        }                                   // end of invalid choice branch

    } while (ch != 0);      // exit loop when user enters 0

    // Save records before exiting

    savePatientFile();      // write final patient BST state to patients.txt

    saveHistoryFile();      // write final history stack state to history.txt

    cout << "\nData saved successfully!\n"; // print save confirmation

    cout << "Program closed.\n";            // print closing message

    return 0;               // indicate successful program termination
}                           // end of main