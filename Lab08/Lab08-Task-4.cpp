#include <iostream>
using namespace std;
 
struct Node {
    char data;
    Node* left;
    Node* right;
    Node(char v) : data(v), left(NULL), right(NULL) {}
};
 
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}
 
void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
 

void inorder(Node* root, bool isRoot = true) {
    if (root == NULL) return;
    bool internal = (root->left != NULL || root->right != NULL);
    if (internal && !isRoot) cout << "(";
    inorder(root->left, false);
    cout << root->data;
    inorder(root->right, false);
    if (internal && !isRoot) cout << ")";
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
    
    Node* root = new Node('*');
    root->left = new Node('+');
    root->right = new Node('-');
    root->left->left = new Node('A');
    root->left->right = new Node('B');
    root->right->left = new Node('C');
    root->right->right = new Node('D');
 
    cout << "Preorder  : "; preorder(root);  cout << endl;
    cout << "Inorder   : "; inorder(root);   cout << endl;
    cout << "Postorder : "; postorder(root); cout << endl;
 
    destroy(root);
    return 0;
}
