#include <iostream>
using namespace std;
 
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int v) : data(v), left(NULL), right(NULL) {}
};
 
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
    Node* root = new Node(10);
    root->left = new Node(20);
    root->right = new Node(30);
    root->left->left = new Node(40);
    root->left->right = new Node(50);
 
    cout << "Preorder  : "; preorder(root);  cout << endl;
    cout << "Inorder   : "; inorder(root);   cout << endl;
    cout << "Postorder : "; postorder(root); cout << endl;
 
    destroy(root);
    return 0;
}
