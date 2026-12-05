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

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return createNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

bool search(Node* root, int key) {
    if (root == nullptr)
        return false;
    if (key == root->data)
        return true;
    if (key < root->data)
        return search(root->left, key);
    return search(root->right, key);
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
    int ids[7] = {45, 25, 65, 15, 35, 55, 75};
    Node* root = nullptr;

    for (int i = 0; i < 7; i++)
        root = insert(root, ids[i]);

    cout << "Library BST (Inorder Traversal): ";
    inorder(root);
    cout << "\n\n";

    int key;
    while (true) {
        cout << "Enter a book ID to search (-1 to exit): ";
        cin >> key;
        if (key == -1)
            break;
        if (search(root, key))
            cout << "Book ID " << key << " exists in the library.\n\n";
        else
            cout << "Book ID " << key << " does not exist in the library.\n\n";
    }

    freeTree(root);
    return 0;
}

