#include <iostream>
#include <string>
using namespace std;
 
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int v) : data(v), left(NULL), right(NULL) {}
};
 
Node* buildTree(const string& position) {
    int value;
    cout << "Enter value for " << position << " (-1 for no node): ";
    cin >> value;
 
    if (value == -1) return NULL;
 
    Node* node = new Node(value);
    node->left  = buildTree("left child of " + to_string(value));
    node->right = buildTree("right child of " + to_string(value));
    return node;
}
 
void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
 
void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
 
void postorder(Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}
 
void destroy(Node* root) {
    if (root == NULL) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}
 
int main() {
    Node* root = buildTree("root");
 
    if (root == NULL) {
        cout << "\nThe tree is empty." << endl;
        return 0;
    }
 
    cout << "\nPreorder  : "; preorder(root);  cout << endl;
    cout << "Inorder   : "; inorder(root);   cout << endl;
    cout << "Postorder : "; postorder(root); cout << endl;
 
    destroy(root);
    return 0;
}
