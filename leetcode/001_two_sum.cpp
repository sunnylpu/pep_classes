/*
Problem: Two Sum
Link: https://leetcode.com/problems/two-sum/
Difficulty: Easy

Description:
Given an array of integers nums and an integer target, return indices of the
two numbers such that they add up to target.

Example:
Input: nums = [2,7,11,15], target = 9
Output: [0,1]
Explanation: Because nums[0] + nums[1] == 9, we return [0, 1].

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Hume ek array mila hai: nums = [2, 7, 11, 15]
- Ek target value hai: target = 9
- Goal: Do numbers dhoondhne hain jinki sum = target
- Return: Un do numbers ke indices (positions)
- Constraint: Har element sirf ek baar use kar sakte hain

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:
- Har element ko har dusre element ke saath check karo
- Nested loops use karo

Pseudocode:
for i = 0 to n-1:
    for j = i+1 to n-1:
        if nums[i] + nums[j] == target:
            return [i, j]

Problem with this:
- Time Complexity: O(n²) - bahut slow for large arrays
- Har element ko multiple times check kar rahe hain

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observation:
- Agar nums[i] = 2 hai aur target = 9
- Toh hume chahiye: 9 - 2 = 7
- Matlab hume "complement" dhoondhna hai

Aha Moment! 💡
- Hume pata hai ki kya dhoondhna hai (complement)
- Fast lookup chahiye → Hash Map!
- Hash map mein O(1) time mein search ho sakta hai

STEP 4: HASH MAP APPROACH
--------------------------
Optimal approach:

1. Ek hash map banao: {value → index}
2. Array ko traverse karo (ek baar)
3. Har element ke liye:
   - Complement calculate karo: complement = target - nums[i]
   - Check karo: Kya complement hash map mein hai?
   - Agar hai: Return [complement_index, current_index]
   - Agar nahi: Current element ko hash map mein store karo

Why this works:
- Ek hi pass mein answer mil jayega
- Hash map mein lookup O(1) hai
- Total: O(n) time complexity

STEP 5: EDGE CASES SOCHNA
--------------------------
- Array mein sirf 2 elements: [1, 2], target = 3
- Negative numbers: [-1, -2, -3], target = -5
- Same number twice: [3, 3], target = 6
- No solution exists (problem guarantees solution exists)

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums = [2, 7, 11, 15], target = 9

Initial State:
--------------
Hash Map (mp) = {}
i = 0

Iteration 1: i = 0
------------------
Current element: nums[0] = 2
Complement: target - nums[0] = 9 - 2 = 7

Check: Is 7 in hash map?
→ No (map is empty)

Action: Add to hash map
mp = {2 → 0}  // value 2 is at index 0

Iteration 2: i = 1
------------------
Current element: nums[1] = 7
Complement: target - nums[1] = 9 - 7 = 2

Check: Is 2 in hash map?
→ Yes! mp[2] = 0

Found! Return [0, 1]
Answer: [0, 1] ✓

Total iterations: 2 (much better than n² comparisons!)

================================================================================
ANOTHER DRY RUN: nums = [3, 2, 4], target = 6
================================================================================

Initial: mp = {}

Iteration 1: i = 0
------------------
nums[0] = 3
complement = 6 - 3 = 3
Is 3 in map? No
mp = {3 → 0}

Iteration 2: i = 1
------------------
nums[1] = 2
complement = 6 - 2 = 4
Is 4 in map? No
mp = {3 → 0, 2 → 1}

Iteration 3: i = 2
------------------
nums[2] = 4
complement = 6 - 4 = 2
Is 2 in map? Yes! mp[2] = 1

Answer: [1, 2] ✓

================================================================================
WHY HASH MAP INSTEAD OF ARRAY?
================================================================================

Array approach:
- Need to search for complement in array
- Search takes O(n) time
- Total: O(n²)

Hash Map approach:
- Store {value → index}
- Lookup in O(1) time
- Total: O(n) ✓

Trade-off:
- Extra space: O(n) for hash map
- But much faster: O(n) vs O(n²)

Time Complexity: O(n)
Space Complexity: O(n)
*/

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> twoSum(vector<int> &nums, int target) {
    unordered_map<int, int> mp; // value -> index

    for (int i = 0; i < nums.size(); i++) {
      int complement = target - nums[i];

      // Check if complement exists in hash map
      if (mp.find(complement) != mp.end()) {
        return {mp[complement], i};
      }

      // Store current element
      mp[nums[i]] = i;
    }

    return {}; // No solution (won't reach here as problem guarantees solution)
  }
};

int main() {
  Solution sol;

  // Test case 1
  vector<int> nums1 = {2, 7, 11, 15};
  int target1 = 9;
  vector<int> result1 = sol.twoSum(nums1, target1);
  cout << "Test 1: nums = [2,7,11,15], target = 9" << endl;
  cout << "Output: [" << result1[0] << ", " << result1[1] << "]" << endl;
  cout << "Values: " << nums1[result1[0]] << " + " << nums1[result1[1]] << " = "
       << target1 << endl
       << endl;

  // Test case 2
  vector<int> nums2 = {3, 2, 4};
  int target2 = 6;
  vector<int> result2 = sol.twoSum(nums2, target2);
  cout << "Test 2: nums = [3,2,4], target = 6" << endl;
  cout << "Output: [" << result2[0] << ", " << result2[1] << "]" << endl;
  cout << "Values: " << nums2[result2[0]] << " + " << nums2[result2[1]] << " = "
       << target2 << endl
       << endl;

  // Test case 3
  vector<int> nums3 = {3, 3};
  int target3 = 6;
  vector<int> result3 = sol.twoSum(nums3, target3);
  cout << "Test 3: nums = [3,3], target = 6" << endl;
  cout << "Output: [" << result3[0] << ", " << result3[1] << "]" << endl;
  cout << "Values: " << nums3[result3[0]] << " + " << nums3[result3[1]] << " = "
       << target3 << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Complement Pattern: target - current = what we need
2. Hash Map for O(1) lookup
3. Single pass solution possible
4. Trade space for time (O(n) space for O(n) time)

COMMON MISTAKES TO AVOID:
-------------------------
1. Using same element twice (check index before returning)
2. Not handling duplicates properly
3. Forgetting to store element after checking

SIMILAR PROBLEMS:
-----------------
- LeetCode 15: 3Sum
- LeetCode 18: 4Sum
- LeetCode 167: Two Sum II (sorted array)
*/
