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

Node* deleteLeaf(Node* root, int key, bool& deleted) {
    if (root == nullptr)
        return nullptr;
    if (key < root->data)
        root->left = deleteLeaf(root->left, key, deleted);
    else if (key > root->data)
        root->right = deleteLeaf(root->right, key, deleted);
    else if (root->left == nullptr && root->right == nullptr) {
        delete root;
        deleted = true;
        return nullptr;
    }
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
    int ids[7] = {50, 30, 70, 20, 40, 60, 80};
    Node* root = nullptr;

    for (int i = 0; i < 7; i++)
        root = insert(root, ids[i]);

    cout << "BST before deletion (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    int key;
    cout << "Enter the leaf product ID to delete: ";
    cin >> key;

    bool deleted = false;
    root = deleteLeaf(root, key, deleted);

    if (deleted)
        cout << "Product ID " << key << " deleted.\n";
    else
        cout << "Product ID " << key << " was not deleted (not found or not a leaf node).\n";

    cout << "BST after deletion (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    freeTree(root);
    return 0;
}

