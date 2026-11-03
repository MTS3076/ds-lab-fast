#include <iostream>
using namespace std;
 
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int v) : data(v), left(NULL), right(NULL) {}
};
 
// Recursive Inorder Traversal: Left - Root - Right
void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
 
void destroy(Node* root) {
    if (root == NULL) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}
 
int main() {
    Node* root = new Node(35);
    root->left = new Node(18);
    root->right = new Node(55);
    root->left->left = new Node(10);
    root->left->right = new Node(25);
    root->right->left = new Node(45);
    root->right->right = new Node(65);
 
    cout << "Employee IDs in Inorder (Left-Root-Right): ";
    inorder(root);
    cout << endl;
 
    destroy(root);
    return 0;
}
