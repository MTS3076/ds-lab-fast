#include <iostream>
using namespace std;
 
int swapCount = 0;
 
void swapElements(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
    swapCount++;
}
 
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}
 
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
 
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
 
    if (largest != i) {
        swapElements(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}
 
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
}
 
void heapSort(int arr[], int n) {
    buildMaxHeap(arr, n);
    cout << "Array after building Max Heap: ";
    printArray(arr, n);
    cout << endl;
 
    for (int end = n - 1; end > 0; end--) {
        swapElements(arr[0], arr[end]);   /
        heapify(arr, end, 0);             
 
        cout << "After extracting max (heap size " << end << "): ";
        printArray(arr, n);
    }
}
 
int main() {
    int loads[] = {42, 17, 63, 28, 51, 9, 36, 74, 23};
    int n = 9;
 
    cout << "Original array: ";
    printArray(loads, n);
    cout << endl;
 
    heapSort(loads, n);
 
    cout << "\nFinal sorted array: ";
    printArray(loads, n);
    cout << "Total number of swaps: " << swapCount << endl;
    return 0;
}
