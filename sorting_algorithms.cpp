#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ==================== BUBBLE SORT ====================
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // Optimization: agar koi swap nahi hua to sorted hai
    }
}

// ==================== SELECTION SORT ====================
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

// ==================== INSERTION SORT ====================
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ==================== MERGE SORT ====================
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<int> L(n1), R(n2);
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ==================== QUICK SORT ====================
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ==================== HEAP SORT ====================
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest])
        largest = left;
    
    if (right < n && arr[right] > arr[largest])
        largest = right;
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    
    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    
    // Extract elements from heap one by one
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// ==================== COUNTING SORT ====================
void countingSort(vector<int>& arr) {
    if (arr.empty()) return;
    
    int maxElement = *max_element(arr.begin(), arr.end());
    int minElement = *min_element(arr.begin(), arr.end());
    int range = maxElement - minElement + 1;
    
    vector<int> count(range, 0);
    vector<int> output(arr.size());
    
    // Store count of each element
    for (int i = 0; i < arr.size(); i++)
        count[arr[i] - minElement]++;
    
    // Change count[i] to actual position
    for (int i = 1; i < range; i++)
        count[i] += count[i - 1];
    
    // Build output array
    for (int i = arr.size() - 1; i >= 0; i--) {
        output[count[arr[i] - minElement] - 1] = arr[i];
        count[arr[i] - minElement]--;
    }
    
    // Copy output to arr
    for (int i = 0; i < arr.size(); i++)
        arr[i] = output[i];
}

// ==================== RADIX SORT ====================
int getMax(vector<int>& arr) {
    return *max_element(arr.begin(), arr.end());
}

void countingSortForRadix(vector<int>& arr, int exp) {
    int n = arr.size();
    vector<int> output(n);
    vector<int> count(10, 0);
    
    for (int i = 0; i < n; i++)
        count[(arr[i] / exp) % 10]++;
    
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];
    
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }
    
    for (int i = 0; i < n; i++)
        arr[i] = output[i];
}

void radixSort(vector<int>& arr) {
    int maxElement = getMax(arr);
    
    for (int exp = 1; maxElement / exp > 0; exp *= 10)
        countingSortForRadix(arr, exp);
}

// ==================== UTILITY FUNCTIONS ====================
void printArray(const vector<int>& arr) {
    for (int num : arr)
        cout << num << " ";
    cout << endl;
}

// ==================== MAIN FUNCTION ====================
int main() {
    // Test array
    vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
    
    cout << "Original Array: ";
    printArray(arr);
    cout << "\n";
    
    // Test Bubble Sort
    vector<int> arr1 = arr;
    bubbleSort(arr1);
    cout << "Bubble Sort: ";
    printArray(arr1);
    
    // Test Selection Sort
    vector<int> arr2 = arr;
    selectionSort(arr2);
    cout << "Selection Sort: ";
    printArray(arr2);
    
    // Test Insertion Sort
    vector<int> arr3 = arr;
    insertionSort(arr3);
    cout << "Insertion Sort: ";
    printArray(arr3);
    
    // Test Merge Sort
    vector<int> arr4 = arr;
    mergeSort(arr4, 0, arr4.size() - 1);
    cout << "Merge Sort: ";
    printArray(arr4);
    
    // Test Quick Sort
    vector<int> arr5 = arr;
    quickSort(arr5, 0, arr5.size() - 1);
    cout << "Quick Sort: ";
    printArray(arr5);
    
    // Test Heap Sort
    vector<int> arr6 = arr;
    heapSort(arr6);
    cout << "Heap Sort: ";
    printArray(arr6);
    
    // Test Counting Sort
    vector<int> arr7 = arr;
    countingSort(arr7);
    cout << "Counting Sort: ";
    printArray(arr7);
    
    // Test Radix Sort
    vector<int> arr8 = arr;
    radixSort(arr8);
    cout << "Radix Sort: ";
    printArray(arr8);
    
    return 0;
}
