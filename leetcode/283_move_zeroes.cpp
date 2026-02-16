/*
Problem: Move Zeroes
Link: https://leetcode.com/problems/move-zeroes/
Difficulty: Easy

Description:
Given an integer array nums, move all 0's to the end of it while maintaining
the relative order of the non-zero elements.

Note: You must do this in-place without making a copy of the array.

Example 1:
Input: nums = [0,1,0,3,12]
Output: [1,3,12,0,0]

Example 2:
Input: nums = [0]
Output: [0]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Ek array diya gaya hai jisme 0s aur non-zero numbers hain
- Saare 0s ko end mein move karna hai
- Non-zero elements ka order same rehna chahiye (relative order maintain)
- IN-PLACE karna hai (extra array nahi bana sakte)
- Example: [0,1,0,3,12] → [1,3,12,0,0]

Key Points:
- 0s end mein
- Non-zeros pehle (same order mein)
- No extra space (in-place)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach 1: Using extra array
1. Ek naya array banao
2. Pehle saare non-zero elements copy karo
3. Phir saare zeros add karo
4. Original array mein copy kar do

Pseudocode:
temp = []
for each num in nums:
    if num != 0:
        temp.add(num)
for remaining positions:
    temp.add(0)
copy temp to nums

Problem with this:
- Space Complexity: O(n) - extra array
- Problem says "in-place" - no extra space allowed!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume non-zeros ko aage laana hai (in order)
2. Zeros automatically end mein chale jayenge
3. Two Pointer technique use kar sakte hain!

Aha Moment! 💡
- Ek pointer non-zero position track kare
- Dusra pointer array traverse kare
- Jab non-zero mile, usko non-zero position pe rakho
- Baaki positions mein 0 fill kar do

STEP 4: TWO POINTER APPROACH (OPTIMAL)
---------------------------------------
Optimal approach using Two Pointers:

Approach 1: Snowball Method
1. left pointer = position for next non-zero element (starts at 0)
2. right pointer = traverse the array
3. Jab right pointer pe non-zero mile:
   - Swap nums[left] and nums[right]
   - left++
4. End mein saare non-zeros left side pe honge

Approach 2: Fill Method (Even simpler!)
1. left = 0 (position for next non-zero)
2. Traverse array:
   - Agar non-zero mila, nums[left++] = num
3. Remaining positions mein 0 fill karo

Why Two Pointers?
- left tracks where to place next non-zero
- right/i traverses to find non-zeros
- In-place operation
- Single pass

STEP 5: EDGE CASES SOCHNA
--------------------------
- All zeros: [0,0,0] → [0,0,0]
- No zeros: [1,2,3] → [1,2,3]
- Single element: [0] → [0] or [1] → [1]
- All zeros except one: [0,0,1,0] → [1,0,0,0]
- Zeros at start: [0,0,1,2] → [1,2,0,0]
- Zeros at end: [1,2,0,0] → [1,2,0,0] (already correct)

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums = [0, 1, 0, 3, 12]

Method: Two Pointer (Swap approach)
-----------------------------------

Initial State:
--------------
nums = [0, 1, 0, 3, 12]
left = 0 (position for next non-zero)
right = 0 (current position)

Iteration 1: right = 0
-----------------------
nums[0] = 0 (zero hai)
Skip (don't swap)
left = 0, right = 1

Array: [0, 1, 0, 3, 12]
        ↑  ↑
      left right

Iteration 2: right = 1
-----------------------
nums[1] = 1 (non-zero!)
Swap nums[left] and nums[right]
Swap nums[0] and nums[1]
nums = [1, 0, 0, 3, 12]
left = 1, right = 2

Array: [1, 0, 0, 3, 12]
           ↑  ↑
         left right

Iteration 3: right = 2
-----------------------
nums[2] = 0 (zero hai)
Skip
left = 1, right = 3

Array: [1, 0, 0, 3, 12]
           ↑     ↑
         left  right

Iteration 4: right = 3
-----------------------
nums[3] = 3 (non-zero!)
Swap nums[left] and nums[right]
Swap nums[1] and nums[3]
nums = [1, 3, 0, 0, 12]
left = 2, right = 4

Array: [1, 3, 0, 0, 12]
              ↑     ↑
            left  right

Iteration 5: right = 4
-----------------------
nums[4] = 12 (non-zero!)
Swap nums[left] and nums[right]
Swap nums[2] and nums[4]
nums = [1, 3, 12, 0, 0]
left = 3, right = 5

Array: [1, 3, 12, 0, 0]
                 ↑
               left

Loop ends (right = 5 >= array size)

Final Result: [1, 3, 12, 0, 0] ✓

================================================================================
ANOTHER DRY RUN: Fill Method (Simpler!)
================================================================================

Example: nums = [0, 1, 0, 3, 12]

Step 1: Place all non-zeros at the beginning
---------------------------------------------

left = 0 (next position for non-zero)

i = 0: nums[0] = 0 → skip
i = 1: nums[1] = 1 → nums[left++] = 1
       nums[0] = 1, left = 1
       Array: [1, 1, 0, 3, 12]

i = 2: nums[2] = 0 → skip

i = 3: nums[3] = 3 → nums[left++] = 3
       nums[1] = 3, left = 2
       Array: [1, 3, 0, 3, 12]

i = 4: nums[4] = 12 → nums[left++] = 12
       nums[2] = 12, left = 3
       Array: [1, 3, 12, 3, 12]

After first pass:
Array: [1, 3, 12, 3, 12]
left = 3

Step 2: Fill remaining positions with 0
----------------------------------------
From index 3 to end, fill with 0:
nums[3] = 0
nums[4] = 0

Final Array: [1, 3, 12, 0, 0] ✓

This method is cleaner and easier to understand!

================================================================================
VISUAL REPRESENTATION
================================================================================

Original: [0, 1, 0, 3, 12]

Step-by-step transformation:
[0, 1, 0, 3, 12]  → Start
 ↑
[1, 0, 0, 3, 12]  → Move 1 to front
    ↑
[1, 3, 0, 0, 12]  → Move 3 to position 1
       ↑
[1, 3, 12, 0, 0]  → Move 12 to position 2
          ↑  ↑
       zeros at end

Pattern:
Non-zeros: [1, 3, 12] → placed at indices [0, 1, 2]
Zeros: [0, 0] → placed at indices [3, 4]

================================================================================
WHY TWO POINTERS WORKS?
================================================================================

Invariant (Loop ke har step pe true):
- [0 to left-1]: All non-zero elements (in order)
- [left to right-1]: All zeros
- [right to end]: Not yet processed

Example at some point:
[1, 3, 12, 0, 0, ?, ?, ?]
          ↑        ↑
        left     right

[0..left-1] = [1,3,12] → non-zeros ✓
[left..right-1] = [0,0] → zeros ✓
[right..end] = [?,?,?] → not processed yet

This invariant ensures correctness!

Time Complexity: O(n)
- Single pass through array
- Each element processed once

Space Complexity: O(1)
- Only two pointers (left, right/i)
- In-place modification
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
  // Approach 1: Two Pointer with Swap
  void moveZeroes(vector<int> &nums) {
    int left = 0; // Position for next non-zero element

    // Move all non-zero elements to the front
    for (int right = 0; right < nums.size(); right++) {
      if (nums[right] != 0) {
        // Swap only if left != right (optimization)
        if (left != right) {
          swap(nums[left], nums[right]);
        }
        left++;
      }
    }
    // All non-zeros are now at the front
    // Zeros are automatically at the end
  }
};

// Alternative: Fill method (cleaner)
class Solution2 {
public:
  void moveZeroes(vector<int> &nums) {
    int left = 0; // Position for next non-zero

    // Step 1: Place all non-zeros at the beginning
    for (int i = 0; i < nums.size(); i++) {
      if (nums[i] != 0) {
        nums[left++] = nums[i];
      }
    }

    // Step 2: Fill remaining positions with 0
    for (int i = left; i < nums.size(); i++) {
      nums[i] = 0;
    }
  }
};

void printArray(vector<int> &nums) {
  cout << "[";
  for (int i = 0; i < nums.size(); i++) {
    cout << nums[i];
    if (i < nums.size() - 1)
      cout << ",";
  }
  cout << "]";
}

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: nums = [0,1,0,3,12]" << endl;
  vector<int> nums1 = {0, 1, 0, 3, 12};
  cout << "Before: ";
  printArray(nums1);
  cout << endl;
  sol.moveZeroes(nums1);
  cout << "After:  ";
  printArray(nums1);
  cout << endl << endl;

  // Test case 2
  cout << "Test 2: nums = [0]" << endl;
  vector<int> nums2 = {0};
  cout << "Before: ";
  printArray(nums2);
  cout << endl;
  sol.moveZeroes(nums2);
  cout << "After:  ";
  printArray(nums2);
  cout << endl << endl;

  // Test case 3 - All zeros
  cout << "Test 3: nums = [0,0,0,1]" << endl;
  vector<int> nums3 = {0, 0, 0, 1};
  cout << "Before: ";
  printArray(nums3);
  cout << endl;
  sol.moveZeroes(nums3);
  cout << "After:  ";
  printArray(nums3);
  cout << endl << endl;

  // Test case 4 - No zeros
  cout << "Test 4: nums = [1,2,3,4]" << endl;
  vector<int> nums4 = {1, 2, 3, 4};
  cout << "Before: ";
  printArray(nums4);
  cout << endl;
  sol.moveZeroes(nums4);
  cout << "After:  ";
  printArray(nums4);
  cout << endl << endl;

  // Test case 5 - Zeros at end
  cout << "Test 5: nums = [1,2,0,0]" << endl;
  vector<int> nums5 = {1, 2, 0, 0};
  cout << "Before: ";
  printArray(nums5);
  cout << endl;
  sol.moveZeroes(nums5);
  cout << "After:  ";
  printArray(nums5);
  cout << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Two Pointer pattern for in-place array manipulation
2. Left pointer tracks position for next non-zero
3. Right pointer finds non-zero elements
4. Swap or fill - both approaches work
5. Maintains relative order of non-zeros

COMMON MISTAKES TO AVOID:
-------------------------
1. Using extra space (problem requires in-place)
2. Not maintaining relative order of non-zeros
3. Unnecessary swaps when left == right
4. Forgetting to handle edge cases (all zeros, no zeros)
5. Overcomplicating with multiple passes

SIMILAR PROBLEMS:
-----------------
- LeetCode 27: Remove Element
- LeetCode 26: Remove Duplicates from Sorted Array
- LeetCode 80: Remove Duplicates from Sorted Array II
- LeetCode 75: Sort Colors (Dutch National Flag)

TWO APPROACHES COMPARISON:
--------------------------
1. Swap Approach:
   - Single pass
   - Swaps elements
   - Slightly more efficient (no second loop)

2. Fill Approach:
   - Two passes (but still O(n))
   - Overwrites values
   - Cleaner and easier to understand

Both are O(n) time and O(1) space!
*/
