#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node* left; // pointers pointing left right node
    Node* right;
    int height;
};

// Return height of a node
int height(Node* n) {
    if (n == NULL)
        return 0;
    return n->height;
}

// Calculate balance factor
int getBalance(Node* n) {
    if (n == NULL)
        return 0;
    return height(n->left) - height(n->right); //Checking balance factor by subtracting left height - right height
}

// Right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;  
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left),
                        height(y->right));
    x->height = 1 + max(height(x->left),
                        height(x->right));

    return x;
}

// Left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left),
                        height(x->right));
    y->height = 1 + max(height(y->left),
                        height(y->right));

    return y;
}

// Insert key and balance the tree
Node* insert(Node* root, int key) {
    // Normal BST insertion
    if (root == NULL) {
        Node* newNode = new Node;
        newNode->key = key;
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->height = 1;
        return newNode;
    }

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        return root;

    // Update height
    root->height = 1 + max(height(root->left),
                           height(root->right));

    // Calculate balance factor
    int balance = getBalance(root);

    // LL case
    if (balance > 1 && key < root->left->key)
        return rightRotate(root);

    // RR case
    if (balance < -1 && key > root->right->key)
        return leftRotate(root);

    // LR case
    if (balance > 1 && key > root->left->key) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL case
    if (balance < -1 && key < root->right->key) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Print tree sideways
void printTree(Node* root, int space = 0) {
    if (root == NULL)
        return;

    space += 5;

    // Print right subtree first
    printTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->key << endl;

    // Print left subtree
    printTree(root->left, space);
}

// Preorder: Root, Left, Right
void preorder(Node* root) {
    if (root == NULL)
        return;

    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

int main() {
    Node* root = NULL;

    int keys[] = {
        110, 10, 20, 120, 100, 40,
        60, 50, 70, 80, 30, 90
    };

    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        root = insert(root, keys[i]);
    }

    cout << "Final AVL Tree (sideways):" << endl;
    printTree(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << endl;
    return 0;
}