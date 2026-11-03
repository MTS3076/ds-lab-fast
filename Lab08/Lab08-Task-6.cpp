#include <iostream>
using namespace std;
 
const int MAX = 100;
 
class CompleteBinaryTree {
private:
    int tree[MAX];
    int count;
 
public:
    CompleteBinaryTree() : count(0) {}
 

    void insert(int value) {
        if (count == MAX) {
            cout << "Tree is full." << endl;
            return;
        }
        tree[count] = value;
        count++;
    }
 

    void preorder(int index) {
        if (index >= count) return;          
        cout << tree[index] << " ";
        preorder(2 * index + 1);
        preorder(2 * index + 2);
    }
 
    void inorder(int index) {
        if (index >= count) return;
        inorder(2 * index + 1);
        cout << tree[index] << " ";
        inorder(2 * index + 2);
    }
 
    void postorder(int index) {
        if (index >= count) return;
        postorder(2 * index + 1);
        postorder(2 * index + 2);
        cout << tree[index] << " ";
    }
};
 
int main() {
    CompleteBinaryTree t;
    int values[] = {10, 20, 30, 40, 50, 60};
    for (int i = 0; i < 6; i++)
        t.insert(values[i]);
 
    cout << "Preorder  : "; t.preorder(0);  cout << endl;
    cout << "Inorder   : "; t.inorder(0);   cout << endl;
    cout << "Postorder : "; t.postorder(0); cout << endl;
    return 0;
}
