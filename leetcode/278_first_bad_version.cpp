/*
Problem: First Bad Version
Link: https://leetcode.com/problems/first-bad-version/
Difficulty: Easy

Description:
You are a product manager and currently leading a team to develop a new product.
Unfortunately, the latest version of your product fails the quality check. Since
each version is developed based on the previous version, all the versions after
a bad version are also bad.

Suppose you have n versions [1, 2, ..., n] and you want to find out the first
bad one, which causes all the following ones to be bad.

You are given an API bool isBadVersion(version) which returns whether version is
bad. Implement a function to find the first bad version. You should minimize the
number of calls to the API.

Example:
Input: n = 5, bad = 4
Output: 4
Explanation:
call isBadVersion(3) -> false
call isBadVersion(5) -> true
call isBadVersion(4) -> true
Then 4 is the first bad version.

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Hume n versions hain: [1, 2, 3, 4, 5, ..., n]
- Ek version bad hai, uske baad ke saare bad hain
- Pattern: [Good, Good, Good, BAD, BAD, BAD]
- Goal: Pehla BAD version dhoondhna hai
- Constraint: Minimum API calls (isBadVersion ko kam se kam baar call karna)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:
- Version 1 se start karo
- Har version ko check karo: isBadVersion(1), isBadVersion(2), ...
- Jab pehli baar true mile, wahi answer hai

Problem with this:
- Time Complexity: O(n) - bahut slow for large n
- API calls: Worst case mein n calls (not optimal)

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observation:
- Array SORTED hai: [Good, Good, Good, BAD, BAD, BAD]
- Hume FIRST BAD dhoondhna hai
- Sorted array + Find something = BINARY SEARCH!

Aha Moment! 💡
- Yeh "find first occurrence" pattern hai
- Binary search use kar sakte hain

STEP 4: BINARY SEARCH APPROACH
-------------------------------
Binary Search kaise apply karein?

1. Range: left = 1, right = n
2. Middle check karo: mid = (left + right) / 2
3. Decision:
   - If isBadVersion(mid) == true:
     → Mid bad hai, toh first bad mid pe ya usse pehle ho sakta hai
     → Right ko mid pe le aao (right = mid)

   - If isBadVersion(mid) == false:
     → Mid good hai, toh first bad mid ke baad hoga
     → Left ko mid + 1 pe le jao (left = mid + 1)

4. Repeat until left == right

STEP 5: EDGE CASES SOCHNA
--------------------------
- n = 1: Sirf ek version
- First version hi bad: answer = 1
- Last version bad: answer = n
- Very large n: Integer overflow ka dhyan rakhna

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: n = 5, first bad version = 4
Versions: [1(G), 2(G), 3(G), 4(B), 5(B)]  where G=Good, B=Bad

Initial State:
--------------
left = 1, right = 5

Iteration 1:
------------
mid = 1 + (5-1)/2 = 1 + 2 = 3
Call isBadVersion(3) → false (version 3 is good)
Since mid is good, first bad must be after mid
Action: left = mid + 1 = 4

State: left = 4, right = 5

Iteration 2:
------------
mid = 4 + (5-4)/2 = 4 + 0 = 4
Call isBadVersion(4) → true (version 4 is bad)
Since mid is bad, first bad could be at mid or before
Action: right = mid = 4

State: left = 4, right = 4

Loop Ends (left == right):
--------------------------
Answer: left = 4 ✓

Total API calls: 2 (much better than checking all 5!)

================================================================================
ANOTHER DRY RUN: n = 10, first bad = 7
================================================================================

Versions: [1(G), 2(G), 3(G), 4(G), 5(G), 6(G), 7(B), 8(B), 9(B), 10(B)]

Initial: left = 1, right = 10

Iteration 1:
mid = 1 + (10-1)/2 = 5
isBadVersion(5) → false
left = 6, right = 10

Iteration 2:
mid = 6 + (10-6)/2 = 8
isBadVersion(8) → true
left = 6, right = 8

Iteration 3:
mid = 6 + (8-6)/2 = 7
isBadVersion(7) → true
left = 6, right = 7

Iteration 4:
mid = 6 + (7-6)/2 = 6
isBadVersion(6) → false
left = 7, right = 7

Answer: 7 ✓
Total API calls: 4 (instead of 7!)

================================================================================
WHY left + (right - left) / 2 instead of (left + right) / 2?
================================================================================

Problem with (left + right) / 2:
- If left = 2147483647 (INT_MAX) and right = 2147483647
- left + right = 4294967294 → OVERFLOW! (exceeds INT_MAX)
- Result: Wrong answer or crash

Solution: left + (right - left) / 2
- right - left = 0 (no overflow)
- left + 0 = 2147483647 ✓ (correct!)

Example:
left = 2000000000, right = 2100000000
(left + right) / 2 = 4100000000 / 2 → OVERFLOW!
left + (right - left) / 2 = 2000000000 + 50000000 = 2050000000 ✓

Time Complexity: O(log n)
Space Complexity: O(1)
*/

#include <iostream>
using namespace std;

// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

// Mock implementation for testing
int FIRST_BAD_VERSION = 4; // This simulates the first bad version

bool isBadVersion(int version) { return version >= FIRST_BAD_VERSION; }

class Solution {
public:
  int firstBadVersion(int n) {
    int left = 1;
    int right = n;

    while (left < right) {
      // Use left + (right - left) / 2 to avoid integer overflow
      int mid = left + (right - left) / 2;

      if (isBadVersion(mid)) {
        // mid is bad, so first bad version is at mid or before
        right = mid;
      } else {
        // mid is good, so first bad version is after mid
        left = mid + 1;
      }
    }

    // When left == right, we found the first bad version
    return left;
  }
};

int main() {
  Solution sol;

  // Test case 1
  int n1 = 5;
  FIRST_BAD_VERSION = 4;
  cout << "Test 1: n = " << n1 << ", first bad = " << FIRST_BAD_VERSION << endl;
  cout << "Result: " << sol.firstBadVersion(n1) << endl;
  cout << endl;

  // Test case 2
  int n2 = 10;
  FIRST_BAD_VERSION = 7;
  cout << "Test 2: n = " << n2 << ", first bad = " << FIRST_BAD_VERSION << endl;
  cout << "Result: " << sol.firstBadVersion(n2) << endl;
  cout << endl;

  // Test case 3
  int n3 = 1;
  FIRST_BAD_VERSION = 1;
  cout << "Test 3: n = " << n3 << ", first bad = " << FIRST_BAD_VERSION << endl;
  cout << "Result: " << sol.firstBadVersion(n3) << endl;
  cout << endl;

  // Test case 4 - Large number
  int n4 = 2147483647; // Max int
  FIRST_BAD_VERSION = 2147483647;
  cout << "Test 4: n = " << n4 << ", first bad = " << FIRST_BAD_VERSION << endl;
  cout << "Result: " << sol.firstBadVersion(n4) << endl;

  return 0;
}

/*
KEY INSIGHTS:

1. Binary Search Pattern:
   - This is a "find first occurrence" binary search variant
   - We're looking for the leftmost position where isBadVersion returns true

2. Why left + (right - left) / 2?
   - Prevents integer overflow when left and right are large
   - (left + right) / 2 could overflow if both are near INT_MAX

3. Loop Invariant:
   - left points to a potentially good version
   - right points to a potentially bad version
   - The first bad version is always in range [left, right]

4. Why left < right instead of left <= right?
   - We want to find the exact position, not just any bad version
   - When left == right, we've found the answer

5. Edge Cases:
   - n = 1 (only one version)
   - First version is bad
   - Last version is the first bad one
   - Very large n (overflow prevention)
*/
