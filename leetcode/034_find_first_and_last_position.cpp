/*
Problem: Find First and Last Position of Element in Sorted Array
Link:
https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
Difficulty: Medium

Description:
Given an array of integers nums sorted in non-decreasing order, find the
starting and ending position of a given target value.

If target is not found in the array, return [-1, -1].

You must write an algorithm with O(log n) runtime complexity.

Example 1:
Input: nums = [5,7,7,8,8,10], target = 8
Output: [3,4]

Example 2:
Input: nums = [5,7,7,8,8,10], target = 6
Output: [-1,-1]

Example 3:
Input: nums = [], target = 0
Output: [-1,-1]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Sorted array diya gaya hai (non-decreasing order)
- Target element ka first aur last position dhoondhna hai
- Agar target nahi mila toh [-1, -1] return karo
- Important: O(log n) time complexity chahiye (not O(n)!)

Example samajhte hain:
nums = [5, 7, 7, 8, 8, 10], target = 8
         0  1  2  3  4  5
                   ↑  ↑
                first last
Answer: [3, 4]

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Linear Search
1. Array ko left se right traverse karo
2. Jab pehli baar target mile, first position note karo
3. Continue karte raho, last position update karte raho
4. Return [first, last]

Pseudocode:
first = -1, last = -1
for i = 0 to n-1:
    if nums[i] == target:
        if first == -1: first = i
        last = i

Problem with this:
- Time Complexity: O(n) - poora array traverse karna padega
- Problem says O(log n) chahiye!
- Sorted array ka advantage nahi le rahe

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Array SORTED hai
2. O(log n) complexity → Binary Search!
3. Hume do positions chahiye: first aur last
4. Binary search ko modify kar sakte hain

Aha Moment! 💡
- Binary search use karo TWO TIMES:
  1. First occurrence dhoondhne ke liye (leftmost)
  2. Last occurrence dhoondhne ke liye (rightmost)
- Dono baar binary search, different conditions ke saath

STEP 4: BINARY SEARCH APPROACH (OPTIMAL)
-----------------------------------------
Two Binary Searches:

Binary Search 1: Find FIRST occurrence (leftmost)
- Jab target mile, right ko mid pe le aao (left side explore karo)
- Continue until left == right

Binary Search 2: Find LAST occurrence (rightmost)
- Jab target mile, left ko mid+1 pe le jao (right side explore karo)
- Continue until left == right

Why this works?
- First occurrence: Hume leftmost position chahiye
  → Target milne ke baad bhi left side check karo
- Last occurrence: Hume rightmost position chahiye
  → Target milne ke baad bhi right side check karo

Alternative: Find any occurrence, then expand
- But two binary searches is cleaner and guaranteed O(log n)

STEP 5: EDGE CASES SOCHNA
--------------------------
- Empty array: [] → [-1, -1]
- Target not found: [1,2,3], target=5 → [-1, -1]
- Single element match: [1], target=1 → [0, 0]
- All elements same: [8,8,8,8], target=8 → [0, 3]
- Target at start: [8,8,9,10], target=8 → [0, 1]
- Target at end: [5,7,8,8], target=8 → [2, 3]
- Single occurrence: [5,7,8,9], target=8 → [2, 2]

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums = [5, 7, 7, 8, 8, 10], target = 8
Indices:         0  1  2  3  4  5

PART 1: Find FIRST occurrence (leftmost 8)
-------------------------------------------

Initial State:
left = 0, right = 5

Iteration 1:
------------
mid = 0 + (5-0)/2 = 2
nums[2] = 7
7 < 8 → target is on right side
left = mid + 1 = 3

State: left = 3, right = 5
Array: [5, 7, 7, 8, 8, 10]
                   ↑     ↑
                 left  right

Iteration 2:
------------
mid = 3 + (5-3)/2 = 4
nums[4] = 8
8 == 8 → Found! But we want FIRST occurrence
So check left side: right = mid = 4

State: left = 3, right = 4
Array: [5, 7, 7, 8, 8, 10]
                   ↑  ↑
                 left right

Iteration 3:
------------
mid = 3 + (4-3)/2 = 3
nums[3] = 8
8 == 8 → Found! Check left side
right = mid = 3

State: left = 3, right = 3

Loop ends (left == right)
First occurrence: 3 ✓

PART 2: Find LAST occurrence (rightmost 8)
-------------------------------------------

Initial State:
left = 0, right = 5

Iteration 1:
------------
mid = 0 + (5-0)/2 = 2
nums[2] = 7
7 < 8 → target is on right
left = mid + 1 = 3

State: left = 3, right = 5

Iteration 2:
------------
mid = 3 + (5-3)/2 = 4
nums[4] = 8
8 == 8 → Found! But we want LAST occurrence
So check right side: left = mid + 1 = 5

State: left = 5, right = 5

Loop ends (left == right)
But nums[5] = 10 ≠ 8

Need to check: left - 1 = 4
nums[4] = 8 ✓
Last occurrence: 4 ✓

Final Answer: [3, 4] ✓

================================================================================
ANOTHER DRY RUN: Target not found
================================================================================

Example: nums = [5, 7, 7, 8, 8, 10], target = 6

Find FIRST occurrence:
----------------------
left = 0, right = 5

mid = 2, nums[2] = 7 > 6
right = 2

mid = 1, nums[1] = 7 > 6
right = 1

mid = 0, nums[0] = 5 < 6
left = 1

left == right = 1
nums[1] = 7 ≠ 6

Not found! Return [-1, -1] ✓

================================================================================
VISUAL REPRESENTATION
================================================================================

Finding FIRST occurrence (leftmost):
------------------------------------
[5, 7, 7, 8, 8, 10]  target = 8
 L           M     R  → nums[M]=7 < 8, move left
          L  M     R  → nums[M]=8 == 8, check left side
          L  R        → nums[L]=8, found first!
          ↑
        first

Finding LAST occurrence (rightmost):
------------------------------------
[5, 7, 7, 8, 8, 10]  target = 8
 L           M     R  → nums[M]=7 < 8, move left
          L  M     R  → nums[M]=8 == 8, check right side
             L     R  → nums[L]=10 ≠ 8, go back
                ↑
              last

Pattern:
--------
For FIRST: When found, continue searching LEFT
For LAST: When found, continue searching RIGHT

================================================================================
BINARY SEARCH VARIANTS
================================================================================

Standard Binary Search:
- Find ANY occurrence
- When found, return immediately

Lower Bound (First occurrence):
- Find LEFTMOST occurrence
- When found, continue searching left
- Condition: nums[mid] >= target → right = mid

Upper Bound (Last occurrence):
- Find RIGHTMOST occurrence
- When found, continue searching right
- Condition: nums[mid] <= target → left = mid + 1

This problem uses BOTH variants!

Time Complexity: O(log n)
- Two binary searches
- Each is O(log n)
- Total: O(log n) + O(log n) = O(log n)

Space Complexity: O(1)
- Only using pointers (left, right, mid)
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> searchRange(vector<int> &nums, int target) {
    if (nums.empty())
      return {-1, -1};

    int first = findFirst(nums, target);
    if (first == -1)
      return {-1, -1}; // Target not found

    int last = findLast(nums, target);
    return {first, last};
  }

private:
  // Find first (leftmost) occurrence
  int findFirst(vector<int> &nums, int target) {
    int left = 0, right = nums.size() - 1;
    int result = -1;

    while (left <= right) {
      int mid = left + (right - left) / 2;

      if (nums[mid] == target) {
        result = mid; // Found, but continue searching left
        right = mid - 1;
      } else if (nums[mid] < target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }

    return result;
  }

  // Find last (rightmost) occurrence
  int findLast(vector<int> &nums, int target) {
    int left = 0, right = nums.size() - 1;
    int result = -1;

    while (left <= right) {
      int mid = left + (right - left) / 2;

      if (nums[mid] == target) {
        result = mid; // Found, but continue searching right
        left = mid + 1;
      } else if (nums[mid] < target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }

    return result;
  }
};

void printResult(vector<int> &result) {
  cout << "[" << result[0] << "," << result[1] << "]";
}

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: nums = [5,7,7,8,8,10], target = 8" << endl;
  vector<int> nums1 = {5, 7, 7, 8, 8, 10};
  vector<int> result1 = sol.searchRange(nums1, 8);
  cout << "Output: ";
  printResult(result1);
  cout << " (Expected: [3,4])" << endl << endl;

  // Test case 2
  cout << "Test 2: nums = [5,7,7,8,8,10], target = 6" << endl;
  vector<int> nums2 = {5, 7, 7, 8, 8, 10};
  vector<int> result2 = sol.searchRange(nums2, 6);
  cout << "Output: ";
  printResult(result2);
  cout << " (Expected: [-1,-1])" << endl << endl;

  // Test case 3
  cout << "Test 3: nums = [], target = 0" << endl;
  vector<int> nums3 = {};
  vector<int> result3 = sol.searchRange(nums3, 0);
  cout << "Output: ";
  printResult(result3);
  cout << " (Expected: [-1,-1])" << endl << endl;

  // Test case 4 - Single occurrence
  cout << "Test 4: nums = [1,2,3,4,5], target = 3" << endl;
  vector<int> nums4 = {1, 2, 3, 4, 5};
  vector<int> result4 = sol.searchRange(nums4, 3);
  cout << "Output: ";
  printResult(result4);
  cout << " (Expected: [2,2])" << endl << endl;

  // Test case 5 - All same
  cout << "Test 5: nums = [8,8,8,8], target = 8" << endl;
  vector<int> nums5 = {8, 8, 8, 8};
  vector<int> result5 = sol.searchRange(nums5, 8);
  cout << "Output: ";
  printResult(result5);
  cout << " (Expected: [0,3])" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Sorted array + O(log n) → Binary Search
2. Two binary searches: one for first, one for last
3. First occurrence: continue searching left when found
4. Last occurrence: continue searching right when found
5. Lower bound and upper bound variants

COMMON MISTAKES TO AVOID:
-------------------------
1. Using linear search O(n) instead of binary search
2. Not handling the case when target is not found
3. Incorrect boundary conditions in binary search
4. Forgetting to continue searching after finding target
5. Integer overflow in mid calculation (use left + (right-left)/2)

SIMILAR PROBLEMS:
-----------------
- LeetCode 278: First Bad Version (find first occurrence)
- LeetCode 35: Search Insert Position
- LeetCode 704: Binary Search
- LeetCode 33: Search in Rotated Sorted Array
- LeetCode 81: Search in Rotated Sorted Array II

BINARY SEARCH PATTERNS:
-----------------------
1. Find ANY: Return when found
2. Find FIRST: Continue left when found (lower bound)
3. Find LAST: Continue right when found (upper bound)
4. Find INSERT POSITION: Track where to insert

This problem uses patterns 2 and 3!
*/
