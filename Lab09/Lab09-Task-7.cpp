#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

bool rotated = false;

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
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* rebalance(Node* n) {
    updateHeight(n);
    int bf = getBalance(n);
    cout << "    Node " << n->data << ": balance factor = " << bf << "\n";

    if (bf > 1) {
        if (getBalance(n->left) >= 0) {
            cout << "    Imbalance at node " << n->data << " -> LL case: right rotation on " << n->data << "\n";
            n = rotateRight(n);
        } else {
            cout << "    Imbalance at node " << n->data << " -> LR case: left rotation on " << n->left->data
                 << ", then right rotation on " << n->data << "\n";
            n->left = rotateLeft(n->left);
            n = rotateRight(n);
        }
        rotated = true;
        cout << "    Rotation performed. New subtree root: " << n->data
             << " (balance factor = " << getBalance(n) << ")\n";
    } else if (bf < -1) {
        if (getBalance(n->right) <= 0) {
            cout << "    Imbalance at node " << n->data << " -> RR case: left rotation on " << n->data << "\n";
            n = rotateLeft(n);
        } else {
            cout << "    Imbalance at node " << n->data << " -> RL case: right rotation on " << n->right->data
                 << ", then left rotation on " << n->data << "\n";
            n->right = rotateRight(n->right);
            n = rotateLeft(n);
        }
        rotated = true;
        cout << "    Rotation performed. New subtree root: " << n->data
             << " (balance factor = " << getBalance(n) << ")\n";
    }
    return n;
}

Node* insert(Node* root, int value) {
    if (root == nullptr) {
        cout << "    Node " << value << " (new node): balance factor = 0\n";
        return createNode(value);
    }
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

bool exists(Node* root, int key) {
    if (root == nullptr) return false;
    if (key == root->data) return true;
    if (key < root->data) return exists(root->left, key);
    return exists(root->right, key);
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void printLevel(Node* root, int level) {
    if (root == nullptr) return;
    if (level == 1)
        cout << root->data << " ";
    else {
        printLevel(root->left, level - 1);
        printLevel(root->right, level - 1);
    }
}

void levelOrder(Node* root) {
    int h = getHeight(root);
    for (int i = 1; i <= h; i++) {
        cout << "  Level " << i - 1 << ": ";
        printLevel(root, i);
        cout << "\n";
    }
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int ids[12] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
    int toDelete[3] = {75, 65, 55};
    Node* root = nullptr;

    cout << "========== INSERTIONS ==========\n";
    for (int i = 0; i < 12; i++) {
        rotated = false;
        cout << "\nInserting " << ids[i] << "\n";
        cout << "  Balance factors of affected nodes (new node up to the root):\n";
        root = insert(root, ids[i]);
        if (!rotated)
            cout << "  Rotation required: None\n";
        cout << "  Inorder: ";
        inorder(root);
        cout << "\n";
    }

    cout << "\n========== DELETIONS ==========\n";
    for (int i = 0; i < 3; i++) {
        rotated = false;
        cout << "\nDeleting " << toDelete[i] << "\n";
        if (!exists(root, toDelete[i])) {
            cout << "  Patient ID not found.\n";
            continue;
        }
        cout << "  Balance factors of affected nodes (deletion point up to the root):\n";
        root = deleteNode(root, toDelete[i]);
        if (rotated)
            cout << "  Rebalancing required: Yes (performed above)\n";
        else
            cout << "  Rebalancing required: No (tree is still balanced)\n";
        cout << "  Inorder: ";
        inorder(root);
        cout << "\n";
    }

    cout << "\n========== FINAL AVL TREE ==========\n";
    cout << "Inorder Traversal: ";
    inorder(root);
    cout << "\n";
    cout << "Level-order Traversal (level by level):\n";
    levelOrder(root);

    freeTree(root);
    return 0;
}

