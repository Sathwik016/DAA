#include <algorithm>
#include <iostream>
#include <vector>

int exponentialSearch(const std::vector<int>& values, int target) {
    if (values.empty()) {
        return -1;
    }

    std::size_t bound = 1;
    while (bound < values.size() && values[bound] < target) {
        if (bound > values.size() / 2) {
            bound = values.size();
        } else {
            bound *= 2;
        }
    }

    std::size_t low = bound / 2;
    std::size_t high = std::min(bound, values.size() - 1);
    while (low <= high) {
        const std::size_t middle = low + (high - low) / 2;
        if (values[middle] == target) {
            return static_cast<int>(middle);
        }
        if (values[middle] < target) {
            low = middle + 1;
        } else {
            if (middle == 0) {
                break;
            }
            high = middle - 1;
        }
    }

    return -1;
}

int main() {
    int size;
    std::cout << "Enter the number of sorted elements: ";
    if (!(std::cin >> size) || size < 0) {
        std::cerr << "Invalid array size.\n";
        return 1;
    }

    std::vector<int> values(size);
    std::cout << "Enter the sorted elements: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            std::cerr << "Invalid array value.\n";
            return 1;
        }
    }
    if (!std::is_sorted(values.begin(), values.end())) {
        std::cerr << "Values must be sorted.\n";
        return 1;
    }

    int target;
    std::cout << "Enter the value to search for: ";
    if (!(std::cin >> target)) {
        std::cerr << "Invalid target.\n";
        return 1;
    }

    const int index = exponentialSearch(values, target);
    if (index == -1) {
        std::cout << "Element is not present.\n";
    } else {
        std::cout << "Element is present at index " << index << '\n';
    }
    return 0;
}