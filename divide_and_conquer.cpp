#include <iostream>
#include <vector>

// Recursive function using pointers to pass and update min/max values
void getMinMax(const std::vector<int>& arr, int low, int high, int* min, int* max) {
    // Base Case 1: If there is only one element
    if (low == high) {
        *max = arr[low];
        *min = arr[low];
        return;
    }
    
    // Base Case 2: If there are exactly two elements
    if (high == low + 1) {
        if (arr[low] > arr[high]) {
            *max = arr[low];
            *min = arr[high];
        } else {
            *max = arr[high];
            *min = arr[low];
        }
        return;
    }
    
    int mid = low + (high - low) / 2;

    int leftMin, leftMax;
    int rightMin, rightMax;
    
    
    getMinMax(arr, low, mid, &leftMin, &leftMax);
    getMinMax(arr, mid + 1, high, &rightMin, &rightMax);
    
    *min = (leftMin < rightMin) ? leftMin : rightMin;
    *max = (leftMax > rightMax) ? leftMax : rightMax;
}

int main() {
    int n;
    std::cout << "Enter the number of elements in the array: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "Array size must be positive." << std::endl;
        return 1;
    }

    std::vector<int> arr(n);
    std::cout << "Enter the elements of the array: ";
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    int min, max;
    getMinMax(arr, 0, n - 1, &min, &max);
    
    std::cout << "Minimum element: " << min << std::endl;
    std::cout << "Maximum element: " << max << std::endl;
    
    return 0;
}
