# Sorting Techniques - Complete Guide

## Table of Contents
1. [Bubble Sort](#bubble-sort)
2. [Selection Sort](#selection-sort)
3. [Insertion Sort](#insertion-sort)
4. [Merge Sort](#merge-sort)
5. [Quick Sort](#quick-sort)
6. [Heap Sort](#heap-sort)
7. [Counting Sort](#counting-sort)
8. [Radix Sort](#radix-sort)
9. [Time Complexity Comparison](#time-complexity-comparison)

---

## Bubble Sort

### Kaise Kaam Karta Hai:
- Adjacent elements ko compare karte hain
- Agar order galat hai to swap kar dete hain
- Har pass mein sabse bada element end mein pahunch jata hai
- Simple but slow algorithm

### Time Complexity:
- **Best Case**: O(n) - jab array already sorted ho
- **Average Case**: O(n²)
- **Worst Case**: O(n²)
- **Space Complexity**: O(1)

### Pseudocode:
```
procedure bubbleSort(arr[], n)
    for i = 0 to n-1
        for j = 0 to n-i-2
            if arr[j] > arr[j+1]
                swap(arr[j], arr[j+1])
        end for
    end for
end procedure
```

---

## Selection Sort

### Kaise Kaam Karta Hai:
- Array ko do parts mein divide karte hain: sorted aur unsorted
- Unsorted part se minimum element dhoondte hain
- Use sorted part ke end mein rakh dete hain
- Process repeat karte hain

### Time Complexity:
- **Best Case**: O(n²)
- **Average Case**: O(n²)
- **Worst Case**: O(n²)
- **Space Complexity**: O(1)

### Pseudocode:
```
procedure selectionSort(arr[], n)
    for i = 0 to n-2
        minIndex = i
        for j = i+1 to n-1
            if arr[j] < arr[minIndex]
                minIndex = j
            end if
        end for
        swap(arr[i], arr[minIndex])
    end for
end procedure
```

---

## Insertion Sort

### Kaise Kaam Karta Hai:
- Array ko sorted aur unsorted parts mein divide karte hain
- Unsorted part se ek element lete hain
- Use sorted part mein sahi position par insert karte hain
- Playing cards sort karne jaisa

### Time Complexity:
- **Best Case**: O(n) - already sorted
- **Average Case**: O(n²)
- **Worst Case**: O(n²)
- **Space Complexity**: O(1)

### Pseudocode:
```
procedure insertionSort(arr[], n)
    for i = 1 to n-1
        key = arr[i]
        j = i - 1
        while j >= 0 AND arr[j] > key
            arr[j+1] = arr[j]
            j = j - 1
        end while
        arr[j+1] = key
    end for
end procedure
```

---

## Merge Sort

### Kaise Kaam Karta Hai:
- Divide and Conquer algorithm
- Array ko recursively do halves mein divide karte hain
- Phir sorted manner mein merge karte hain
- Stable sorting algorithm

### Time Complexity:
- **Best Case**: O(n log n)
- **Average Case**: O(n log n)
- **Worst Case**: O(n log n)
- **Space Complexity**: O(n)

### Pseudocode:
```
procedure mergeSort(arr[], left, right)
    if left < right
        mid = (left + right) / 2
        mergeSort(arr, left, mid)
        mergeSort(arr, mid+1, right)
        merge(arr, left, mid, right)
    end if
end procedure

procedure merge(arr[], left, mid, right)
    // Create temporary arrays
    // Copy data to temp arrays
    // Merge temp arrays back into arr[left..right]
end procedure
```

---

## Quick Sort

### Kaise Kaam Karta Hai:
- Divide and Conquer algorithm
- Ek pivot element choose karte hain
- Pivot se chote elements left mein, bade right mein
- Recursively dono parts ko sort karte hain
- Average case mein bahut fast

### Time Complexity:
- **Best Case**: O(n log n)
- **Average Case**: O(n log n)
- **Worst Case**: O(n²) - jab pivot hamesha smallest/largest ho
- **Space Complexity**: O(log n)

### Pseudocode:
```
procedure quickSort(arr[], low, high)
    if low < high
        pivotIndex = partition(arr, low, high)
        quickSort(arr, low, pivotIndex - 1)
        quickSort(arr, pivotIndex + 1, high)
    end if
end procedure

procedure partition(arr[], low, high)
    pivot = arr[high]
    i = low - 1
    for j = low to high-1
        if arr[j] < pivot
            i = i + 1
            swap(arr[i], arr[j])
        end if
    end for
    swap(arr[i+1], arr[high])
    return i + 1
end procedure
```

---

## Heap Sort

### Kaise Kaam Karta Hai:
- Binary heap data structure use karta hai
- Max heap banate hain
- Root (maximum) ko end mein swap karte hain
- Heap size reduce karke heapify karte hain
- In-place sorting algorithm

### Time Complexity:
- **Best Case**: O(n log n)
- **Average Case**: O(n log n)
- **Worst Case**: O(n log n)
- **Space Complexity**: O(1)

### Pseudocode:
```
procedure heapSort(arr[], n)
    // Build max heap
    for i = n/2 - 1 down to 0
        heapify(arr, n, i)
    end for
    
    // Extract elements from heap
    for i = n-1 down to 1
        swap(arr[0], arr[i])
        heapify(arr, i, 0)
    end for
end procedure

procedure heapify(arr[], n, i)
    largest = i
    left = 2*i + 1
    right = 2*i + 2
    
    if left < n AND arr[left] > arr[largest]
        largest = left
    if right < n AND arr[right] > arr[largest]
        largest = right
    
    if largest != i
        swap(arr[i], arr[largest])
        heapify(arr, n, largest)
    end if
end procedure
```

---

## Counting Sort

### Kaise Kaam Karta Hai:
- Non-comparison based sorting
- Elements ki frequency count karte hain
- Cumulative count calculate karte hain
- Elements ko sahi position par place karte hain
- Integers ke liye best, limited range mein

### Time Complexity:
- **Best Case**: O(n + k) where k = range
- **Average Case**: O(n + k)
- **Worst Case**: O(n + k)
- **Space Complexity**: O(k)

### Pseudocode:
```
procedure countingSort(arr[], n)
    // Find maximum element
    max = findMax(arr, n)
    
    // Create count array
    count[0...max] = {0}
    
    // Store count of each element
    for i = 0 to n-1
        count[arr[i]]++
    end for
    
    // Modify count array (cumulative)
    for i = 1 to max
        count[i] += count[i-1]
    end for
    
    // Build output array
    for i = n-1 down to 0
        output[count[arr[i]] - 1] = arr[i]
        count[arr[i]]--
    end for
    
    // Copy output to arr
    for i = 0 to n-1
        arr[i] = output[i]
    end for
end procedure
```

---

## Radix Sort

### Kaise Kaam Karta Hai:
- Non-comparison based sorting
- Digit by digit sort karte hain (least significant se start)
- Counting sort ko subroutine ki tarah use karte hain
- Large numbers ke liye efficient

### Time Complexity:
- **Best Case**: O(d * (n + k)) where d = digits, k = range
- **Average Case**: O(d * (n + k))
- **Worst Case**: O(d * (n + k))
- **Space Complexity**: O(n + k)

### Pseudocode:
```
procedure radixSort(arr[], n)
    max = findMax(arr, n)
    
    // Do counting sort for every digit
    for exp = 1; max/exp > 0; exp *= 10
        countingSortByDigit(arr, n, exp)
    end for
end procedure

procedure countingSortByDigit(arr[], n, exp)
    output[n]
    count[10] = {0}
    
    // Store count of occurrences
    for i = 0 to n-1
        count[(arr[i]/exp) % 10]++
    end for
    
    // Change count[i] to actual position
    for i = 1 to 9
        count[i] += count[i-1]
    end for
    
    // Build output array
    for i = n-1 down to 0
        digit = (arr[i]/exp) % 10
        output[count[digit] - 1] = arr[i]
        count[digit]--
    end for
    
    // Copy to original array
    for i = 0 to n-1
        arr[i] = output[i]
    end for
end procedure
```

---

## Time Complexity Comparison

| Algorithm | Best Case | Average Case | Worst Case | Space | Stable |
|-----------|-----------|--------------|------------|-------|--------|
| Bubble Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) | No |
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | O(log n) | No |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) | No |
| Counting Sort | O(n + k) | O(n + k) | O(n + k) | O(k) | Yes |
| Radix Sort | O(d(n + k)) | O(d(n + k)) | O(d(n + k)) | O(n + k) | Yes |

---

## Kab Kaunsa Algorithm Use Karein?

1. **Small Arrays (n < 10)**: Insertion Sort
2. **Nearly Sorted Data**: Insertion Sort, Bubble Sort
3. **Large Arrays, General Purpose**: Quick Sort, Merge Sort
4. **Guaranteed O(n log n)**: Merge Sort, Heap Sort
5. **Limited Range Integers**: Counting Sort, Radix Sort
6. **Stability Required**: Merge Sort, Counting Sort
7. **Memory Constraint**: Heap Sort, Quick Sort (in-place)
8. **Linked Lists**: Merge Sort
