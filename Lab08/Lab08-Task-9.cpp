#include <iostream>
using namespace std;
 
const int MAX = 100;
 
struct Request {
    int id;
    int priority;   
    int order;      
};
 
class EmergencyQueue {
private:
    Request heap[MAX];
    int size;
    int arrivalCounter;
 
    
    bool higher(const Request& a, const Request& b) {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.order < b.order;       
    }
 
    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (higher(heap[i], heap[parent])) {
                swap(heap[i], heap[parent]);
                i = parent;
            } else break;
        }
    }
 
    void heapifyDown(int i) {
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, best = i;
            if (left < size && higher(heap[left], heap[best])) best = left;
            if (right < size && higher(heap[right], heap[best])) best = right;
            if (best == i) break;
            swap(heap[i], heap[best]);
            i = best;
        }
    }
 
public:
    EmergencyQueue() : size(0), arrivalCounter(0) {}
 
    bool isEmpty() { return size == 0; }
 
    void insertRequest(int id, int priority) {
        if (size == MAX) {
            cout << "Queue is full." << endl;
            return;
        }
        heap[size].id = id;
        heap[size].priority = priority;
        heap[size].order = arrivalCounter++;
        heapifyUp(size);
        size++;
        cout << "Inserted request ID " << id << " (priority " << priority << ")" << endl;
    }
 
    void removeMostUrgent() {
        if (isEmpty()) {
            cout << "No requests in the queue." << endl;
            return;
        }
        Request top = heap[0];
        heap[0] = heap[size - 1];
        size--;
        if (size > 0) heapifyDown(0);
        cout << "Handling most urgent request: ID " << top.id
             << " (priority " << top.priority << ")" << endl;
    }
 
    void peekMostUrgent() {
        if (isEmpty()) {
            cout << "No requests in the queue." << endl;
            return;
        }
        cout << "Next most urgent request: ID " << heap[0].id
             << " (priority " << heap[0].priority << ")" << endl;
    }
 
    void display() {
        cout << "Heap array [ID:priority]: ";
        for (int i = 0; i < size; i++)
            cout << "[" << heap[i].id << ":" << heap[i].priority << "] ";
        cout << endl;
    }
};
 
int main() {
    EmergencyQueue q;
 
    q.insertRequest(101, 3);
    q.insertRequest(102, 1);
    q.insertRequest(103, 4);
    q.insertRequest(104, 2);
    q.insertRequest(105, 1);   
    q.insertRequest(106, 5);
    q.insertRequest(107, 2);   
    q.display();
 
    cout << endl;
    q.peekMostUrgent();
    q.removeMostUrgent();
    q.removeMostUrgent();
    q.peekMostUrgent();
    q.removeMostUrgent();
    q.display();
 
    cout << endl;
    q.removeMostUrgent();
    q.removeMostUrgent();
    q.removeMostUrgent();
    q.removeMostUrgent();
    q.removeMostUrgent();   
    return 0;
}
