#include <iostream>
#include <string>
using namespace std;

// Structure for patient record
struct Patient {
    int id;
    string name;
    string location;
    string priority;

    Patient* left;
    Patient* right;
};

// Root of BST
Patient* root = NULL;

// Insert patient into BST
void insertPatient(int id, string name,
                   string location, string priority) {

    Patient* p = new Patient;

    p->id = id;
    p->name = name;
    p->location = location;
    p->priority = priority;

    p->left = NULL;
    p->right = NULL;

    // First patient becomes root
    if (root == NULL) {
        root = p;
        cout << "Patient registered successfully!\n";
        return;
    }

    Patient* cur = root;

    // Find correct position in BST
    while (true) {

        if (id < cur->id) {

            if (cur->left == NULL) {
                cur->left = p;
                break;
            }

            cur = cur->left;
        }
        else if (id > cur->id) {

            if (cur->right == NULL) {
                cur->right = p;
                break;
            }

            cur = cur->right;
        }
        else {
            cout << "Patient ID already exists!\n";
            delete p;
            return;
        }
    }

    cout << "Patient registered successfully!\n";
}

// Search patient using BST
Patient* searchPatient(int id) {

    Patient* cur = root;

    // Search until ID is found or tree ends
    while (cur != NULL) {

        if (cur->id == id)
            return cur;

        // Smaller ID: move left
        else if (id < cur->id)
            cur = cur->left;

        // Greater ID: move right
        else
            cur = cur->right;
    }

    return NULL;
}

// Display all patients in sorted ID order
void displayPatients(Patient* p) {

    if (p == NULL)
        return;

    displayPatients(p->left);

    cout << "\nPatient ID : " << p->id;
    cout << "\nName       : " << p->name;
    cout << "\nLocation   : " << p->location;
    cout << "\nPriority   : " << p->priority;
    cout << "\n--------------------------";

    displayPatients(p->right);
}

// Main function
int main() {

    int choice;
    int id;

    // Sample patient records
    insertPatient(101, "Ali", "I-8", "Normal");
    insertPatient(102, "Sara", "F-8", "Critical");
    insertPatient(103, "Usman", "H-8", "Serious");

    do {

        cout << "\n\n===== AMBULANCE DISPATCH SYSTEM =====\n";

        cout << "1. Register Patient\n";
        cout << "2. Search Patient\n";
        cout << "3. Display All Patients\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {

            int newID;
            string name, location, priority;

            cout << "Enter Patient ID: ";
            cin >> newID;

            cout << "Enter Patient Name: ";
            cin >> name;

            cout << "Enter Location: ";
            cin >> location;

            cout << "Enter Priority (Critical/Serious/Normal): ";
            cin >> priority;

            insertPatient(newID, name, location, priority);
        }

        else if (choice == 2) {

            cout << "\nEnter Patient ID to search: ";
            cin >> id;

            Patient* p = searchPatient(id);

            if (p == NULL) {
                cout << "\nPatient not found!\n";
            }
            else {

                cout << "\n===== PATIENT RECORD FOUND =====\n";

                cout << "Patient ID : " << p->id << endl;
                cout << "Name       : " << p->name << endl;
                cout << "Location   : " << p->location << endl;
                cout << "Priority   : " << p->priority << endl;
            }
        }

        else if (choice == 3) {

            cout << "\n===== ALL PATIENT RECORDS =====\n";

            displayPatients(root);
        }

        else if (choice == 0) {
            cout << "\nProgram terminated.\n";
        }

        else {
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}