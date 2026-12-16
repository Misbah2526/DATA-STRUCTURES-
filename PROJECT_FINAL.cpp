#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;

const int N = 5;
const int INF = 9999;

// ================= GRAPH =================

string area[N] = {
    "G-8", "H-8", "F-8", "I-8", "Blue Area"
};

int road[N][N] = {
    {0, 3, 0, 6, 5},
    {3, 0, 0, 3, 6},
    {0, 0, 0, 0, 4},
    {6, 3, 0, 0, 0},
    {5, 6, 4, 0, 0}
};

int hospitalArea = 0;

// ================= DIJKSTRA =================

void dijkstra(int src, int dist[], int parent[]) {

    bool visited[N];

    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[src] = 0;

    for (int k = 0; k < N; k++) {

        int u = -1;

        for (int i = 0; i < N; i++) {

            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u])) {

                u = i;
            }
        }

        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        for (int v = 0; v < N; v++) {

            if (road[u][v] != 0 &&
                dist[u] + road[u][v] < dist[v]) {

                dist[v] = dist[u] + road[u][v];
                parent[v] = u;
            }
        }
    }
}

void printPath(int parent[], int v) {

    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        cout << " -> ";
    }

    cout << area[v];
}

// ================= LINKED LIST =================

struct Ambulance {

    int id;
    int location;
    Ambulance* next;
};

Ambulance* freeList = NULL;

void addAmbulance(Ambulance* a) {

    a->next = freeList;
    freeList = a;
}

Ambulance* removeNearest(int dist[]) {

    if (freeList == NULL)
        return NULL;

    Ambulance* best = freeList;
    Ambulance* bestPrev = NULL;
    Ambulance* prev = NULL;

    for (Ambulance* p = freeList;
         p != NULL;
         prev = p, p = p->next) {

        if (dist[p->location] <
            dist[best->location]) {

            best = p;
            bestPrev = prev;
        }
    }

    if (bestPrev == NULL)
        freeList = best->next;

    else
        bestPrev->next = best->next;

    return best;
}

// ================= STACK =================

string historyStack[100];
int top = -1;

// ================= FILE HANDLING: HISTORY =================

void saveHistoryFile() {

    ofstream fout("history.txt");

    if (!fout) {
        cout << "History file error!\n";
        return;
    }

    for (int i = 0; i <= top; i++) {
        fout << historyStack[i] << endl;
    }

    fout.close();
}

void loadHistoryFile() {

    ifstream fin("history.txt");

    if (!fin)
        return;

    string line;

    while (getline(fin, line)) {

        if (top < 99)
            historyStack[++top] = line;
    }

    fin.close();
}

void push(string s) {

    if (top < 99) {

        historyStack[++top] = s;

        saveHistoryFile();
    }
}

void showHistory() {

    cout << "\n--- History (Latest First) ---\n";

    if (top == -1)
        cout << "Empty\n";

    for (int i = top; i >= 0; i--) {
        cout << historyStack[i] << endl;
    }
}

// ================= CIRCULAR QUEUE =================

Ambulance* dutyQueue[10];

int front = 0;
int rear = -1;

// FIXED: count renamed to queueCount
int queueCount = 0;

void enqueue(Ambulance* a) {

    if (queueCount == 10) {

        cout << "Duty queue is full!\n";
        return;
    }

    rear = (rear + 1) % 10;

    dutyQueue[rear] = a;

    queueCount++;
}

Ambulance* dequeue() {

    if (queueCount == 0)
        return NULL;

    Ambulance* a = dutyQueue[front];

    front = (front + 1) % 10;

    queueCount--;

    return a;
}

// ================= MAX HEAP =================

struct Waiting {

    int id;
    int priority;
};

Waiting heap[100];

int heapSize = 0;

void heapInsert(int id, int priority) {

    if (heapSize == 100)
        return;

    int i = heapSize++;

    heap[i].id = id;
    heap[i].priority = priority;

    while (i > 0 &&
           heap[(i - 1) / 2].priority <
           heap[i].priority) {

        swap(heap[i], heap[(i - 1) / 2]);

        i = (i - 1) / 2;
    }
}

Waiting heapRemove() {

    Waiting topItem = heap[0];

    heap[0] = heap[--heapSize];

    int i = 0;

    while (true) {

        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int big = i;

        if (l < heapSize &&
            heap[l].priority > heap[big].priority) {

            big = l;
        }

        if (r < heapSize &&
            heap[r].priority > heap[big].priority) {

            big = r;
        }

        if (big == i)
            break;

        swap(heap[i], heap[big]);

        i = big;
    }

    return topItem;
}

// ================= BST =================

struct Patient {

    int id;
    string name;
    int location;
    int priority;
    string status;

    Patient* left;
    Patient* right;
};

Patient* root = NULL;

void bstInsert(Patient* p) {

    if (root == NULL) {
        root = p;
        return;
    }

    Patient* cur = root;

    while (true) {

        if (p->id < cur->id) {

            if (cur->left == NULL) {
                cur->left = p;
                return;
            }

            cur = cur->left;
        }

        else {

            if (cur->right == NULL) {
                cur->right = p;
                return;
            }

            cur = cur->right;
        }
    }
}

Patient* bstSearch(int id) {

    Patient* cur = root;

    while (cur != NULL && cur->id != id) {

        if (id < cur->id)
            cur = cur->left;

        else
            cur = cur->right;
    }

    return cur;
}

string level(int p) {

    if (p == 3)
        return "Critical";

    if (p == 2)
        return "Serious";

    return "Normal";
}

void inorder(Patient* p) {

    if (p == NULL)
        return;

    inorder(p->left);

    cout << p->id << "  "
         << p->name << "  ("
         << area[p->location] << ", "
         << level(p->priority) << ")  "
         << p->status << endl;

    inorder(p->right);
}

// ================= FILE HANDLING: PATIENTS =================

int nextId = 101;

void savePatients(Patient* p, ofstream& fout) {

    if (p == NULL)
        return;

    savePatients(p->left, fout);

    fout << p->id << " "
         << p->name << " "
         << p->location << " "
         << p->priority << " ";

    if (p->status == "Waiting")
        fout << "Waiting";

    else
        fout << "On_the_way";

    fout << endl;

    savePatients(p->right, fout);
}

void savePatientFile() {

    ofstream fout("patients.txt");

    if (!fout) {
        cout << "Patient file error!\n";
        return;
    }

    savePatients(root, fout);

    fout.close();
}

void loadPatients() {

    ifstream fin("patients.txt");

    if (!fin)
        return;

    int id, loc, pr;
    string name, status;

    while (fin >> id >> name >> loc >> pr >> status) {

        if (loc < 0 || loc >= N ||
            pr < 1 || pr > 3) {

            continue;
        }

        Patient* p = new Patient;

        p->id = id;
        p->name = name;
        p->location = loc;
        p->priority = pr;

        if (status == "Waiting")
            p->status = "Waiting";

        else
            p->status = "On the way";

        p->left = NULL;
        p->right = NULL;

        bstInsert(p);

        if (p->status == "Waiting") {
            heapInsert(p->id, p->priority);
        }

        if (id >= nextId)
            nextId = id + 1;
    }

    fin.close();
}

// ================= REGISTER PATIENT =================

void registerPatient(string name, int loc, int pr) {

    if (loc < 0 || loc >= N ||
        pr < 1 || pr > 3) {

        cout << "Invalid location or priority!\n";
        return;
    }

    Patient* p = new Patient;

    p->id = nextId++;

    p->name = name;
    p->location = loc;
    p->priority = pr;
    p->status = "Waiting";

    p->left = NULL;
    p->right = NULL;

    bstInsert(p);

    heapInsert(p->id, pr);

    push("Registered " + name);

    cout << name << " registered with ID "
         << p->id << endl;

    savePatientFile();
}

// ================= DISPATCH AMBULANCE =================

void dispatch() {

    if (heapSize == 0) {

        cout << "No patient waiting.\n";
        return;
    }

    if (freeList == NULL) {

        cout << "No ambulance free.\n";
        return;
    }

    Waiting w = heapRemove();

    Patient* p = bstSearch(w.id);

    if (p == NULL)
        return;

    int dist[N], parent[N];

    dijkstra(p->location, dist, parent);

    Ambulance* a = removeNearest(dist);

    if (a == NULL)
        return;

    cout << "\nPatient   : "
         << p->name << " ("
         << level(p->priority) << ")\n";

    cout << "Ambulance : A" << a->id
         << " from " << area[a->location]
         << " (" << dist[a->location]
         << " km away)\n";

    cout << "To hospital: ";

    printPath(parent, hospitalArea);

    cout << " (" << dist[hospitalArea]
         << " km)\n";

    p->status = "On the way";

    a->location = hospitalArea;

    enqueue(a);

    push("Ambulance A" + to_string(a->id) +
         " sent to " + p->name);

    savePatientFile();
}

// ================= AMBULANCE RETURN =================

void ambulanceReturn() {

    // FIXED: queueCount instead of count

    if (queueCount == 0) {

        cout << "No ambulance on duty.\n";
        return;
    }

    Ambulance* a = dequeue();

    addAmbulance(a);

    cout << "Ambulance A" << a->id
         << " is free again.\n";

    push("Ambulance A" +
         to_string(a->id) + " returned");
}

// ================= SHORTEST ROUTE =================

void shortestRoute() {

    int s, d;

    for (int i = 0; i < N; i++) {
        cout << i << ". " << area[i] << endl;
    }

    cout << "From: ";
    cin >> s;

    cout << "To: ";
    cin >> d;

    if (s < 0 || s >= N ||
        d < 0 || d >= N) {

        cout << "Invalid area!\n";
        return;
    }

    int dist[N], parent[N];

    dijkstra(s, dist, parent);

    if (dist[d] == INF) {

        cout << "No route available.\n";
        return;
    }

    printPath(parent, d);

    cout << " = " << dist[d] << " km\n";
}

// ================= MAIN PROGRAM =================

int main() {

    // Load previous patient records
    loadPatients();

    // Load previous history
    loadHistoryFile();

    // Create three ambulances

    int startLoc[3] = {2, 3, 4};

    for (int i = 0; i < 3; i++) {

        Ambulance* a = new Ambulance;

        a->id = i + 1;
        a->location = startLoc[i];

        addAmbulance(a);
    }

    int ch;

    do {

        cout << "\n===== AMBULANCE DISPATCH =====\n";

        cout << "1. Register patient\n";
        cout << "2. Dispatch ambulance\n";
        cout << "3. Ambulance return\n";
        cout << "4. Search patient\n";
        cout << "5. All patients\n";
        cout << "6. History\n";
        cout << "7. Shortest route\n";
        cout << "0. Exit\n";

        cout << "Choice: ";
        cin >> ch;

        if (ch == 1) {

            string name;
            int loc, pr;

            cout << "Name: ";
            cin >> name;

            for (int i = 0; i < N; i++) {
                cout << i << ". " << area[i] << endl;
            }

            cout << "Location: ";
            cin >> loc;

            cout << "Priority (3=Critical 2=Serious 1=Normal): ";
            cin >> pr;

            registerPatient(name, loc, pr);
        }

        else if (ch == 2) {

            dispatch();
        }

        else if (ch == 3) {

            ambulanceReturn();
        }

        else if (ch == 4) {

            int id;

            cout << "ID: ";
            cin >> id;

            Patient* p = bstSearch(id);

            if (p == NULL) {

                cout << "Not found\n";
            }

            else {

                cout << p->name << ", "
                     << area[p->location] << ", "
                     << level(p->priority) << ", "
                     << p->status << endl;
            }
        }

        else if (ch == 5) {

            inorder(root);
        }

        else if (ch == 6) {

            showHistory();
        }

        else if (ch == 7) {

            shortestRoute();
        }

        else if (ch != 0) {

            cout << "Invalid choice!\n";
        }

    } while (ch != 0);

    // Save records before exiting

    savePatientFile();

    saveHistoryFile();

    cout << "\nData saved successfully!\n";

    cout << "Program closed.\n";

    return 0;
}