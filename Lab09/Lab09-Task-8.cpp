#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

int rotationCount = 0;

Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

int getHeight(Node* n) {
    return (n == nullptr) ? 0 : n->height;
}

int maxOf(int a, int b) {
    return (a > b) ? a : b;
}

void updateHeight(Node* n) {
    n->height = 1 + maxOf(getHeight(n->left), getHeight(n->right));
}

int getBalance(Node* n) {
    return (n == nullptr) ? 0 : getHeight(n->left) - getHeight(n->right);
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    updateHeight(y);
    updateHeight(x);
    rotationCount++;
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    updateHeight(x);
    updateHeight(y);
    rotationCount++;
    return y;
}

Node* rebalance(Node* n) {
    updateHeight(n);
    int bf = getBalance(n);

    if (bf > 1) {
        if (getBalance(n->left) < 0)
            n->left = rotateLeft(n->left);
        n = rotateRight(n);
    } else if (bf < -1) {
        if (getBalance(n->right) > 0)
            n->right = rotateRight(n->right);
        n = rotateLeft(n);
    }
    return n;
}

Node* insert(Node* root, int value) {
    if (root == nullptr)
        return createNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        return root;
    return rebalance(root);
}

Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr)
        return nullptr;
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == nullptr || root->right == nullptr) {
            Node* child = (root->left != nullptr) ? root->left : root->right;
            delete root;
            return child;
        }
        Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return rebalance(root);
}

void printBalanceFactors(Node* root) {
    if (root == nullptr) return;
    printBalanceFactors(root->left);
    cout << root->data << "(" << getBalance(root) << ") ";
    printBalanceFactors(root->right);
}

void display(Node* root, int before) {
    if (root == nullptr) {
        cout << "  Tree is empty.\n";
        return;
    }
    cout << "  Root node: " << root->data << "\n";
    cout << "  Height of tree: " << getHeight(root) << "\n";
    cout << "  Balance factor of every node, shown as node(balance factor): ";
    printBalanceFactors(root);
    cout << "\n";
    cout << "  Rotations performed in this operation: " << rotationCount - before << "\n";
    cout << "  Total rotations so far: " << rotationCount << "\n";
}

Node* doInsert(Node* root, int value) {
    int before = rotationCount;
    cout << "\nOperation: Insert " << value << "\n";
    root = insert(root, value);
    display(root, before);
    return root;
}

Node* doDelete(Node* root, int value) {
    int before = rotationCount;
    cout << "\nOperation: Delete " << value << "\n";
    root = deleteNode(root, value);
    display(root, before);
    return root;
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int initial[11] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    Node* root = nullptr;

    int before = rotationCount;
    for (int i = 0; i < 11; i++)
        root = insert(root, initial[i]);
    cout << "Operation: Initial insertion of 50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45\n";
    display(root, before);

    int step1[4] = {5, 15, 22, 27};
    for (int i = 0; i < 4; i++)
        root = doInsert(root, step1[i]);

    root = doDelete(root, 80);

    root = doInsert(root, 90);
    root = doInsert(root, 100);

    root = doDelete(root, 70);
    root = doDelete(root, 60);

    freeTree(root);
    return 0;
}

