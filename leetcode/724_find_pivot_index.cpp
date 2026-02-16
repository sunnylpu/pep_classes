/*
Problem: Find Pivot Index
Link: https://leetcode.com/problems/find-pivot-index/
Difficulty: Easy

Description:
Given an array of integers nums, calculate the pivot index of this array.

The pivot index is the index where the sum of all the numbers strictly to the
left of the index is equal to the sum of all the numbers strictly to the right
of the index.

If the index is on the left edge of the array, then the left sum is 0 because
there are no elements to the left. This also applies to the right edge of the
array.

Return the leftmost pivot index. If no such index exists, return -1.

Example 1:
Input: nums = [1,7,3,6,5,6]
Output: 3
Explanation:
Left sum = nums[0] + nums[1] + nums[2] = 1 + 7 + 3 = 11
Right sum = nums[4] + nums[5] = 5 + 6 = 11

Example 2:
Input: nums = [1,2,3]
Output: -1
Explanation: There is no index that satisfies the conditions.

Example 3:
Input: nums = [2,1,-1]
Output: 0
Explanation:
Left sum = 0 (no elements to the left of index 0)
Right sum = nums[1] + nums[2] = 1 + -1 = 0

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Array diya gaya hai integers ka
- Pivot index dhoondhna hai jahan:
  - Left side ka sum == Right side ka sum
  - Pivot element ko include nahi karna
- Agar multiple pivots hain, leftmost return karo
- Agar koi pivot nahi, return -1

Example samajhte hain:
nums = [1, 7, 3, 6, 5, 6]
        0  1  2  3  4  5

Index 3 check karte hain:
Left sum = 1 + 7 + 3 = 11
Right sum = 5 + 6 = 11
Equal! So pivot = 3 ✓

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Check every index
1. Har index ke liye:
   - Left sum calculate karo (0 to i-1)
   - Right sum calculate karo (i+1 to n-1)
   - Compare karo
2. Agar equal mile, return index
3. Koi nahi mila toh return -1

Pseudocode:
for i = 0 to n-1:
    left_sum = sum(nums[0..i-1])
    right_sum = sum(nums[i+1..n-1])
    if left_sum == right_sum:
        return i
return -1

Problem with this:
- Time Complexity: O(n²)
  - n indices check karne hain
  - Har index pe O(n) sum calculation
- Can we do better? YES!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Total sum = left_sum + pivot + right_sum
2. Agar left_sum == right_sum, toh:
   - total_sum = left_sum + pivot + left_sum
   - total_sum = 2 * left_sum + pivot
   - left_sum = (total_sum - pivot) / 2

3. Better formula:
   - left_sum + right_sum = total_sum - nums[i]
   - Agar left_sum == right_sum:
   - 2 * left_sum = total_sum - nums[i]
   - left_sum = (total_sum - nums[i]) / 2

Aha Moment! 💡
- Pehle total sum calculate karo: O(n)
- Phir ek pass mein left_sum track karte jao
- Har index pe check: left_sum == right_sum
- right_sum = total_sum - left_sum - nums[i]

STEP 4: PREFIX SUM APPROACH (OPTIMAL)
--------------------------------------
Optimal approach using running sum:

1. Calculate total_sum of array
2. Initialize left_sum = 0
3. For each index i:
   - right_sum = total_sum - left_sum - nums[i]
   - If left_sum == right_sum: return i
   - Add nums[i] to left_sum
4. Return -1 if no pivot found

Why this works?
- At each index, we know:
  - left_sum (running sum so far)
  - right_sum (total - left - current)
- Single pass after calculating total
- O(n) time!

STEP 5: EDGE CASES SOCHNA
--------------------------
- Single element: [1] → index 0 (left=0, right=0)
- Two elements: [1,2] → -1 (no valid pivot)
- Pivot at start: [0,1,1] → index 0
- Pivot at end: [1,1,0] → index 2
- Negative numbers: [2,1,-1] → index 0
- All zeros: [0,0,0] → index 0
- No pivot: [1,2,3] → -1

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums = [1, 7, 3, 6, 5, 6]
Indices:         0  1  2  3  4  5

Step 1: Calculate Total Sum
----------------------------
total_sum = 1 + 7 + 3 + 6 + 5 + 6 = 28

Step 2: Initialize
------------------
left_sum = 0

Step 3: Iterate through array
------------------------------

i = 0: nums[0] = 1
-------------------
right_sum = total_sum - left_sum - nums[0]
          = 28 - 0 - 1 = 27

Check: left_sum (0) == right_sum (27)? No

Update: left_sum = 0 + 1 = 1

i = 1: nums[1] = 7
-------------------
right_sum = 28 - 1 - 7 = 20

Check: left_sum (1) == right_sum (20)? No

Update: left_sum = 1 + 7 = 8

i = 2: nums[2] = 3
-------------------
right_sum = 28 - 8 - 3 = 17

Check: left_sum (8) == right_sum (17)? No

Update: left_sum = 8 + 3 = 11

i = 3: nums[3] = 6
-------------------
right_sum = 28 - 11 - 6 = 11

Check: left_sum (11) == right_sum (11)? YES! ✓

Return: 3

Answer: 3 ✓

Visual Verification:
[1, 7, 3] | 6 | [5, 6]
   11     | 6 |   11
Left = Right ✓

================================================================================
ANOTHER DRY RUN: nums = [2, 1, -1]
================================================================================

Step 1: Total Sum
-----------------
total_sum = 2 + 1 + (-1) = 2

Step 2: Initialize
------------------
left_sum = 0

Step 3: Iterate
---------------

i = 0: nums[0] = 2
-------------------
right_sum = 2 - 0 - 2 = 0

Check: left_sum (0) == right_sum (0)? YES! ✓

Return: 0

Visual:
[] | 2 | [1, -1]
 0 | 2 |    0
Left = Right ✓

================================================================================
VISUAL REPRESENTATION
================================================================================

Example: [1, 7, 3, 6, 5, 6]

At each index, we check:
Left Sum | Pivot | Right Sum

Index 0:
    0    |   1   | 7+3+6+5+6 = 27  ✗

Index 1:
    1    |   7   | 3+6+5+6 = 20    ✗

Index 2:
   1+7   |   3   | 6+5+6 = 17      ✗

Index 3:
  1+7+3  |   6   | 5+6 = 11        ✓ FOUND!
   11    |   6   |   11

Pattern:
--------
left_sum starts at 0
For each position:
  - Calculate right_sum = total - left - current
  - Check if left == right
  - Add current to left for next iteration

================================================================================
WHY THIS IS BETTER THAN BRUTE FORCE
================================================================================

Brute Force:
for i in range(n):
    left_sum = sum(nums[0:i])      # O(n)
    right_sum = sum(nums[i+1:n])   # O(n)
    if left_sum == right_sum:
        return i

Time: O(n²) - for each of n indices, calculate O(n) sums

Optimized:
total = sum(nums)                   # O(n) once
left_sum = 0
for i in range(n):                  # O(n)
    right_sum = total - left - nums[i]  # O(1)
    if left_sum == right_sum:
        return i
    left_sum += nums[i]

Time: O(n) - single pass after calculating total

Space: O(1) - only using variables

Improvement: O(n²) → O(n) 🚀

Time Complexity: O(n)
- Calculate total sum: O(n)
- Single pass to find pivot: O(n)
- Total: O(n)

Space Complexity: O(1)
- Only using variables (total_sum, left_sum, right_sum)
*/

#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
  int pivotIndex(vector<int> &nums) {
    // Calculate total sum
    int total_sum = accumulate(nums.begin(), nums.end(), 0);

    int left_sum = 0;

    // Check each index
    for (int i = 0; i < nums.size(); i++) {
      // Calculate right sum
      int right_sum = total_sum - left_sum - nums[i];

      // Check if pivot
      if (left_sum == right_sum) {
        return i;
      }

      // Update left sum for next iteration
      left_sum += nums[i];
    }

    return -1; // No pivot found
  }
};

void printArray(vector<int> &arr) {
  cout << "[";
  for (int i = 0; i < arr.size(); i++) {
    cout << arr[i];
    if (i < arr.size() - 1)
      cout << ",";
  }
  cout << "]";
}

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: nums = [1,7,3,6,5,6]" << endl;
  vector<int> nums1 = {1, 7, 3, 6, 5, 6};
  cout << "Input: ";
  printArray(nums1);
  cout << endl;
  cout << "Output: " << sol.pivotIndex(nums1) << endl;
  cout << "Expected: 3" << endl;
  cout << "Explanation: Left sum = 11, Right sum = 11" << endl << endl;

  // Test case 2
  cout << "Test 2: nums = [1,2,3]" << endl;
  vector<int> nums2 = {1, 2, 3};
  cout << "Input: ";
  printArray(nums2);
  cout << endl;
  cout << "Output: " << sol.pivotIndex(nums2) << endl;
  cout << "Expected: -1" << endl;
  cout << "Explanation: No pivot exists" << endl << endl;

  // Test case 3
  cout << "Test 3: nums = [2,1,-1]" << endl;
  vector<int> nums3 = {2, 1, -1};
  cout << "Input: ";
  printArray(nums3);
  cout << endl;
  cout << "Output: " << sol.pivotIndex(nums3) << endl;
  cout << "Expected: 0" << endl;
  cout << "Explanation: Left sum = 0, Right sum = 0" << endl << endl;

  // Test case 4 - Single element
  cout << "Test 4: nums = [5]" << endl;
  vector<int> nums4 = {5};
  cout << "Input: ";
  printArray(nums4);
  cout << endl;
  cout << "Output: " << sol.pivotIndex(nums4) << endl;
  cout << "Expected: 0" << endl;
  cout << "Explanation: Left = 0, Right = 0" << endl << endl;

  // Test case 5 - All zeros
  cout << "Test 5: nums = [0,0,0]" << endl;
  vector<int> nums5 = {0, 0, 0};
  cout << "Input: ";
  printArray(nums5);
  cout << endl;
  cout << "Output: " << sol.pivotIndex(nums5) << endl;
  cout << "Expected: 0 (leftmost pivot)" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Prefix Sum pattern - maintain running sum
2. Formula: right_sum = total_sum - left_sum - nums[i]
3. Single pass solution after calculating total
4. O(n) time, O(1) space
5. Return leftmost pivot (first match)

COMMON MISTAKES TO AVOID:
-------------------------
1. Calculating left/right sums repeatedly (O(n²))
2. Including pivot element in left or right sum
3. Not handling edge cases (single element, all zeros)
4. Forgetting to return leftmost pivot
5. Integer overflow (use long if needed for large arrays)

SIMILAR PROBLEMS:
-----------------
- LeetCode 560: Subarray Sum Equals K
- LeetCode 525: Contiguous Array
- LeetCode 1991: Find the Middle Index in Array (same problem)
- LeetCode 303: Range Sum Query - Immutable
- LeetCode 238: Product of Array Except Self

PREFIX SUM PATTERN:
-------------------
Common pattern for array problems:
1. Calculate total/prefix sum
2. Maintain running sum
3. Use formula to get other parts
4. Single pass solution

Applications:
- Range sum queries
- Subarray problems
- Equilibrium/pivot finding
- Balance point problems
*/
