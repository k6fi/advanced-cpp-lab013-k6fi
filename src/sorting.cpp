#include "project/sorting.h"

#include <algorithm>
#include <stdexcept>

std::vector<int> SortingAlgorithms::mergeSort(const std::vector<int>& values) {
      std::vector<int> result = values;

    if (!result.empty()) {
        mergeSortRecursive(result, 0, result.size() - 1);
    }

    return result;
}


std::vector<int> SortingAlgorithms::quickSort(const std::vector<int>& values) {
      std::vector<int> result = values;

    if (!result.empty()) {
        quickSortRecursive(result, 0, static_cast<int>(result.size()) - 1);
    }

    return result;
}


bool SortingAlgorithms::isSorted(const std::vector<int>& values) {
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i - 1] > values[i]) {
            return false;
        }
    }
    return true;
}

void SortingAlgorithms::mergeSortRecursive(std::vector<int>& values, std::size_t left, std::size_t right) {
    
    if (left >= right) {
        return;
    }

    std::size_t mid = left + (right - left) / 2;

    // Recursively sort both halves.
    mergeSortRecursive(values, left, mid);
    mergeSortRecursive(values, mid + 1, right);

    // Combine the sorted halves.
    merge(values, left, mid, right);
}

void SortingAlgorithms::merge(std::vector<int>& values, std::size_t left, std::size_t mid, std::size_t right) {
    std::vector<int> temp;

    std::size_t i = left;
    std::size_t j = mid + 1;

    while (i <= mid && j <= right) {
        if (values[i] <= values[j]) {
            temp.push_back(values[i]);
            ++i;
        } else {
            temp.push_back(values[j]);
            ++j;
        }
    }

    while (i <= mid) {
        temp.push_back(values[i]);
        ++i;
    }

    
    while (j <= right) {
        temp.push_back(values[j]);
        ++j;
    }

    for (std::size_t k = 0; k < temp.size(); ++k) {
        values[left + k] = temp[k];
    }
}


void SortingAlgorithms::quickSortRecursive(std::vector<int>& values, int low, int high) {
     
    if (low >= high) {
        return;
    }

    int pivotIndex = partition(values, low, high);

  
    quickSortRecursive(values, low, pivotIndex - 1);
    quickSortRecursive(values, pivotIndex + 1, high);
}


int SortingAlgorithms::partition(std::vector<int>& values, int low, int high) {

    int pivot = values[high];
    int i = low - 1;

    
    for (int j = low; j < high; ++j) {
        if (values[j] <= pivot) {
            ++i;
            std::swap(values[i], values[j]);
        }
    }

   
    std::swap(values[i + 1], values[high]);

    return i + 1;
}