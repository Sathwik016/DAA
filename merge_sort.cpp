#include <iostream>
using namespace std;

void merge(int a[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;
    int *ltemp = new int[n1];
    int *rtemp = new int[n2];

    for (int i = 0; i < n1; i++) {
        ltemp[i] = a[low + i];
    }
    for (int j = 0; j < n2; j++) {
        rtemp[j] = a[mid + 1 + j];
    }

    int i = 0, j = 0, k = low;
    while (i < n1 && j < n2) {
        if (ltemp[i] <= rtemp[j]) {
            a[k++] = ltemp[i++];
        } else {
            a[k++] = rtemp[j++];
        }
    }

    while (i < n1) {
        a[k++] = ltemp[i++];
    }
    while (j < n2) {
        a[k++] = rtemp[j++];
    }

    delete[] ltemp;
    delete[] rtemp;
}

void merge_sort(int a[], int low, int high) {
    if (low >= high) {
        return;
    }

    int mid = low + (high - low) / 2;
    merge_sort(a, low, mid);
    merge_sort(a, mid + 1, high);
    merge(a, low, mid, high);
}

int main() {
    int size;
    cout << "Enter total element count: ";
    cin >> size;

    if (size <= 0 || size > 100) {
        cout << "Invalid size" << endl;
        return 1;
    }

    int a[100];
    cout << "Enter array elements: ";
    for (int i = 0; i < size; i++) {
        cin >> a[i];
    }

    merge_sort(a, 0, size - 1);

    cout << "After sort array elements: ";
    for (int i = 0; i < size; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}