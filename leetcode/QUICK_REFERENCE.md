# LeetCode Quick Reference

## How to Use This Folder

Each solution file contains:
- **Problem description** and link
- **Difficulty level**
- **Time & Space complexity**
- **Complete working solution**
- **Test cases in main()**

## Compile and Run

```bash
# Compile any solution
g++ -std=c++17 <filename>.cpp -o <output_name>

# Run
./<output_name>

# Example
g++ -std=c++17 001_two_sum.cpp -o two_sum && ./two_sum
```

## Problems by Topic

### Arrays & Hash Tables
- 001: Two Sum (Easy) - Hash map for O(n) lookup
- 015: 3Sum (Medium) - Two pointers with sorting
- 121: Best Time to Buy and Sell Stock (Easy) - Single pass tracking
- 238: Product of Array Except Self (Medium) - Prefix/suffix products

### Two Pointers
- 011: Container With Most Water (Medium) - Greedy two pointers
- 015: 3Sum (Medium) - Sorted array with two pointers

### Sliding Window
- 003: Longest Substring Without Repeating Characters (Medium) - Expanding window with hash set

### Stack
- 020: Valid Parentheses (Easy) - Stack for matching pairs

## Key Patterns

### 1. Hash Map Pattern (Two Sum)
```cpp
unordered_map<int, int> mp;
for (int i = 0; i < n; i++) {
    if (mp.find(target - nums[i]) != mp.end()) {
        // Found pair
    }
    mp[nums[i]] = i;
}
```

### 2. Two Pointers Pattern (3Sum)
```cpp
sort(nums.begin(), nums.end());
for (int i = 0; i < n; i++) {
    int left = i + 1, right = n - 1;
    while (left < right) {
        // Check sum and move pointers
    }
}
```

### 3. Sliding Window Pattern
```cpp
int left = 0;
for (int right = 0; right < n; right++) {
    // Expand window
    while (/* condition violated */) {
        // Shrink window
        left++;
    }
    // Update result
}
```

### 4. Prefix/Suffix Pattern
```cpp
// Left pass
for (int i = 0; i < n; i++) {
    result[i] = leftProduct;
    leftProduct *= nums[i];
}
// Right pass
for (int i = n-1; i >= 0; i--) {
    result[i] *= rightProduct;
    rightProduct *= nums[i];
}
```

## Tips for LeetCode

1. **Read carefully** - Understand constraints and edge cases
2. **Start simple** - Brute force first, then optimize
3. **Draw examples** - Visualize the problem
4. **Test edge cases** - Empty arrays, single elements, duplicates
5. **Analyze complexity** - Always mention time and space complexity
6. **Use STL** - Leverage C++ standard library (vector, map, set, etc.)

## Common Time Complexities

- O(1) - Hash table lookup
- O(log n) - Binary search
- O(n) - Single pass
- O(n log n) - Sorting
- O(n²) - Nested loops
- O(2ⁿ) - Recursive backtracking

## Useful C++ STL

```cpp
#include <vector>          // Dynamic arrays
#include <unordered_map>   // Hash tables
#include <unordered_set>   // Hash sets
#include <stack>           // LIFO
#include <queue>           // FIFO, priority queue
#include <algorithm>       // sort, binary_search, etc.
```
