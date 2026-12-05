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

Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key, bool& deleted) {
    if (root == nullptr)
        return nullptr;
    if (key < root->data)
        root->left = deleteNode(root->left, key, deleted);
    else if (key > root->data)
        root->right = deleteNode(root->right, key, deleted);
    else {
        deleted = true;
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data, deleted);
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
    cout << "Enter the employee ID to delete: ";
    cin >> key;

    bool deleted = false;
    root = deleteNode(root, key, deleted);

    if (deleted)
        cout << "Employee ID " << key << " deleted.\n";
    else
        cout << "Employee ID " << key << " not found. Tree unchanged.\n";

    cout << "BST after deletion (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    freeTree(root);
    return 0;
}

