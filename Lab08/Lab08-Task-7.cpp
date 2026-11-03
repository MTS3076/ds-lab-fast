#include <iostream>
#include <vector>
using namespace std;
 
class MinHeap {
private:
    vector<int> heap;
 
    void heapifyUp() {
        int i = heap.size() - 1;
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[parent] > heap[i]) {
                swap(heap[parent], heap[i]);
                i = parent;
            } else break;
        }
    }
 
    void heapifyDown() {
        int i = 0;
        int n = heap.size();
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, smallest = i;
            if (left < n && heap[left] < heap[smallest]) smallest = left;
            if (right < n && heap[right] < heap[smallest]) smallest = right;
            if (smallest == i) break;
            swap(heap[i], heap[smallest]);
            i = smallest;
        }
    }
 
public:
    void insert(int urgency) {
        heap.push_back(urgency);
        heapifyUp();
    }
 
    int extractMin() {
        if (heap.empty()) {
            cout << "Heap is empty." << endl;
            return -1;
        }
        int minVal = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown();
        return minVal;
    }
 
    void display() {
        for (size_t i = 0; i < heap.size(); i++)
            cout << heap[i] << " ";
        cout << endl;
    }
};
 
int main() {
    MinHeap h;
    int urgencies[] = {35, 12, 25, 8, 40, 5};
    for (int i = 0; i < 6; i++)
        h.insert(urgencies[i]);
 
    cout << "Heap: ";
    h.display();
 
    cout << "Removed smallest urgency: " << h.extractMin() << endl;
 
    cout << "Updated heap: ";
    h.display();
    return 0;
}
