#include <iostream>
#include <vector>
using namespace std;
 
class MaxHeap {
private:
    vector<int> heap;
 
    void heapifyUp() {
        int i = heap.size() - 1;
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (heap[parent] < heap[i]) {
                swap(heap[parent], heap[i]);
                i = parent;
            } else break;
        }
    }
 

    void heapifyDown() {
        int i = 0;
        int n = heap.size();
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, largest = i;
            if (left < n && heap[left] > heap[largest]) largest = left;
            if (right < n && heap[right] > heap[largest]) largest = right;
            if (largest == i) break;
            swap(heap[i], heap[largest]);
            i = largest;
        }
    }
 
public:
    void insert(int priority) {
        heap.push_back(priority);
        heapifyUp();
    }
 
    int extractMax() {
        if (heap.empty()) {
            cout << "Heap is empty." << endl;
            return -1;
        }
        int maxVal = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown();
        return maxVal;
    }
 
    void display() {
        for (size_t i = 0; i < heap.size(); i++)
            cout << heap[i] << " ";
        cout << endl;
    }
};
 
int main() {
    MaxHeap h;
    int priorities[] = {40, 15, 30, 50, 10, 60};
    for (int i = 0; i < 6; i++)
        h.insert(priorities[i]);
 
    cout << "Heap: ";
    h.display();
 
    cout << "Removed highest priority: " << h.extractMax() << endl;
 
    cout << "Updated heap: ";
    h.display();
    return 0;
}
