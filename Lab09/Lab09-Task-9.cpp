#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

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

    if (bf > 1) {
        if (getBalance(n->left) >= 0) {
            cout << "    Rebalancing at node " << n->data << ": LL case, right rotation\n";
        } else {
            cout << "    Rebalancing at node " << n->data << ": LR case, left-right rotation\n";
            n->left = rotateLeft(n->left);
        }
        n = rotateRight(n);
    } else if (bf < -1) {
        if (getBalance(n->right) <= 0) {
            cout << "    Rebalancing at node " << n->data << ": RR case, left rotation\n";
        } else {
            cout << "    Rebalancing at node " << n->data << ": RL case, right-left rotation\n";
            n->right = rotateRight(n->right);
        }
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

Node* search(Node* root, int key) {
    if (root == nullptr || root->data == key)
        return root;
    if (key < root->data)
        return search(root->left, key);
    return search(root->right, key);
}

int getLeaves(Node* root, int leaves[], int count) {
    if (root == nullptr)
        return count;
    count = getLeaves(root->left, leaves, count);
    if (root->left == nullptr && root->right == nullptr)
        leaves[count++] = root->data;
    return getLeaves(root->right, leaves, count);
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void printTree(Node* root, int space) {
    if (root == nullptr) return;
    printTree(root->right, space + 6);
    for (int i = 0; i < space; i++)
        cout << " ";
    cout << root->data << "\n";
    printTree(root->left, space + 6);
}

void printLeaves(Node* root) {
    int leaves[100];
    int count = getLeaves(root, leaves, 0);
    for (int i = 0; i < count; i++)
        cout << leaves[i] << " ";
    cout << "\n";
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int initial[9] = {40, 20, 60, 10, 30, 50, 70, 25, 35};
    int more[5] = {15, 5, 65, 75, 80};
    int searchKeys[3] = {25, 55, 70};
    Node* root = nullptr;

    for (int i = 0; i < 9; i++)
        root = insert(root, initial[i]);

    cout << "AVL Tree after initial insertions (Inorder): ";
    inorder(root);
    cout << "\n\n";

    cout << "---- Searching ----\n";
    for (int i = 0; i < 3; i++) {
        Node* result = search(root, searchKeys[i]);
        if (result != nullptr)
            cout << "Key " << searchKeys[i] << " found in the tree.\n";
        else
            cout << "Key " << searchKeys[i] << " not found in the tree.\n";
    }

    cout << "\n---- Deleting the root node ----\n";
    cout << "Root node is " << root->data << ". Deleting it.\n";
    root = deleteNode(root, root->data);
    cout << "New root: " << root->data << "\n";
    cout << "Inorder: ";
    inorder(root);
    cout << "\n";

    cout << "\n---- Inserting 15, 5, 65, 75, 80 ----\n";
    for (int i = 0; i < 5; i++) {
        cout << "Inserting " << more[i] << "\n";
        root = insert(root, more[i]);
    }
    cout << "Inorder: ";
    inorder(root);
    cout << "\n";
    cout << "Leaf nodes in ascending order: ";
    printLeaves(root);

    cout << "\n---- Deleting all leaf nodes greater than 60 ----\n";
    int leaves[100];
    int count = getLeaves(root, leaves, 0);
    for (int i = 0; i < count; i++) {
        if (leaves[i] > 60) {
            Node* node = search(root, leaves[i]);
            if (node != nullptr && node->left == nullptr && node->right == nullptr) {
                cout << "Deleting leaf " << leaves[i] << "\n";
                root = deleteNode(root, leaves[i]);
                cout << "  Inorder after deletion and rebalancing: ";
                inorder(root);
                cout << "\n";
            }
        }
    }

    cout << "\n---- Final AVL Tree ----\n";
    cout << "Tree (rotated 90 degrees, root at left, right subtree on top):\n";
    printTree(root, 0);
    cout << "Inorder: ";
    inorder(root);
    cout << "\n";
    cout << "Height of the tree: " << getHeight(root) << "\n";
    cout << "Leaf nodes in ascending order: ";
    printLeaves(root);

    freeTree(root);
    return 0;
}

