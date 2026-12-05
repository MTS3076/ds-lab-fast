#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* created[20];
int createdCount = 0;
int rotationCount = 0;

Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    created[createdCount++] = n;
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

int height(Node* root) {
    if (root == nullptr)
        return 0;
    int l = height(root->left);
    int r = height(root->right);
    return 1 + ((l > r) ? l : r);
}

int getBalance(Node* root) {
    if (root == nullptr)
        return 0;
    return height(root->left) - height(root->right);
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    rotationCount++;
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    rotationCount++;
    return y;
}

Node* convertToAVL(Node* root) {
    if (root == nullptr)
        return nullptr;

    root->left = convertToAVL(root->left);
    root->right = convertToAVL(root->right);

    int bf = getBalance(root);
    while (bf > 1 || bf < -1) {
        if (bf > 1) {
            if (getBalance(root->left) < 0)
                root->left = rotateLeft(root->left);
            root = rotateRight(root);
        } else {
            if (getBalance(root->right) > 0)
                root->right = rotateRight(root->right);
            root = rotateLeft(root);
        }
        root->left = convertToAVL(root->left);
        root->right = convertToAVL(root->right);
        bf = getBalance(root);
    }
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void printBalanceFactors(Node* root) {
    if (root == nullptr) return;
    printBalanceFactors(root->left);
    cout << "  Node " << root->data << ": balance factor = " << getBalance(root) << "\n";
    printBalanceFactors(root->right);
}

void printTree(Node* root, int space) {
    if (root == nullptr) return;
    printTree(root->right, space + 6);
    for (int i = 0; i < space; i++)
        cout << " ";
    cout << root->data << "\n";
    printTree(root->left, space + 6);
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
    int h = height(root);
    for (int i = 1; i <= h; i++) {
        cout << "  Level " << i - 1 << ": ";
        printLevel(root, i);
        cout << "\n";
    }
}

int countNodes(Node* root) {
    if (root == nullptr)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

bool isSorted(Node* root, Node*& prev) {
    if (root == nullptr)
        return true;
    if (!isSorted(root->left, prev))
        return false;
    if (prev != nullptr && prev->data >= root->data)
        return false;
    prev = root;
    return isSorted(root->right, prev);
}

bool isBalanced(Node* root) {
    if (root == nullptr)
        return true;
    int bf = getBalance(root);
    if (bf < -1 || bf > 1)
        return false;
    return isBalanced(root->left) && isBalanced(root->right);
}

bool containsNode(Node* root, Node* target) {
    if (root == nullptr)
        return false;
    if (root == target)
        return true;
    if (target->data < root->data)
        return containsNode(root->left, target);
    return containsNode(root->right, target);
}

void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int order[10] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
    Node* root = nullptr;

    for (int i = 0; i < 10; i++)
        root = insert(root, order[i]);

    cout << "===== Step 1: Normal BST (insertion order 100, 90, 80, 70, 60, 50, 40, 30, 20, 10) =====\n";
    printTree(root, 0);

    cout << "\n===== Step 2: Height of the BST =====\n";
    cout << "Height (number of nodes on the longest path): " << height(root) << "\n";

    cout << "\n===== Step 3: Balance factor of every node (before conversion) =====\n";
    printBalanceFactors(root);

    cout << "\n===== Step 4: Converting to AVL Tree using rotations on the existing nodes =====\n";
    root = convertToAVL(root);
    cout << "Total rotations performed: " << rotationCount << "\n";

    cout << "\n===== Steps 5-7: Final AVL Tree (built by rotations, no array copy, nodes preserved) =====\n";
    printTree(root, 0);
    cout << "Level-order (level by level):\n";
    levelOrder(root);
    cout << "Height of the AVL Tree: " << height(root) << "\n";
    cout << "Balance factor of every node (after conversion):\n";
    printBalanceFactors(root);

    cout << "\n===== Step 8: Verification =====\n";

    cout << "Inorder traversal: ";
    inorder(root);
    cout << "\n";
    Node* prev = nullptr;
    if (isSorted(root, prev))
        cout << "Inorder traversal remains sorted: PASS\n";
    else
        cout << "Inorder traversal remains sorted: FAIL\n";

    if (isBalanced(root))
        cout << "Every node has a balance factor of -1, 0 or +1: PASS\n";
    else
        cout << "Every node has a balance factor of -1, 0 or +1: FAIL\n";

    bool preserved = (countNodes(root) == createdCount);
    for (int i = 0; i < createdCount; i++) {
        if (!containsNode(root, created[i]))
            preserved = false;
    }
    if (preserved)
        cout << "All original nodes are preserved (same " << createdCount << " nodes, no new nodes created): PASS\n";
    else
        cout << "All original nodes are preserved: FAIL\n";

    freeTree(root);
    return 0;
}

