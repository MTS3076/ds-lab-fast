#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

Node* insert(Node* root, int value, bool& inserted) {
    if (root == nullptr) {
        inserted = true;
        return createNode(value);
    }
    if (value < root->data)
        root->left = insert(root->left, value, inserted);
    else if (value > root->data)
        root->right = insert(root->right, value, inserted);
    else
        inserted = false;
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int initial[7] = {50, 30, 70, 20, 40, 60, 80};
    Node* root = nullptr;
    bool inserted = false;

    for (int i = 0; i < 7; i++)
        root = insert(root, initial[i], inserted);

    int newRoll;
    cout << "Enter a new roll number to insert: ";
    cin >> newRoll;

    root = insert(root, newRoll, inserted);
    if (!inserted)
        cout << "Roll number " << newRoll << " already exists. Tree unchanged.\n";
    else
        cout << "Roll number " << newRoll << " inserted.\n";

    cout << "Updated BST (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    freeTree(root);
    return 0;
}

