#include<iostream>
using namespace std;

int partition(int a[], int low, int high) {
    int key = low;
    int p = a[key];
    int i = key + 1;
    int j = high;

    while (true) {
        // Bug Fix: Added boundary check (i <= high) to prevent memory access faults
        while (i <= high && a[i] < p) i++;
        // Bug Fix: Added boundary check (j >= low) to prevent memory access faults
        while (j >= low && a[j] > p) j--;

        if (i < j) {
            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
            i++;
            j--;
        } else {
            int temp = a[j];
            a[j] = a[key];
            a[key] = temp;
            break; // Bug Fix: Missing break caused an infinite loop here
        }
    }
    return j;
}

void quicksort(int a[], int low, int high) {
    if (low < high) {
        int pivot = partition(a, low, high);
        // left part
        quicksort(a, low, pivot - 1);
        // right part
        quicksort(a, pivot + 1, high);
    }
}

void printArray(int a[], int size) {
    for (int i = 0; i < size; i++) {
        cout << endl << a[i];
    }
}

int main() {
    // Dynamic memory allocation used here instead of VLA to prevent compiler compilation errors
    int size = 0;
    cout << "Enter size of array";
    if (!(cin >> size) || size < 0) {
        cout << "Invalid size" << endl;
        return 1;
    }
    
    int* a = new int[size]; 

    cout << "Enter elements of array";
    for (int i = 0; i < size; i++) {
        cin >> a[i];
    }

    cout << endl << "Before sorting";
    printArray(a, size);

    quicksort(a, 0, size - 1);

    cout << endl << "After sorting";
    printArray(a, size);

    delete[] a; // Free memory safely
    return 0;
}
