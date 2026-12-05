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

Node* deleteOneChildNode(Node* root, int key, bool& deleted) {
    if (root == nullptr)
        return nullptr;
    if (key < root->data)
        root->left = deleteOneChildNode(root->left, key, deleted);
    else if (key > root->data)
        root->right = deleteOneChildNode(root->right, key, deleted);
    else if ((root->left == nullptr) != (root->right == nullptr)) {
        Node* child = (root->left != nullptr) ? root->left : root->right;
        delete root;
        deleted = true;
        return child;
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
    int ids[6] = {50, 30, 70, 20, 40, 60};
    Node* root = nullptr;

    for (int i = 0; i < 6; i++)
        root = insert(root, ids[i]);

    cout << "BST before deletion (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    int key;
    cout << "Enter the patient record ID to delete (must have exactly one child): ";
    cin >> key;

    bool deleted = false;
    root = deleteOneChildNode(root, key, deleted);

    if (deleted)
        cout << "Patient record ID " << key << " deleted. Its child is now connected to its parent.\n";
    else
        cout << "Patient record ID " << key << " was not deleted (not found or does not have exactly one child).\n";

    cout << "BST after deletion (Inorder Traversal): ";
    inorder(root);
    cout << "\n";

    freeTree(root);
    return 0;
}

