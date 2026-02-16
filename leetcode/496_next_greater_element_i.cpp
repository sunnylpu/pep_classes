/*
Problem: Next Greater Element I
Link: https://leetcode.com/problems/next-greater-element-i/
Difficulty: Easy

Description:
The next greater element of some element x in an array is the first greater
element that is to the right of x in the same array.

You are given two distinct 0-indexed integer arrays nums1 and nums2, where nums1
is a subset of nums2.

For each 0 <= i < nums1.length, find the index j such that nums1[i] == nums2[j]
and determine the next greater element of nums2[j] in nums2. If there is no next
greater element, then the answer for this query is -1.

Return an array ans of length nums1.length such that ans[i] is the next greater
element as described above.

Example 1:
Input: nums1 = [4,1,2], nums2 = [1,3,4,2]
Output: [-1,3,-1]
Explanation:
For number 4 in nums1: no next greater in nums2 → -1
For number 1 in nums1: next greater in nums2 is 3
For number 2 in nums1: no next greater in nums2 → -1

Example 2:
Input: nums1 = [2,4], nums2 = [1,2,3,4]
Output: [3,-1]
Explanation:
For number 2 in nums1: next greater in nums2 is 3
For number 4 in nums1: no next greater in nums2 → -1

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Do arrays diye gaye hain: nums1 aur nums2
- nums1 is a SUBSET of nums2 (saare elements nums2 mein exist karte hain)
- Har element of nums1 ke liye:
  1. Usko nums2 mein dhoondhna hai
  2. Uske right side mein pehla bada element dhoondhna hai
  3. Agar nahi mila toh -1

Example samajhte hain:
nums1 = [4, 1, 2]
nums2 = [1, 3, 4, 2]

For 4: nums2 mein position 2 pe hai → right side [2] → no greater → -1
For 1: nums2 mein position 0 pe hai → right side [3,4,2] → first greater = 3
For 2: nums2 mein position 3 pe hai → right side [] → no greater → -1

Answer: [-1, 3, -1]

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Nested loops
1. Har element of nums1 ke liye:
   - nums2 mein uski position dhoondhna
   - Us position se right side traverse karna
   - Pehla bada element dhoondhna
2. Return result

Pseudocode:
for each num in nums1:
    find position of num in nums2
    for j = position+1 to end:
        if nums2[j] > num:
            result.add(nums2[j])
            break
    if not found:
        result.add(-1)

Problem with this:
- Time Complexity: O(n * m) where n = nums1.size(), m = nums2.size()
- For each element, potentially scan entire nums2
- Can we do better? YES!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. "Next Greater Element" is a classic problem
2. Stack data structure perfect for this!
3. Hum nums2 ko ek baar process karke saare next greater elements nikal sakte
hain
4. Phir nums1 ke elements ke liye lookup kar sakte hain

Aha Moment! 💡
- Monotonic Stack use karo!
- nums2 ko traverse karte time:
  - Stack mein elements decreasing order mein rakho
  - Jab bada element mile, stack se chote elements pop karo
  - Popped elements ka next greater = current element
- Hash map mein store karo: element → next greater
- nums1 ke liye hash map se lookup karo

STEP 4: MONOTONIC STACK APPROACH (OPTIMAL)
-------------------------------------------
Optimal approach using Stack + Hash Map:

1. Create a hash map to store: element → next greater element
2. Use a stack (monotonic decreasing)
3. Traverse nums2:
   - While stack top < current element:
     - Pop from stack
     - Map[popped] = current element (next greater found!)
   - Push current element to stack
4. For remaining elements in stack: no next greater (map to -1)
5. For each element in nums1, lookup in map

Why Monotonic Stack?
- Stack maintains elements in decreasing order
- When we find a larger element, all smaller elements in stack have found their
next greater
- O(n) time because each element pushed/popped once

STEP 5: EDGE CASES SOCHNA
--------------------------
- nums1 empty: return []
- nums2 all decreasing: all -1
- nums2 all increasing: each element's next is next element
- Single element: -1
- Largest element in nums1: always -1

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: nums1 = [4, 1, 2], nums2 = [1, 3, 4, 2]

Step 1: Process nums2 with Stack
---------------------------------

Initialize:
stack = []
map = {}

i = 0: nums2[0] = 1
--------------------
Stack is empty
Push 1 to stack

stack = [1]
map = {}

i = 1: nums2[1] = 3
--------------------
Current = 3
Stack top = 1

3 > 1? Yes!
Pop 1, map[1] = 3 (1's next greater is 3)
Stack empty now

Push 3 to stack

stack = [3]
map = {1: 3}

i = 2: nums2[2] = 4
--------------------
Current = 4
Stack top = 3

4 > 3? Yes!
Pop 3, map[3] = 4 (3's next greater is 4)
Stack empty now

Push 4 to stack

stack = [4]
map = {1: 3, 3: 4}

i = 3: nums2[3] = 2
--------------------
Current = 2
Stack top = 4

2 > 4? No
Push 2 to stack

stack = [4, 2]
map = {1: 3, 3: 4}

Step 2: Handle remaining stack elements
----------------------------------------
Stack = [4, 2] (these have no next greater)
map[4] = -1
map[2] = -1

Final map:
{
  1: 3,
  3: 4,
  4: -1,
  2: -1
}

Step 3: Build result for nums1
-------------------------------
nums1 = [4, 1, 2]

result[0] = map[4] = -1
result[1] = map[1] = 3
result[2] = map[2] = -1

Final result: [-1, 3, -1] ✓

================================================================================
VISUAL REPRESENTATION
================================================================================

nums2 = [1, 3, 4, 2]

Processing with stack (bottom → top):

Step 1: Process 1
Stack: [1]
       ↑ top

Step 2: Process 3
3 > 1, so 1's next greater = 3
Pop 1, push 3
Stack: [3]
       ↑ top
Map: {1→3}

Step 3: Process 4
4 > 3, so 3's next greater = 4
Pop 3, push 4
Stack: [4]
       ↑ top
Map: {1→3, 3→4}

Step 4: Process 2
2 < 4, just push
Stack: [4, 2]
           ↑ top
Map: {1→3, 3→4}

Step 5: Remaining in stack have no next greater
Map: {1→3, 3→4, 4→-1, 2→-1}

Visual of Next Greater:
[1, 3, 4, 2]
 ↓  ↓  ↓  ↓
 3  4 -1 -1

================================================================================
WHY MONOTONIC STACK WORKS
================================================================================

Monotonic Stack Property:
- Elements in stack are in DECREASING order (bottom to top)
- When we encounter a larger element:
  - All smaller elements in stack have found their next greater
  - Pop them and record the mapping

Example visualization:

Stack state when processing [1, 3, 4, 2]:

After 1:  [1]
After 3:  [3]     (1 popped, 1→3 recorded)
After 4:  [4]     (3 popped, 3→4 recorded)
After 2:  [4, 2]  (2 < 4, just push)

Key insight:
- If element X is in stack and we see element Y > X
- Then Y is the next greater element for X
- All elements between X and Y in stack also have Y as next greater

Time Complexity: O(n + m)
- Process nums2: O(m) - each element pushed/popped once
- Build result for nums1: O(n)
- Total: O(n + m)

Space Complexity: O(m)
- Stack: O(m) worst case
- Hash map: O(m)
*/

#include <iostream>
#include <stack>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> nextGreaterElement(vector<int> &nums1, vector<int> &nums2) {
    // Map to store element → next greater element
    unordered_map<int, int> nextGreater;

    // Monotonic stack (decreasing order)
    stack<int> st;

    // Process nums2 to find next greater for all elements
    for (int num : nums2) {
      // Pop all elements smaller than current
      while (!st.empty() && st.top() < num) {
        nextGreater[st.top()] = num;
        st.pop();
      }
      // Push current element
      st.push(num);
    }

    // Remaining elements in stack have no next greater
    while (!st.empty()) {
      nextGreater[st.top()] = -1;
      st.pop();
    }

    // Build result for nums1
    vector<int> result;
    for (int num : nums1) {
      result.push_back(nextGreater[num]);
    }

    return result;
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
  cout << "Test 1: nums1 = [4,1,2], nums2 = [1,3,4,2]" << endl;
  vector<int> nums1_1 = {4, 1, 2};
  vector<int> nums2_1 = {1, 3, 4, 2};
  vector<int> result1 = sol.nextGreaterElement(nums1_1, nums2_1);
  cout << "Output: ";
  printArray(result1);
  cout << " (Expected: [-1,3,-1])" << endl;
  cout << "Explanation:" << endl;
  cout << "  4 in nums2 at index 2, no greater to right → -1" << endl;
  cout << "  1 in nums2 at index 0, next greater is 3 → 3" << endl;
  cout << "  2 in nums2 at index 3, no greater to right → -1" << endl << endl;

  // Test case 2
  cout << "Test 2: nums1 = [2,4], nums2 = [1,2,3,4]" << endl;
  vector<int> nums1_2 = {2, 4};
  vector<int> nums2_2 = {1, 2, 3, 4};
  vector<int> result2 = sol.nextGreaterElement(nums1_2, nums2_2);
  cout << "Output: ";
  printArray(result2);
  cout << " (Expected: [3,-1])" << endl;
  cout << "Explanation:" << endl;
  cout << "  2's next greater is 3 → 3" << endl;
  cout << "  4 is largest, no next greater → -1" << endl << endl;

  // Test case 3 - All decreasing
  cout << "Test 3: nums1 = [5,3,1], nums2 = [5,4,3,2,1]" << endl;
  vector<int> nums1_3 = {5, 3, 1};
  vector<int> nums2_3 = {5, 4, 3, 2, 1};
  vector<int> result3 = sol.nextGreaterElement(nums1_3, nums2_3);
  cout << "Output: ";
  printArray(result3);
  cout << " (Expected: [-1,-1,-1])" << endl;
  cout << "Explanation: Decreasing array, no next greater for any" << endl
       << endl;

  // Test case 4 - All increasing
  cout << "Test 4: nums1 = [1,2,3], nums2 = [1,2,3,4]" << endl;
  vector<int> nums1_4 = {1, 2, 3};
  vector<int> nums2_4 = {1, 2, 3, 4};
  vector<int> result4 = sol.nextGreaterElement(nums1_4, nums2_4);
  cout << "Output: ";
  printArray(result4);
  cout << " (Expected: [2,3,4])" << endl;
  cout << "Explanation: Each element's next greater is the next element"
       << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Monotonic Stack pattern for "next greater element" problems
2. Stack maintains decreasing order (bottom to top)
3. When larger element found, pop smaller ones (they found their next greater)
4. Hash map for O(1) lookup
5. Single pass through nums2, then lookup for nums1

COMMON MISTAKES TO AVOID:
-------------------------
1. Not using stack (brute force O(n*m) instead of O(n+m))
2. Wrong stack order (should be decreasing)
3. Forgetting to handle remaining stack elements (no next greater)
4. Not using hash map for efficient lookup
5. Trying to process nums1 first (should process nums2 first)

SIMILAR PROBLEMS:
-----------------
- LeetCode 503: Next Greater Element II (circular array)
- LeetCode 739: Daily Temperatures
- LeetCode 901: Online Stock Span
- LeetCode 1019: Next Greater Node In Linked List
- LeetCode 402: Remove K Digits

MONOTONIC STACK PATTERN:
------------------------
Use when you need to find:
- Next greater element
- Next smaller element
- Previous greater element
- Previous smaller element

Template:
1. Use stack to maintain monotonic property
2. When property violated, pop and process
3. Push current element
4. Handle remaining elements in stack

This is a fundamental pattern for many array problems!
*/




