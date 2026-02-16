/*
Problem: Intersection of Two Arrays
Link: https://leetcode.com/problems/intersection-of-two-arrays/
Difficulty: Easy

Description:
Given two integer arrays nums1 and nums2, return an array of their intersection.
Each element in the result must be unique and you may return the result in any
order.

Example 1:
Input: nums1 = [1,2,2,1], nums2 = [2,2]
Output: [2]

Example 2:
Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
Output: [9,4] or [4,9]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Do arrays diye gaye hain: nums1 and nums2
- Hume common elements dhoondhne hain (intersection)
- Result mein har element UNIQUE hona chahiye (no duplicates)
- Order matter nahi karta (any order mein return kar sakte hain)

Example samajhte hain:
nums1 = [1, 2, 2, 1]
nums2 = [2, 2]
Common: 2 (appears in both)
Result: [2] (unique, so only once)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach 1: Nested loops
- Har element of nums1 ko nums2 mein dhoondhо
- Agar mila, result mein add karo
- Duplicates avoid karne ke liye check karo

Pseudocode:
result = []
for each element in nums1:
    if element in nums2 AND element not in result:
        result.add(element)

Problem with this:
- Time Complexity: O(n * m) - nested loops
- Checking "element in result" is also O(k) where k = result size
- Total: O(n * m * k) - very slow!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume unique elements chahiye → Set use kar sakte hain!
2. "Element exists or not" check → Hash Set O(1) lookup
3. Intersection = elements jo dono mein hain

Aha Moment! 💡
- Set1 banao from nums1 (automatically unique)
- Set2 banao from nums2 (automatically unique)
- Intersection nikalo: elements jo dono sets mein hain

STEP 4: SET APPROACH (OPTIMAL)
-------------------------------
Approach using Hash Sets:

Method 1: Two Sets
1. nums1 ke saare elements ko set1 mein daalo
2. nums2 ke saare elements ko set2 mein daalo
3. set1 ke har element ko check karo:
   - Agar set2 mein bhi hai, result mein add karo

Method 2: One Set (More efficient)
1. nums1 ke elements ko set mein daalo
2. nums2 ke har element ke liye:
   - Agar set mein hai, result mein add karo
   - Result set use karo to avoid duplicates

Why Sets?
- Automatic duplicate removal
- O(1) lookup time
- O(1) insertion time

STEP 5: EDGE CASES SOCHNA
--------------------------
- Empty arrays: nums1 = [], nums2 = [1,2] → []
- No common elements: nums1 = [1,2], nums2 = [3,4] → []
- All same: nums1 = [1,1,1], nums2 = [1,1] → [1]
- One element: nums1 = [1], nums2 = [1] → [1]
- Different sizes: nums1 = [1,2,3,4,5], nums2 = [3] → [3]

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums1 = [1, 2, 2, 1], nums2 = [2, 2]

Method: Using Two Sets
----------------------

Step 1: Create set1 from nums1
-------------------------------
nums1 = [1, 2, 2, 1]
Process each element:
- Add 1 → set1 = {1}
- Add 2 → set1 = {1, 2}
- Add 2 → already exists, skip → set1 = {1, 2}
- Add 1 → already exists, skip → set1 = {1, 2}

Final set1 = {1, 2}

Step 2: Create set2 from nums2
-------------------------------
nums2 = [2, 2]
Process each element:
- Add 2 → set2 = {2}
- Add 2 → already exists, skip → set2 = {2}

Final set2 = {2}

Step 3: Find Intersection
--------------------------
Check each element in set1:

Element 1:
- Is 1 in set2? → No
- Skip

Element 2:
- Is 2 in set2? → Yes!
- Add to result → result = [2]

Final Result: [2] ✓

================================================================================
ANOTHER DRY RUN: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
================================================================================

Step 1: Create set1
-------------------
nums1 = [4, 9, 5]
set1 = {4, 9, 5}

Step 2: Create set2
-------------------
nums2 = [9, 4, 9, 8, 4]
- Add 9 → set2 = {9}
- Add 4 → set2 = {9, 4}
- Add 9 → exists → set2 = {9, 4}
- Add 8 → set2 = {9, 4, 8}
- Add 4 → exists → set2 = {9, 4, 8}

set2 = {9, 4, 8}

Step 3: Find Intersection
--------------------------
Check set1 elements in set2:

Element 4:
- Is 4 in set2? → Yes!
- result = [4]

Element 9:
- Is 9 in set2? → Yes!
- result = [4, 9]

Element 5:
- Is 5 in set2? → No
- Skip

Final Result: [4, 9] ✓

Visual Representation:
---------------------
nums1: [4, 9, 5]
        ↓  ↓
nums2: [9, 4, 9, 8, 4]
        ↑  ↑

Common: 4, 9

================================================================================
OPTIMIZED APPROACH (One Set)
================================================================================

Example: nums1 = [1,2,2,1], nums2 = [2,2]

Step 1: Create set from nums1
------------------------------
set1 = {1, 2}

Step 2: Iterate nums2 and check in set1
----------------------------------------
result_set = {} (to avoid duplicates in result)

Process nums2[0] = 2:
- Is 2 in set1? → Yes!
- Add to result_set → result_set = {2}

Process nums2[1] = 2:
- Is 2 in set1? → Yes!
- Add to result_set → already exists → result_set = {2}

Step 3: Convert to vector
--------------------------
result = [2]

This approach uses only one set for nums1 and one for result!

Time Complexity: O(n + m)
- Creating set1: O(n)
- Checking nums2 elements: O(m)
- Total: O(n + m)

Space Complexity: O(n + m)
- set1: O(n)
- result_set: O(min(n, m)) worst case
*/

#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> intersection(vector<int> &nums1, vector<int> &nums2) {
    // Create set from nums1 for O(1) lookup
    unordered_set<int> set1(nums1.begin(), nums1.end());

    // Use set to store result (automatically handles duplicates)
    unordered_set<int> result_set;

    // Check each element of nums2
    for (int num : nums2) {
      // If element exists in set1, add to result
      if (set1.find(num) != set1.end()) {
        result_set.insert(num);
      }
    }

    // Convert set to vector
    vector<int> result(result_set.begin(), result_set.end());
    return result;
  }
};

// Alternative approach using two sets
class Solution2 {
public:
  vector<int> intersection(vector<int> &nums1, vector<int> &nums2) {
    unordered_set<int> set1(nums1.begin(), nums1.end());
    unordered_set<int> set2(nums2.begin(), nums2.end());

    vector<int> result;

    // Find common elements
    for (int num : set1) {
      if (set2.find(num) != set2.end()) {
        result.push_back(num);
      }
    }

    return result;
  }
};

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: nums1 = [1,2,2,1], nums2 = [2,2]" << endl;
  vector<int> nums1 = {1, 2, 2, 1};
  vector<int> nums2 = {2, 2};
  vector<int> result1 = sol.intersection(nums1, nums2);
  cout << "Output: [";
  for (int i = 0; i < result1.size(); i++) {
    cout << result1[i];
    if (i < result1.size() - 1)
      cout << ",";
  }
  cout << "]" << endl << endl;

  // Test case 2
  cout << "Test 2: nums1 = [4,9,5], nums2 = [9,4,9,8,4]" << endl;
  vector<int> nums3 = {4, 9, 5};
  vector<int> nums4 = {9, 4, 9, 8, 4};
  vector<int> result2 = sol.intersection(nums3, nums4);
  cout << "Output: [";
  for (int i = 0; i < result2.size(); i++) {
    cout << result2[i];
    if (i < result2.size() - 1)
      cout << ",";
  }
  cout << "]" << endl << endl;

  // Test case 3 - No intersection
  cout << "Test 3: nums1 = [1,2,3], nums2 = [4,5,6]" << endl;
  vector<int> nums5 = {1, 2, 3};
  vector<int> nums6 = {4, 5, 6};
  vector<int> result3 = sol.intersection(nums5, nums6);
  cout << "Output: [";
  for (int i = 0; i < result3.size(); i++) {
    cout << result3[i];
    if (i < result3.size() - 1)
      cout << ",";
  }
  cout << "]" << endl << endl;

  // Test case 4 - All same
  cout << "Test 4: nums1 = [1,1,1], nums2 = [1,1]" << endl;
  vector<int> nums7 = {1, 1, 1};
  vector<int> nums8 = {1, 1};
  vector<int> result4 = sol.intersection(nums7, nums8);
  cout << "Output: [";
  for (int i = 0; i < result4.size(); i++) {
    cout << result4[i];
    if (i < result4.size() - 1)
      cout << ",";
  }
  cout << "]" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Set automatically removes duplicates
2. Hash set provides O(1) lookup
3. Intersection = elements present in both sets
4. Order doesn't matter in result

COMMON MISTAKES TO AVOID:
-------------------------
1. Forgetting to handle duplicates in result
2. Using nested loops (O(n*m) instead of O(n+m))
3. Not using sets for automatic uniqueness
4. Checking "element in vector" repeatedly (slow)

SIMILAR PROBLEMS:
-----------------
- LeetCode 350: Intersection of Two Arrays II (with duplicates)
- LeetCode 1002: Find Common Characters
- LeetCode 2215: Find the Difference of Two Arrays

ALTERNATIVE APPROACHES:
-----------------------
1. Two Sets: O(n + m) time, O(n + m) space ✓
2. Sort + Two Pointers: O(n log n + m log m) time, O(1) space
3. Brute Force: O(n * m) time, O(1) space (not recommended)

When to use which:
- If space is not a concern: Use sets (fastest)
- If space is limited: Sort + two pointers
- Never use brute force for this problem
*/
